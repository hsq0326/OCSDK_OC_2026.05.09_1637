#include "bmi160_adapter.h"
#include "bmi160_drv.h"
#include "device_config.h"
#include "um_i2c.h"
#include "um_gpio.h"
#include "um_os.h"
#include "um_sys.h"
#include "user.h"
#include "connect_mqtt.h"
#include "cJSON.h"
#include "db.h"
#include "i2c_shared.h"
#include "pcf8563.h"
#include "math.h"
#include "string.h"
#include "stdio.h"

#define BMI160_ADAPTER_I2C_ADDR_U8  ((uint8_t)BMI160_ADAPTER_I2C_ADDR)
#define BMI160_ADAPTER_TIMEOUT_MS   (1000)

/* 默认量程与 ODR */
#define BMI160_ACCEL_RANGE          BMI160_ACCEL_RANGE_4G
#define BMI160_GYRO_RANGE           BMI160_GYRO_RANGE_500_DPS
#define BMI160_ACCEL_ODR            BMI160_ACCEL_ODR_100HZ
#define BMI160_GYRO_ODR             BMI160_GYRO_ODR_100HZ

#define BMI160_MOTION_STATIONARY_TH 0.05f   /* g */
#define BMI160_MOTION_MOVE_TH       0.10f   /* g */
#define BMI160_MOTION_ACCEL_TH      0.12f   /* g */
#define BMI160_STATIONARY_TIME_MS   500
#define BMI160_STABILIZING_TIME_MS  1000
#define BMI160_MOTION_DEBOUNCE_MS   50

/* BMI160 中断信号量，最大计数 256，避免高频中断丢失 */
#define BMI160_ISR_SEM_MAX_COUNT    (256)

static struct bmi160_dev g_bmi160_dev;
static osSemaphoreId_t g_bmi160_sem = NULL;

static volatile uint32_t g_bmi160_isr_count = 0;
static volatile uint32_t g_bmi160_task_count = 0;
static volatile uint32_t g_bmi160_read_fail_count = 0;
static volatile uint32_t g_bmi160_last_isr_tick = 0;

static struct {
    elev_motion_state_t state;
    elev_direction_t    direction;
    uint32_t            state_enter_tick;
    uint32_t            stationary_count;
    float               accel_x;
    float               accel_y;
    float               accel_z;
    float               gyro_x;
    float               gyro_y;
    float               gyro_z;
    float               temperature;
} g_motion = {0};

static void bmi160_adapter_delay_ms(uint32_t period)
{
    if (period == 0) {
        return;
    }
    osDelay(period);
}

static int32_t bmi160_adapter_i2c_bus_open(void)
{
    um_i2c_cfg_t cfg = {
        .addr_type = UM_I2C_ADDR_TYPE_7BIT,
        .mode = UM_I2C_MODE_MASTER,
        .clk = UM_I2C_CLK_100KHZ,
        .timeout_ms = BMI160_ADAPTER_TIMEOUT_MS
    };
    return i2c_shared_open(&cfg);
}

static int8_t bmi160_adapter_i2c_read(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len)
{
    int32_t ret;
    (void)dev_addr;

    if (!i2c_shared_is_opened()) {
        if (bmi160_adapter_i2c_bus_open() != 0) {
            return BMI160_E_COM_FAIL;
        }
    }

    ret = i2c_shared_write_read(BMI160_ADAPTER_I2C_ADDR_U8, &reg_addr, 1, data, len);
    if (ret != UM_I2C_OK) {
        UM_DEBUG("BMI160 I2C read failed, ret=%d\n", ret);
        return BMI160_E_COM_FAIL;
    }
    return BMI160_OK;
}

static int8_t bmi160_adapter_i2c_write(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len)
{
    int32_t ret;
    uint8_t buf[UM_I2C_MAX_TRANSFER_SIZE];
    (void)dev_addr;

    if ((len == 0) || (len >= UM_I2C_MAX_TRANSFER_SIZE)) {
        return BMI160_E_COM_FAIL;
    }

    if (!i2c_shared_is_opened()) {
        if (bmi160_adapter_i2c_bus_open() != 0) {
            return BMI160_E_COM_FAIL;
        }
    }

    buf[0] = reg_addr;
    memcpy(&buf[1], data, len);
    ret = i2c_shared_write(BMI160_ADAPTER_I2C_ADDR_U8, buf, len + 1);
    if (ret != UM_I2C_OK) {
        UM_DEBUG("BMI160 I2C write failed, ret=%d\n", ret);
        return BMI160_E_COM_FAIL;
    }
    return BMI160_OK;
}

