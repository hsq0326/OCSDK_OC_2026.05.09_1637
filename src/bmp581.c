#include "bmp581.h"
#include "bmp5.h"
#include "device_config.h"
#include "um_i2c.h"
#include "um_gpio.h"
#include "um_os.h"
#include "um_sys.h"
#include "user.h"
#include "connect_mqtt.h"
#include "cJSON.h"
#include "tinysyscfg.h"
#include "db.h"
#include "pcf8563.h"
#include "i2c_shared.h"
#include "math.h"
#include "string.h"
#include "stdio.h"

/*
 * BMP581 配置关键说明（可追溯）
 * ------------------------------
 * 问题现象：
 *   - 使用 Bosch API 的 bmp5_set_osr_odr_press_config + bmp5_set_power_mode 组合时，
 *     传感器常停留在 standby，读出的气压固定在 1305.58 hPa、温度 127.50 C。
 *   - 原因是 bmp5_set_iir_config 会切到 standby，且 ODR=0.5Hz + 32x 压力过采样
 *     的配置在 deep-standby 规则下容易让 powermode 失效。
 *
 * 正确做法：
 *   1. 软复位后，直接连续写 OSR_CONFIG(0x36) 和 ODR_CONFIG(0x37) 两个寄存器。
 *   2. ODR_CONFIG 中同时设置：
 *      - ODR（bit[4:2]，需把枚举值左移 2 位）
 *      - power mode = CONTINOUS（bit[1:0] = 0x03）
 *      - deep_dis = 1（bit[7] = 1，禁用 deep standby）
 *   3. 不要调用 bmp5_set_iir_config，避免传感器被切到 standby；
 *      如需滤波，在应用层做低通滤波。
 *   4. 经验证可用的配置：
 *      - temp OSR 1x, press OSR 2x, ODR 10Hz, continuous
 *      - 更高 OSR（如 8x/16x）可用于降低噪声，但要保证 ODR 不要太低。
 *
 * 验证标志：
 *   - STATUS(0x28) 的 bit0/1 会周期性置位。
 *   - 气压/温度读数会随环境微小波动，不再固定。
 */

#define BMP581_I2C_ADDR_U8      ((uint8_t)BMP581_I2C_ADDR)
#define BMP581_I2C_CLK          UM_I2C_CLK_100KHZ
#define BMP581_I2C_TIMEOUT_MS   (1000)

/* 推荐配置：温度 1x，压力 8x，ODR 1Hz，continuous */
#define BMP581_OSR_TEMP         BMP5_OVERSAMPLING_1X
#define BMP581_OSR_PRESS        BMP5_OVERSAMPLING_8X
#define BMP581_ODR              BMP5_ODR_01_HZ

static struct bmp5_dev g_bmp5_dev;
static struct bmp5_osr_odr_press_config g_osr_odr_press_cfg;
static float g_sea_level_hpa = 1005.00f;

static void bmp581_delay_us(uint32_t period, void *intf_ptr)
{
    (void)intf_ptr;
    delay_us(period);
}

static int32_t bmp581_i2c_bus_open(void)
{
    um_i2c_cfg_t cfg = {
        .addr_type = UM_I2C_ADDR_TYPE_7BIT,
        .mode = UM_I2C_MODE_MASTER,
        .clk = BMP581_I2C_CLK,
        .timeout_ms = BMP581_I2C_TIMEOUT_MS
    };
    return i2c_shared_open(&cfg);
}

static BMP5_INTF_RET_TYPE bmp581_i2c_read(uint8_t reg_addr, uint8_t *read_data, uint32_t len, void *intf_ptr)
{
    int32_t ret;
    (void)intf_ptr;

    if (!i2c_shared_is_opened()) {
        if (bmp581_i2c_bus_open() != 0) {
            return (BMP5_INTF_RET_TYPE)(-1);
        }
    }

    ret = i2c_shared_write_read(BMP581_I2C_ADDR_U8, &reg_addr, 1, read_data, len);
    if (ret != UM_I2C_OK) {
        return (BMP5_INTF_RET_TYPE)(-1);
    }
    return BMP5_INTF_RET_SUCCESS;
}

static BMP5_INTF_RET_TYPE bmp581_i2c_write(uint8_t reg_addr, const uint8_t *write_data, uint32_t len, void *intf_ptr)
{
    int32_t ret;
    uint8_t buf[UM_I2C_MAX_TRANSFER_SIZE];
    (void)intf_ptr;

    if ((len == 0) || (len >= UM_I2C_MAX_TRANSFER_SIZE)) {
        return (BMP5_INTF_RET_TYPE)(-1);
    }

    if (!i2c_shared_is_opened()) {
        if (bmp581_i2c_bus_open() != 0) {
            return (BMP5_INTF_RET_TYPE)(-1);
        }
    }

    buf[0] = reg_addr;
    memcpy(&buf[1], write_data, len);
    ret = i2c_shared_write(BMP581_I2C_ADDR_U8, buf, len + 1);
    if (ret != UM_I2C_OK) {
        return (BMP5_INTF_RET_TYPE)(-1);
    }
    return BMP5_INTF_RET_SUCCESS;
}