static float bmi160_adapter_accel_to_g(int16_t raw)
{
    float lsb_per_g;

    switch (BMI160_ACCEL_RANGE) {
        case BMI160_ACCEL_RANGE_2G:
            lsb_per_g = 16384.0f;
            break;
        case BMI160_ACCEL_RANGE_4G:
            lsb_per_g = 8192.0f;
            break;
        case BMI160_ACCEL_RANGE_8G:
            lsb_per_g = 4096.0f;
            break;
        case BMI160_ACCEL_RANGE_16G:
            lsb_per_g = 2048.0f;
            break;
        default:
            lsb_per_g = 8192.0f;
            break;
    }

    return ((float)raw) / lsb_per_g;
}

static float bmi160_adapter_gyro_to_dps(int16_t raw)
{
    float lsb_per_dps;

    switch (BMI160_GYRO_RANGE) {
        case BMI160_GYRO_RANGE_125_DPS:
            lsb_per_dps = 262.4f;
            break;
        case BMI160_GYRO_RANGE_250_DPS:
            lsb_per_dps = 131.2f;
            break;
        case BMI160_GYRO_RANGE_500_DPS:
            lsb_per_dps = 65.6f;
            break;
        case BMI160_GYRO_RANGE_1000_DPS:
            lsb_per_dps = 32.8f;
            break;
        case BMI160_GYRO_RANGE_2000_DPS:
            lsb_per_dps = 16.4f;
            break;
        default:
            lsb_per_dps = 65.6f;
            break;
    }

    return ((float)raw) / lsb_per_dps;
}

static float bmi160_adapter_temp_to_c(int16_t raw)
{
    return ((float)raw) * 0.0019528f + 23.0f;
}

static void bmi160_gpio_isr(um_gpio_num_e pin, uint32_t param)
{
    (void)pin;
    (void)param;

    um_gpio_clear_isr(BMI160_ADAPTER_INT_GPIO);  // 清除 GPIO 中断标志
    g_bmi160_isr_count++;
    g_bmi160_last_isr_tick = osKernelGetTickCount();
    UM_DEBUG("BMI160 GPIO ISR fired, cnt=%lu, tick=%lu\n",
             (unsigned long)g_bmi160_isr_count,
             (unsigned long)g_bmi160_last_isr_tick);
    if (g_bmi160_sem != NULL) {
        osSemaphoreRelease(g_bmi160_sem);
    }
}

/* 软件触发中断测试：直接调用 ISR handler，验证软件路径 */
void bmi160_adapter_sw_int_test(uint32_t count)
{
    uint32_t i;
    uint32_t start_isr = g_bmi160_isr_count;
    uint32_t start_task = g_bmi160_task_count;

    UM_DEBUG("BMI160 SW INT test start, count=%lu\n", (unsigned long)count);
    for (i = 0; i < count; i++) {
        bmi160_gpio_isr(BMI160_ADAPTER_INT_GPIO, 0);
        osDelay(osMs2Tick(10));
    }
    osDelay(osMs2Tick(100));
    UM_DEBUG("BMI160 SW INT test done, isr=%lu task=%lu\n",
             (unsigned long)(g_bmi160_isr_count - start_isr),
             (unsigned long)(g_bmi160_task_count - start_task));
}

/* GPIO 回环测试：配置 LOOP GPIO 为输出，产生下降沿 */
void bmi160_adapter_gpio_loop_test(uint32_t count)
{
    uint32_t i;
    int32_t ret;
    uint32_t start_isr = g_bmi160_isr_count;
    uint32_t start_task = g_bmi160_task_count;
    um_gpio_cfg_t gpio_cfg = {0};
    um_gpio_level_e level = UM_GPIO_LEVEL_LOW;

    UM_DEBUG("BMI160 GPIO loop test start, count=%lu, loop gpio=%d\n",
             (unsigned long)count, (int)BMI160_TEST_LOOP_GPIO);

    /* 先禁用 GPIO36 中断，避免 BMI160 真实中断干扰计数 */
    um_gpio_disable_isr(BMI160_ADAPTER_INT_GPIO);

    /* 配置回环 GPIO 为输出，初始高电平 */
    gpio_cfg.mode = UM_GPIO_MODE_ALTERNATE_0;
    gpio_cfg.direction = UM_GPIO_DIRECTION_OUTPUT;
    gpio_cfg.pull = UM_GPIO_PULL_UP;
    ret = um_gpio_init(BMI160_TEST_LOOP_GPIO, &gpio_cfg);
    UM_DEBUG("BMI160 loop GPIO init ret=%d\n", ret);
    if (ret != 0) {
        UM_DEBUG("BMI160 loop GPIO init failed\n");
        um_gpio_enable_isr(BMI160_ADAPTER_INT_GPIO);
        return;
    }

    ret = um_gpio_set_level(BMI160_TEST_LOOP_GPIO, UM_GPIO_LEVEL_HIGH);
    UM_DEBUG("BMI160 loop GPIO set high ret=%d\n", ret);
    osDelay(osMs2Tick(50));
    (void)um_gpio_get_level(BMI160_TEST_LOOP_GPIO, &level);
    UM_DEBUG("BMI160 loop GPIO level after high=%d\n", (int)level);

    for (i = 0; i < count; i++) {
        ret = um_gpio_set_level(BMI160_TEST_LOOP_GPIO, UM_GPIO_LEVEL_LOW);
        if (ret != 0) {
            UM_DEBUG("BMI160 loop GPIO set low failed, ret=%d\n", ret);
        }
        osDelay(osMs2Tick(20));
        ret = um_gpio_set_level(BMI160_TEST_LOOP_GPIO, UM_GPIO_LEVEL_HIGH);
        if (ret != 0) {
            UM_DEBUG("BMI160 loop GPIO set high failed, ret=%d\n", ret);
        }
        osDelay(osMs2Tick(20));
    }
    osDelay(osMs2Tick(100));
    (void)um_gpio_get_level(BMI160_TEST_LOOP_GPIO, &level);
    UM_DEBUG("BMI160 loop GPIO level after test=%d\n", (int)level);

    UM_DEBUG("BMI160 GPIO loop test done, isr=%lu task=%lu\n",
             (unsigned long)(g_bmi160_isr_count - start_isr),
             (unsigned long)(g_bmi160_task_count - start_task));

    /* 恢复 */
    um_gpio_disable_isr(BMI160_ADAPTER_INT_GPIO);
    um_gpio_clear_isr(BMI160_ADAPTER_INT_GPIO);
    um_gpio_enable_isr(BMI160_ADAPTER_INT_GPIO);
}