static float bmp581_calc_altitude(float pressure_hpa, float sea_level_hpa)
{
    return 44330.0f * (1.0f - powf(pressure_hpa / sea_level_hpa, 1.0f / 5.255f));
}

static int32_t bmp581_do_init(void)
{
    int8_t rslt;
    uint8_t chip_id = 0;
    uint8_t cmd;

    memset(&g_bmp5_dev, 0, sizeof(g_bmp5_dev));
    g_bmp5_dev.intf = BMP5_I2C_INTF;
    g_bmp5_dev.read = bmp581_i2c_read;
    g_bmp5_dev.write = bmp581_i2c_write;
    g_bmp5_dev.delay_us = bmp581_delay_us;

    /* 等待模块上电稳定 */
    osDelay(50);

    /* 直接读取 chip_id，确认 I2C 通信正常 */
    rslt = bmp5_get_regs(BMP5_REG_CHIP_ID, &chip_id, 1, &g_bmp5_dev);
    if ((rslt != BMP5_OK) || (chip_id == 0)) {
        UM_DEBUG("BMP581 read chip_id failed, rslt=%d, chip_id=0x%02X\n", rslt, chip_id);
        return -1;
    }

    if ((chip_id != BMP5_CHIP_ID_PRIM) && (chip_id != BMP5_CHIP_ID_SEC)) {
        UM_DEBUG("BMP581 invalid chip_id=0x%02X\n", chip_id);
        return -1;
    }

    g_bmp5_dev.chip_id = chip_id;
    UM_DEBUG("BMP581 chip_id=0x%02X\n", chip_id);

    /* 发送软复位命令 */
    cmd = BMP5_SOFT_RESET_CMD;
    rslt = bmp5_set_regs(BMP5_REG_CMD, &cmd, 1, &g_bmp5_dev);
    if (rslt != BMP5_OK) {
        UM_DEBUG("BMP581 soft reset cmd failed, rslt=%d\n", rslt);
        return -1;
    }
    g_bmp5_dev.delay_us(BMP5_DELAY_US_SOFT_RESET, g_bmp5_dev.intf_ptr);

    /* 重新确认 chip_id */
    rslt = bmp5_get_regs(BMP5_REG_CHIP_ID, &chip_id, 1, &g_bmp5_dev);
    if ((rslt != BMP5_OK) || (chip_id != g_bmp5_dev.chip_id)) {
        UM_DEBUG("BMP581 chip_id check after reset failed, rslt=%d, chip_id=0x%02X\n", rslt, chip_id);
        return -1;
    }

    memset(&g_osr_odr_press_cfg, 0, sizeof(g_osr_odr_press_cfg));
    g_osr_odr_press_cfg.osr_t = BMP581_OSR_TEMP;
    g_osr_odr_press_cfg.osr_p = BMP581_OSR_PRESS;
    g_osr_odr_press_cfg.press_en = BMP5_ENABLE;
    g_osr_odr_press_cfg.odr = BMP581_ODR;

    {
        uint8_t osr_odr[2] = {0};

        osr_odr[0] = (uint8_t)(g_osr_odr_press_cfg.osr_t & 0x07);
        osr_odr[0] |= (uint8_t)((g_osr_odr_press_cfg.osr_p & 0x07) << 3);
        osr_odr[0] |= (uint8_t)((g_osr_odr_press_cfg.press_en & 0x01) << 6);

        osr_odr[1] = (uint8_t)((g_osr_odr_press_cfg.odr & 0x1F) << 2);
        osr_odr[1] |= (uint8_t)(BMP5_POWERMODE_CONTINOUS & 0x03);
        osr_odr[1] |= (uint8_t)(BMP5_DEEP_DISABLED << 7);

        rslt = bmp5_set_regs(BMP5_REG_OSR_CONFIG, osr_odr, 2, &g_bmp5_dev);
        if (rslt != BMP5_OK) {
            UM_DEBUG("BMP581 manual set OSR/ODR failed, rslt=%d\n", rslt);
            return -1;
        }

        g_bmp5_dev.delay_us(5000, g_bmp5_dev.intf_ptr);
    }

    {
        enum bmp5_powermode pwr = 0;
        uint8_t osr_cfg = 0, odr_cfg = 0;
        (void)bmp5_get_power_mode(&pwr, &g_bmp5_dev);
        (void)bmp5_get_regs(BMP5_REG_OSR_CONFIG, &osr_cfg, 1, &g_bmp5_dev);
        (void)bmp5_get_regs(BMP5_REG_ODR_CONFIG, &odr_cfg, 1, &g_bmp5_dev);
        UM_DEBUG("BMP581 pwr=%d osr=0x%02X odr=0x%02X\n", pwr, osr_cfg, odr_cfg);
    }

    return 0;
}