static int32_t bmi160_adapter_config_int(void)
{
    int8_t rslt;
    struct bmi160_int_settg int_config = {0};
    um_gpio_cfg_t gpio_cfg = {0};

    /* 配置 BMI160 data ready 中断到 INT1 */
    int_config.int_channel = BMI160_INT_CHANNEL_1;
    int_config.int_type = BMI160_ACC_GYRO_DATA_RDY_INT;
    int_config.int_pin_settg.output_en = BMI160_ENABLE;
    int_config.int_pin_settg.output_mode = BMI160_DISABLE;   /* push-pull */
    int_config.int_pin_settg.output_type = BMI160_DISABLE;   /* active low */
    int_config.int_pin_settg.edge_ctrl = BMI160_ENABLE;      /* edge */
    int_config.int_pin_settg.input_en = BMI160_DISABLE;
    int_config.int_pin_settg.latch_dur = BMI160_LATCH_DUR_NONE;

    rslt = bmi160_set_int_config(&int_config, &g_bmi160_dev);
    if (rslt != BMI160_OK) {
        UM_DEBUG("BMI160 config data ready int failed, rslt=%d\n", rslt);
        return -1;
    }

    /* 配置 GPIO36 为输入上拉，下降沿中断 */
    gpio_cfg.mode = UM_GPIO_MODE_ALTERNATE_0;
    gpio_cfg.direction = UM_GPIO_DIRECTION_INPUT;
    gpio_cfg.pull = UM_GPIO_PULL_UP;
    rslt = um_gpio_init(BMI160_ADAPTER_INT_GPIO, &gpio_cfg);
    UM_DEBUG("BMI160 GPIO init ret=%d\n", rslt);
    if (rslt != 0) {
        UM_DEBUG("BMI160 GPIO init failed\n");
        return -1;
    }

    rslt = um_gpio_ie_set(BMI160_ADAPTER_INT_GPIO, UM_GPIO_IE_1);
    UM_DEBUG("BMI160 GPIO ie_set ret=%d\n", rslt);
    if (rslt != 0) {
        UM_DEBUG("BMI160 GPIO ie_set failed\n");
        return -1;
    }

    rslt = um_gpio_register_isr(BMI160_ADAPTER_INT_GPIO, UM_GPIO_INT_TRIG_FALLING, bmi160_gpio_isr);
    UM_DEBUG("BMI160 register ISR ret=%d\n", rslt);
    if (rslt != 0) {
        UM_DEBUG("BMI160 register ISR failed\n");
        return -1;
    }

    rslt = um_gpio_disable_isr(BMI160_ADAPTER_INT_GPIO);
    UM_DEBUG("BMI160 disable ISR ret=%d\n", rslt);
    rslt = um_gpio_clear_isr(BMI160_ADAPTER_INT_GPIO);
    UM_DEBUG("BMI160 clear ISR ret=%d\n", rslt);

    rslt = um_gpio_enable_isr(BMI160_ADAPTER_INT_GPIO);
    UM_DEBUG("BMI160 enable ISR ret=%d\n", rslt);
    if (rslt != 0) {
        UM_DEBUG("BMI160 enable ISR failed\n");
        return -1;
    }

    return 0;
}

static int32_t bmi160_adapter_do_init(void)
{
    int8_t rslt;

    memset(&g_bmi160_dev, 0, sizeof(g_bmi160_dev));
    g_bmi160_dev.id = BMI160_ADAPTER_I2C_ADDR_U8;
    g_bmi160_dev.intf = BMI160_I2C_INTF;
    g_bmi160_dev.read = bmi160_adapter_i2c_read;
    g_bmi160_dev.write = bmi160_adapter_i2c_write;
    g_bmi160_dev.delay_ms = bmi160_adapter_delay_ms;

    rslt = bmi160_init(&g_bmi160_dev);
    if (rslt != BMI160_OK) {
        UM_DEBUG("BMI160 init failed, rslt=%d, chip_id=0x%02X\n", rslt, g_bmi160_dev.chip_id);
        return -1;
    }

    if (g_bmi160_dev.chip_id != BMI160_CHIP_ID) {
        UM_DEBUG("BMI160 invalid chip_id=0x%02X, expected 0x%02X\n", g_bmi160_dev.chip_id, BMI160_CHIP_ID);
        return -1;
    }

    UM_DEBUG("BMI160 chip_id=0x%02X\n", g_bmi160_dev.chip_id);

    /* 加速度计配置 */
    g_bmi160_dev.accel_cfg.odr = BMI160_ACCEL_ODR;
    g_bmi160_dev.accel_cfg.range = BMI160_ACCEL_RANGE;
    g_bmi160_dev.accel_cfg.bw = BMI160_ACCEL_BW_NORMAL_AVG4;
    g_bmi160_dev.accel_cfg.power = BMI160_ACCEL_NORMAL_MODE;

    /* 陀螺仪配置 */
    g_bmi160_dev.gyro_cfg.odr = BMI160_GYRO_ODR;
    g_bmi160_dev.gyro_cfg.range = BMI160_GYRO_RANGE;
    g_bmi160_dev.gyro_cfg.bw = BMI160_GYRO_BW_NORMAL_MODE;
    g_bmi160_dev.gyro_cfg.power = BMI160_GYRO_NORMAL_MODE;

    rslt = bmi160_set_sens_conf(&g_bmi160_dev);
    if (rslt != BMI160_OK) {
        UM_DEBUG("BMI160 set sens conf failed, rslt=%d\n", rslt);
        return -1;
    }

    rslt = bmi160_set_power_mode(&g_bmi160_dev);
    if (rslt != BMI160_OK) {
        UM_DEBUG("BMI160 set power mode failed, rslt=%d\n", rslt);
        return -1;
    }

    if (bmi160_adapter_config_int() != 0) {
        UM_DEBUG("BMI160 config_int failed\n");
        return -1;
    }

    return 0;
}

int32_t bmi160_adapter_init(void)
{
    int32_t ret;

    if (g_bmi160_sem == NULL) {
        g_bmi160_sem = osSemaphoreNew(BMI160_ISR_SEM_MAX_COUNT, 0, NULL);
        if (g_bmi160_sem == NULL) {
            UM_DEBUG("BMI160 semaphore create failed\n");
            return -1;
        }
    }

    if (!i2c_shared_lock(2000)) {
        UM_DEBUG("BMI160 init: lock failed\n");
        return -1;
    }

    ret = bmi160_adapter_do_init();
    i2c_shared_unlock();
    return ret;
}

int32_t bmi160_adapter_read_raw(bmi160_adapter_data_t *out_data)
{
    int8_t rslt;
    struct bmi160_sensor_data accel = {0};
    struct bmi160_sensor_data gyro = {0};
    int16_t temp_raw = 0;

    if (out_data == NULL) {
        return -1;
    }

    rslt = bmi160_get_sensor_data(BMI160_BOTH_ACCEL_AND_GYRO, &accel, &gyro, &g_bmi160_dev);
    if (rslt != BMI160_OK) {
        UM_DEBUG("BMI160 get sensor data failed, rslt=%d\n", rslt);
        return -1;
    }

    rslt = bmi160_get_regs(BMI160_TEMPERATURE_0_ADDR, (uint8_t *)&temp_raw, 2, &g_bmi160_dev);
    if (rslt != BMI160_OK) {
        UM_DEBUG("BMI160 read temp failed, rslt=%d\n", rslt);
        return -1;
    }

    out_data->accel_x_g = bmi160_adapter_accel_to_g(accel.x);
    out_data->accel_y_g = bmi160_adapter_accel_to_g(accel.y);
    out_data->accel_z_g = bmi160_adapter_accel_to_g(accel.z);
    out_data->gyro_x_dps = bmi160_adapter_gyro_to_dps(gyro.x);
    out_data->gyro_y_dps = bmi160_adapter_gyro_to_dps(gyro.y);
    out_data->gyro_z_dps = bmi160_adapter_gyro_to_dps(gyro.z);
    out_data->temperature_c = bmi160_adapter_temp_to_c(temp_raw);

    return 0;
}

int32_t bmi160_adapter_read(bmi160_adapter_data_t *out_data)
{
    int32_t ret;

    if (!i2c_shared_lock(2000)) {
        UM_DEBUG("BMI160 read: lock failed\n");
        return -1;
    }

    ret = bmi160_adapter_read_raw(out_data);
    i2c_shared_unlock();
    return ret;
}

elev_motion_state_t bmi160_adapter_get_motion_state(void)
{
    return g_motion.state;
}

elev_direction_t bmi160_adapter_get_direction(void)
{
    return g_motion.direction;
}