int32_t bmp581_init(void)
{
    int32_t ret;

    if (!i2c_shared_lock(2000)) {
        UM_DEBUG("BMP581 init: lock failed\n");
        return -1;
    }

    ret = bmp581_do_init();
    i2c_shared_unlock();
    return ret;
}

static int32_t bmp581_do_read(bmp581_data_t *out_data)
{
    int8_t rslt;
    struct bmp5_sensor_data sensor_data = {0};

    if (out_data == NULL) {
        return -1;
    }

    rslt = bmp5_get_sensor_data(&sensor_data, &g_osr_odr_press_cfg, &g_bmp5_dev);
    if (rslt != BMP5_OK) {
        UM_DEBUG("BMP581 get sensor data failed, rslt=%d\n", rslt);
        return -1;
    }

    out_data->pressure_hpa = sensor_data.pressure / 100.0f;
    out_data->temperature_c = sensor_data.temperature;
    out_data->altitude_m = bmp581_calc_altitude(out_data->pressure_hpa, g_sea_level_hpa);

    return 0;
}

int32_t bmp581_read(bmp581_data_t *out_data)
{
    int32_t ret;

    if (!i2c_shared_lock(2000)) {
        UM_DEBUG("BMP581 read: lock failed\n");
        return -1;
    }

    ret = bmp581_do_read(out_data);
    i2c_shared_unlock();
    return ret;
}

static void bmp581_upload_data(const bmp581_data_t *data)
{
    char time_string[32] = "2026-01-01 00:00:00";
    char *sendData;
    char copy_data[400] = {0};
    char pressure_str[16];
    char temperature_str[16];
    char altitude_str[16];
#if (RTC)
    struct tm time;
    rtc_get_time_pcf8563(&time);
    time_tm_to_string(time_string, sizeof(time_string), &time);
#endif

    snprintf(pressure_str, sizeof(pressure_str), "%.2f", data->pressure_hpa);
    snprintf(temperature_str, sizeof(temperature_str), "%.2f", data->temperature_c);
    snprintf(altitude_str, sizeof(altitude_str), "%.2f", data->altitude_m);

    cJSON *root_obj = cJSON_CreateObject();
    if (root_obj == NULL) {
        return;
    }

    cJSON_AddStringToObject(root_obj, "SN", (char *)g_syscfg.SerialNumber);
    cJSON_AddStringToObject(root_obj, "operation", "REPORT");
    cJSON_AddStringToObject(root_obj, "resource", "sensor");

    cJSON *data_obj = cJSON_CreateObject();
    if (data_obj != NULL) {
        cJSON_AddItemToObject(root_obj, "data", data_obj);
        cJSON_AddStringToObject(data_obj, "pressure_hpa", pressure_str);
        cJSON_AddStringToObject(data_obj, "temperature_c", temperature_str);
        cJSON_AddStringToObject(data_obj, "altitude_m", altitude_str);
        cJSON_AddStringToObject(data_obj, "time", time_string);
    }

    sendData = cJSON_PrintUnformatted(root_obj);
    if (sendData != NULL) {
        strncpy(copy_data, sendData, sizeof(copy_data) - 1);
        cJSON_free((void *)sendData);
    }
    cJSON_Delete(root_obj);

    if (copy_data[0] != '\0') {
        mqtt_rt_data_publish(copy_data, strlen(copy_data));
    }
}

static void bmp581_sensor_task(void *argument)
{
    (void)argument;

    while (1) {
        bmp581_data_t data = {0};
        if (bmp581_read(&data) == 0) {
            UM_DEBUG("BMP581: %.2f hPa, %.2f C, %.2f m\n",
                     data.pressure_hpa, data.temperature_c, data.altitude_m);
            bmp581_upload_data(&data);
        }
        osDelay(BMP581_SAMPLE_INTERVAL_MS);
    }
}

void bmp581_task_create(void)
{
    osThreadAttr_t attr = {0};
    attr.name = "bmp581_sensor";
    attr.stack_size = 4096;
    attr.priority = osPriorityNormal;

    if (osThreadNew(bmp581_sensor_task, NULL, &attr) == NULL) {
        UM_DEBUG("BMP581 sensor task create failed\n");
    }
}