static void bmi160_update_motion_state(const bmi160_adapter_data_t *data)
{
    float accel_mag;
    uint32_t now = osKernelGetTickCount();
    uint32_t duration = now - g_motion.state_enter_tick;

    accel_mag = sqrtf(data->accel_x_g * data->accel_x_g
                    + data->accel_y_g * data->accel_y_g
                    + data->accel_z_g * data->accel_z_g);

    switch (g_motion.state) {
        case ELEV_MOTION_UNKNOWN:
        case ELEV_MOTION_STATIONARY:
            if (accel_mag > (1.0f + BMI160_MOTION_ACCEL_TH)) {
                g_motion.state = ELEV_MOTION_MOVING_UP;
                g_motion.direction = ELEV_DIR_UP;
                g_motion.state_enter_tick = now;
                elevator_floor_on_motion_state(g_motion.state, g_motion.direction);
            } else if (accel_mag < (1.0f - BMI160_MOTION_ACCEL_TH)) {
                g_motion.state = ELEV_MOTION_MOVING_DOWN;
                g_motion.direction = ELEV_DIR_DOWN;
                g_motion.state_enter_tick = now;
                elevator_floor_on_motion_state(g_motion.state, g_motion.direction);
            }
            break;

        case ELEV_MOTION_MOVING_UP:
        case ELEV_MOTION_MOVING_DOWN:
            if (fabsf(accel_mag - 1.0f) < BMI160_MOTION_STATIONARY_TH) {
                g_motion.state = ELEV_MOTION_STABILIZING;
                g_motion.state_enter_tick = now;
                elevator_floor_on_motion_state(g_motion.state, g_motion.direction);
            }
            break;

        case ELEV_MOTION_STABILIZING:
            if (fabsf(accel_mag - 1.0f) > BMI160_MOTION_MOVE_TH) {
                /* 仍在运动，回到 moving */
                if (g_motion.direction == ELEV_DIR_UP) {
                    g_motion.state = ELEV_MOTION_MOVING_UP;
                } else {
                    g_motion.state = ELEV_MOTION_MOVING_DOWN;
                }
                g_motion.state_enter_tick = now;
                elevator_floor_on_motion_state(g_motion.state, g_motion.direction);
            } else if (duration >= BMI160_STABILIZING_TIME_MS) {
                g_motion.state = ELEV_MOTION_STATIONARY;
                g_motion.state_enter_tick = now;
                elevator_floor_on_motion_state(g_motion.state, ELEV_DIR_NONE);
            }
            break;

        default:
            break;
    }
}

static void bmi160_adapter_upload_data(const bmi160_adapter_data_t *data)
{
    char time_string[32] = "2026-01-01 00:00:00";
    char *sendData;
    char copy_data[600] = {0};
    char accel_x_str[16], accel_y_str[16], accel_z_str[16];
    char gyro_x_str[16], gyro_y_str[16], gyro_z_str[16];
    char temp_str[16];
#if (RTC)
    struct tm time;
    rtc_get_time_pcf8563(&time);
    time_tm_to_string(time_string, sizeof(time_string), &time);
#endif

    snprintf(accel_x_str, sizeof(accel_x_str), "%.3f", data->accel_x_g);
    snprintf(accel_y_str, sizeof(accel_y_str), "%.3f", data->accel_y_g);
    snprintf(accel_z_str, sizeof(accel_z_str), "%.3f", data->accel_z_g);
    snprintf(gyro_x_str, sizeof(gyro_x_str), "%.2f", data->gyro_x_dps);
    snprintf(gyro_y_str, sizeof(gyro_y_str), "%.2f", data->gyro_y_dps);
    snprintf(gyro_z_str, sizeof(gyro_z_str), "%.2f", data->gyro_z_dps);
    snprintf(temp_str, sizeof(temp_str), "%.2f", data->temperature_c);

    cJSON *root_obj = cJSON_CreateObject();
    if (root_obj == NULL) {
        return;
    }

    cJSON_AddStringToObject(root_obj, "SN", (char *)g_syscfg.SerialNumber);
    cJSON_AddStringToObject(root_obj, "operation", "REPORT");
    cJSON_AddStringToObject(root_obj, "resource", "imu");

    cJSON *data_obj = cJSON_CreateObject();
    if (data_obj != NULL) {
        cJSON_AddItemToObject(root_obj, "data", data_obj);

        cJSON *accel_obj = cJSON_CreateObject();
        if (accel_obj != NULL) {
            cJSON_AddItemToObject(data_obj, "accel", accel_obj);
            cJSON_AddStringToObject(accel_obj, "x_g", accel_x_str);
            cJSON_AddStringToObject(accel_obj, "y_g", accel_y_str);
            cJSON_AddStringToObject(accel_obj, "z_g", accel_z_str);
        }

        cJSON *gyro_obj = cJSON_CreateObject();
        if (gyro_obj != NULL) {
            cJSON_AddItemToObject(data_obj, "gyro", gyro_obj);
            cJSON_AddStringToObject(gyro_obj, "x_dps", gyro_x_str);
            cJSON_AddStringToObject(gyro_obj, "y_dps", gyro_y_str);
            cJSON_AddStringToObject(gyro_obj, "z_dps", gyro_z_str);
        }

        cJSON_AddStringToObject(data_obj, "temperature_c", temp_str);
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

static void bmi160_isr_task(void *argument)
{
    (void)argument;

    while (1) {
#if BMI160_POLL_MODE
        /* 轮询模式：每 100ms 主动读一次 */
        osDelay(osMs2Tick(100));
        g_bmi160_task_count++;
#else
        /* 中断模式：等待 GPIO 中断触发的信号量 */
        osStatus_t status = osSemaphoreAcquire(g_bmi160_sem, osMs2Tick(1000));
        if (status != osOK) {
            UM_DEBUG("BMI160 ISR task sem timeout, isr=%lu\n", (unsigned long)g_bmi160_isr_count);
            continue;
        }
        g_bmi160_task_count++;
#endif

        bmi160_adapter_data_t data = {0};
        if (!i2c_shared_lock(200)) {
            g_bmi160_read_fail_count++;
            continue;
        }

        if (bmi160_adapter_read_raw(&data) == 0) {
            g_motion.accel_x = data.accel_x_g;
            g_motion.accel_y = data.accel_y_g;
            g_motion.accel_z = data.accel_z_g;
            g_motion.gyro_x = data.gyro_x_dps;
            g_motion.gyro_y = data.gyro_y_dps;
            g_motion.gyro_z = data.gyro_z_dps;
            g_motion.temperature = data.temperature_c;
            bmi160_update_motion_state(&data);
#if !BMI160_POLL_MODE
            UM_DEBUG("BMI160 int read: accel %.3f %.3f %.3f g, gyro %.2f %.2f %.2f dps, temp %.2f C\n",
                     data.accel_x_g, data.accel_y_g, data.accel_z_g,
                     data.gyro_x_dps, data.gyro_y_dps, data.gyro_z_dps,
                     data.temperature_c);
#endif
        } else {
            g_bmi160_read_fail_count++;
        }

        i2c_shared_unlock();
    }
}

static void bmi160_upload_task(void *argument)
{
    (void)argument;

    while (1) {
        osDelay(10000);

        bmi160_adapter_data_t data = {0};
        um_gpio_level_e int_level = UM_GPIO_LEVEL_HIGH;
        data.accel_x_g = g_motion.accel_x;
        data.accel_y_g = g_motion.accel_y;
        data.accel_z_g = g_motion.accel_z;
        data.gyro_x_dps = g_motion.gyro_x;
        data.gyro_y_dps = g_motion.gyro_y;
        data.gyro_z_dps = g_motion.gyro_z;
        data.temperature_c = g_motion.temperature;

        (void)um_gpio_get_level(BMI160_ADAPTER_INT_GPIO, &int_level);

        UM_DEBUG("BMI160: accel %.3f %.3f %.3f g, gyro %.2f %.2f %.2f dps, temp %.2f C, isr=%lu task=%lu fail=%lu int=%d\n",
                 data.accel_x_g, data.accel_y_g, data.accel_z_g,
                 data.gyro_x_dps, data.gyro_y_dps, data.gyro_z_dps,
                 data.temperature_c, (unsigned long)g_bmi160_isr_count,
                 (unsigned long)g_bmi160_task_count, (unsigned long)g_bmi160_read_fail_count,
                 (int)int_level);
        bmi160_adapter_upload_data(&data);
    }
}

void bmi160_adapter_task_create(void)
{
    osThreadAttr_t attr = {0};

    attr.name = "bmi160_isr";
    attr.stack_size = 4096;
    attr.priority = osPriorityAboveNormal;
    if (osThreadNew(bmi160_isr_task, NULL, &attr) == NULL) {
        UM_DEBUG("BMI160 ISR task create failed\n");
    }

    attr.name = "bmi160_upload";
    attr.stack_size = 4096;
    attr.priority = osPriorityNormal;
    if (osThreadNew(bmi160_upload_task, NULL, &attr) == NULL) {
        UM_DEBUG("BMI160 upload task create failed\n");
    }
}
