#include "elevator_floor.h"
#include "bmp581.h"
#include "device_config.h"
#include "um_nv.h"
#include "um_os.h"
#include "um_sys.h"
#include "user.h"
#include "connect_mqtt.h"
#include "cJSON.h"
#include "db.h"
#include "pcf8563.h"
#include "math.h"
#include "string.h"
#include "stdio.h"

#define ELEV_NV_KEY                 UM_NV_OC_CUSTOM_KEY_ID_2
#define ELEV_NV_MAGIC               0xA5
#define ELEV_NV_VERSION             1

#define ELEV_PRESSURE_FILTER_ALPHA  0.15f
#define ELEV_STATIONARY_TIMEOUT_MS  1000
#define ELEV_SAVE_DELAY_MS          5000
#define ELEV_MAX_SINGLE_TRAVEL      25

typedef struct {
    uint8_t  magic;
    uint8_t  version;
    int8_t   ref_floor;
    int8_t   current_floor;
    uint8_t  reserved[2];
    float    ref_pressure_hpa;
    float    floor_height_m;
    uint64_t valid_floor_bitmap;
    uint16_t crc16;
} elev_floor_nv_t;

typedef struct {
    int16_t  floor;
    float    pressure_hpa;
    float    height_m;
    uint8_t  valid;
    uint8_t  visit_count;
} elev_floor_entry_t;

static struct {
    int16_t             ref_floor;
    float               ref_pressure_hpa;
    float               floor_height_m;
    float               pressure_filtered_hpa;
    int16_t             current_floor;
    bool                floor_valid;
    elev_motion_state_t motion;
    elev_direction_t    direction;
    uint32_t            stabilizing_start_tick;
    uint32_t            last_save_tick;
    bool                nv_dirty;
    uint64_t            valid_floor_bitmap;
    elev_floor_entry_t  floor_map[ELEV_FLOOR_MAX_FLOOR - ELEV_FLOOR_MIN_FLOOR + 1];
} g_elev = {0};

static uint16_t elev_crc16(const uint8_t *data, uint16_t len)
{
    uint16_t crc = 0xFFFF;
    for (uint16_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (uint8_t j = 0; j < 8; j++) {
            crc = (crc & 1) ? ((crc >> 1) ^ 0xA001) : (crc >> 1);
        }
    }
    return crc;
}

static int32_t elev_find_map_index(int16_t floor)
{
    if ((floor < ELEV_FLOOR_MIN_FLOOR) || (floor > ELEV_FLOOR_MAX_FLOOR)) {
        return -1;
    }
    return (int32_t)(floor - ELEV_FLOOR_MIN_FLOOR);
}

static elev_floor_entry_t *elev_get_floor_entry(int16_t floor)
{
    int32_t idx = elev_find_map_index(floor);
    if (idx < 0) {
        return NULL;
    }
    return &g_elev.floor_map[idx];
}

static void elev_update_floor_entry(int16_t floor, float pressure_hpa, float height_m)
{
    elev_floor_entry_t *entry = elev_get_floor_entry(floor);
    if (entry == NULL) {
        return;
    }

    if (!entry->valid) {
        if (entry->visit_count == 0) {
            entry->floor = floor;
            entry->pressure_hpa = pressure_hpa;
            entry->height_m = height_m;
            entry->visit_count = 1;
        } else {
            entry->pressure_hpa = entry->pressure_hpa * 0.7f + pressure_hpa * 0.3f;
            entry->height_m = entry->height_m * 0.7f + height_m * 0.3f;
            entry->visit_count++;
            if (entry->visit_count >= 2) {
                entry->valid = 1;
                g_elev.valid_floor_bitmap |= ((uint64_t)1 << (uint32_t)elev_find_map_index(floor));
                g_elev.nv_dirty = true;
            }
        }
    } else {
        entry->pressure_hpa = entry->pressure_hpa * 0.9f + pressure_hpa * 0.1f;
        entry->height_m = entry->height_m * 0.9f + height_m * 0.1f;
    }
}

static int32_t elev_load_nv(void)
{
    int32_t ret;
    uint16_t len = 0;
    elev_floor_nv_t nv;

    ret = um_nv_read(ELEV_NV_KEY, sizeof(nv), &len, (uint8_t *)&nv);
    if (ret != UM_ERR_OK) {
        UM_DEBUG("elev_floor: NV read failed or not exist, ret=%d\n", ret);
        return -1;
    }

    if ((len != sizeof(nv)) || (nv.magic != ELEV_NV_MAGIC) || (nv.version != ELEV_NV_VERSION)) {
        UM_DEBUG("elev_floor: NV invalid, len=%d, magic=0x%02X, version=%d\n", len, nv.magic, nv.version);
        return -1;
    }

    if (nv.crc16 != elev_crc16((const uint8_t *)&nv, sizeof(nv) - sizeof(nv.crc16))) {
        UM_DEBUG("elev_floor: NV CRC error\n");
        return -1;
    }

    g_elev.ref_floor = nv.ref_floor;
    g_elev.current_floor = nv.current_floor;
    g_elev.ref_pressure_hpa = nv.ref_pressure_hpa;
    g_elev.floor_height_m = nv.floor_height_m;
    g_elev.valid_floor_bitmap = nv.valid_floor_bitmap;

    UM_DEBUG("elev_floor: NV loaded, ref_floor=%d, current_floor=%d, ref_pressure=%.2f\n",
             g_elev.ref_floor, g_elev.current_floor, g_elev.ref_pressure_hpa);

    /* 恢复已标定楼层位图到映射表 */
    for (int16_t f = ELEV_FLOOR_MIN_FLOOR; f <= ELEV_FLOOR_MAX_FLOOR; f++) {
        int32_t idx = elev_find_map_index(f);
        if (idx < 0) continue;
        if (g_elev.valid_floor_bitmap & ((uint64_t)1 << (uint32_t)idx)) {
            g_elev.floor_map[idx].floor = f;
            g_elev.floor_map[idx].valid = 1;
            g_elev.floor_map[idx].visit_count = 3;
            g_elev.floor_map[idx].height_m = (float)(f - g_elev.ref_floor) * g_elev.floor_height_m;
            g_elev.floor_map[idx].pressure_hpa = 0.0f; /* 运行中重新学习气压 */
        }
    }

    return 0;
}

static int32_t elev_do_save_nv(void)
{
    int32_t ret;
    elev_floor_nv_t nv;

    memset(&nv, 0, sizeof(nv));
    nv.magic = ELEV_NV_MAGIC;
    nv.version = ELEV_NV_VERSION;
    nv.ref_floor = (int8_t)g_elev.ref_floor;
    nv.current_floor = (int8_t)g_elev.current_floor;
    nv.ref_pressure_hpa = g_elev.ref_pressure_hpa;
    nv.floor_height_m = g_elev.floor_height_m;
    nv.valid_floor_bitmap = g_elev.valid_floor_bitmap;
    nv.crc16 = elev_crc16((const uint8_t *)&nv, sizeof(nv) - sizeof(nv.crc16));

    ret = um_nv_write(ELEV_NV_KEY, (const uint8_t *)&nv, sizeof(nv));
    if (ret != UM_ERR_OK) {
        UM_DEBUG("elev_floor: NV write failed, ret=%d\n", ret);
        return -1;
    }

    g_elev.nv_dirty = false;
    g_elev.last_save_tick = osKernelGetTickCount();
    UM_DEBUG("elev_floor: NV saved, current_floor=%d\n", g_elev.current_floor);
    return 0;
}

int32_t elevator_floor_save_nv(void)
{
    return elev_do_save_nv();
}

static void elev_check_and_save_nv(void)
{
    if (!g_elev.nv_dirty) {
        return;
    }

    uint32_t now = osKernelGetTickCount();
    if ((now - g_elev.last_save_tick) < ELEV_SAVE_DELAY_MS) {
        return;
    }

    elev_do_save_nv();
}

static float elev_pressure_to_height(float pressure_hpa)
{
    if ((pressure_hpa <= 0.0f) || (g_elev.ref_pressure_hpa <= 0.0f)) {
        return 0.0f;
    }
    return 44330.0f * (1.0f - powf(pressure_hpa / g_elev.ref_pressure_hpa, 1.0f / 5.255f));
}

static int16_t elev_estimate_floor(float pressure_hpa)
{
    float height = elev_pressure_to_height(pressure_hpa);
    int16_t floor = (int16_t)roundf(height / g_elev.floor_height_m) + g_elev.ref_floor;
    return floor;
}

static void elev_match_floor(float pressure_hpa)
{
    int16_t candidate;
    elev_floor_entry_t *entry;
    float best_diff = 9999.0f;
    int16_t best_floor = 0;
    bool found = false;

    /* 优先匹配已标定楼层 */
    for (int16_t f = ELEV_FLOOR_MIN_FLOOR; f <= ELEV_FLOOR_MAX_FLOOR; f++) {
        entry = elev_get_floor_entry(f);
        if ((entry == NULL) || (!entry->valid)) {
            continue;
        }
        float diff = fabsf(entry->pressure_hpa - pressure_hpa);
        if (diff < best_diff) {
            best_diff = diff;
            best_floor = f;
            found = true;
        }
    }

    if (found && (best_diff < 40.0f)) {
        candidate = best_floor;
    } else {
        candidate = elev_estimate_floor(pressure_hpa);
    }

    /* 约束楼层变化幅度 */
    if (g_elev.floor_valid && (g_elev.current_floor != 0)) {
        int16_t delta = candidate - g_elev.current_floor;
        if (delta > ELEV_MAX_SINGLE_TRAVEL) {
            candidate = g_elev.current_floor + ELEV_MAX_SINGLE_TRAVEL;
        } else if (delta < -ELEV_MAX_SINGLE_TRAVEL) {
            candidate = g_elev.current_floor - ELEV_MAX_SINGLE_TRAVEL;
        }
    }

    if ((candidate < ELEV_FLOOR_MIN_FLOOR) || (candidate > ELEV_FLOOR_MAX_FLOOR)) {
        g_elev.floor_valid = false;
        g_elev.current_floor = -1;
        return;
    }

    /* 更新映射表 */
    float height = elev_pressure_to_height(pressure_hpa);
    elev_update_floor_entry(candidate, pressure_hpa, height);

    if (candidate != g_elev.current_floor) {
        g_elev.current_floor = candidate;
        g_elev.nv_dirty = true;
        UM_DEBUG("elev_floor: floor changed to %d, pressure=%.2f, height=%.2f\n",
                 g_elev.current_floor, pressure_hpa, height);
    }

    g_elev.floor_valid = true;
}

static void elev_publish_floor(void)
{
    char time_string[32] = "2026-01-01 00:00:00";
    char *sendData;
    char copy_data[400] = {0};
    char pressure_str[16];
    char height_str[16];
    const char *motion_str;
    const char *dir_str;
#if (RTC)
    struct tm time;
    rtc_get_time_pcf8563(&time);
    time_tm_to_string(time_string, sizeof(time_string), &time);
#endif

    switch (g_elev.motion) {
        case ELEV_MOTION_STATIONARY:
        case ELEV_MOTION_STABILIZING:
            motion_str = "stationary";
            break;
        case ELEV_MOTION_MOVING_UP:
        case ELEV_MOTION_MOVING_DOWN:
            motion_str = "moving";
            break;
        default:
            motion_str = "unknown";
            break;
    }

    switch (g_elev.direction) {
        case ELEV_DIR_UP:    dir_str = "up"; break;
        case ELEV_DIR_DOWN:  dir_str = "down"; break;
        default:             dir_str = "none"; break;
    }

    snprintf(pressure_str, sizeof(pressure_str), "%.2f", g_elev.pressure_filtered_hpa);
    snprintf(height_str, sizeof(height_str), "%.2f", g_elev.pressure_filtered_hpa > 0.0f ? elev_pressure_to_height(g_elev.pressure_filtered_hpa) : 0.0f);

    cJSON *root_obj = cJSON_CreateObject();
    if (root_obj == NULL) {
        return;
    }

    cJSON_AddStringToObject(root_obj, "SN", (char *)g_syscfg.SerialNumber);
    cJSON_AddStringToObject(root_obj, "operation", "REPORT");
    cJSON_AddStringToObject(root_obj, "resource", "elevator");

    cJSON *data_obj = cJSON_CreateObject();
    if (data_obj != NULL) {
        cJSON_AddItemToObject(root_obj, "data", data_obj);
        cJSON_AddNumberToObject(data_obj, "floor", g_elev.current_floor);
        cJSON_AddNumberToObject(data_obj, "floor_valid", g_elev.floor_valid ? 1 : 0);
        cJSON_AddStringToObject(data_obj, "motion", motion_str);
        cJSON_AddStringToObject(data_obj, "direction", dir_str);
        cJSON_AddStringToObject(data_obj, "pressure_hpa", pressure_str);
        cJSON_AddStringToObject(data_obj, "height_m", height_str);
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

void elevator_floor_on_motion_state(elev_motion_state_t motion, elev_direction_t dir)
{
    g_elev.motion = motion;
    g_elev.direction = dir;

    if (motion == ELEV_MOTION_STABILIZING) {
        g_elev.stabilizing_start_tick = osKernelGetTickCount();
        return;
    }

    if (motion != ELEV_MOTION_STATIONARY) {
        return;
    }

    /* 静止稳定后读取气压并匹配楼层 */
    bmp581_data_t bmp_data = {0};
    if (bmp581_read(&bmp_data) != 0) {
        UM_DEBUG("elev_floor: BMP581 read failed\n");
        return;
    }

    if (g_elev.pressure_filtered_hpa <= 0.0f) {
        g_elev.pressure_filtered_hpa = bmp_data.pressure_hpa;
    } else {
        g_elev.pressure_filtered_hpa = g_elev.pressure_filtered_hpa * (1.0f - ELEV_PRESSURE_FILTER_ALPHA)
                                     + bmp_data.pressure_hpa * ELEV_PRESSURE_FILTER_ALPHA;
    }

    int16_t prev_floor = g_elev.current_floor;
    elev_match_floor(g_elev.pressure_filtered_hpa);

    if ((g_elev.current_floor != prev_floor) || (!g_elev.floor_valid && g_elev.current_floor > 0)) {
        elev_publish_floor();
        g_elev.nv_dirty = true;
    }
}

int32_t elevator_floor_set_floor(int16_t floor)
{
    bmp581_data_t bmp_data = {0};

    if ((floor < ELEV_FLOOR_MIN_FLOOR) || (floor > ELEV_FLOOR_MAX_FLOOR)) {
        return -1;
    }

    if (bmp581_read(&bmp_data) != 0) {
        UM_DEBUG("elev_floor: BMP581 read failed during set_floor\n");
        return -1;
    }

    g_elev.ref_floor = floor;
    g_elev.ref_pressure_hpa = bmp_data.pressure_hpa;
    g_elev.current_floor = floor;
    g_elev.floor_valid = true;
    g_elev.pressure_filtered_hpa = bmp_data.pressure_hpa;

    /* 清空旧映射表，重新标定 */
    memset(g_elev.floor_map, 0, sizeof(g_elev.floor_map));
    g_elev.valid_floor_bitmap = 0;
    elev_update_floor_entry(floor, bmp_data.pressure_hpa, 0.0f);

    g_elev.nv_dirty = true;
    UM_DEBUG("elev_floor: set floor %d, ref_pressure=%.2f\n", floor, g_elev.ref_pressure_hpa);
    elev_do_save_nv();
    elev_publish_floor();
    return 0;
}

int32_t elevator_floor_set_ref_pressure(float pressure_hpa)
{
    if (pressure_hpa <= 0.0f) {
        return -1;
    }
    g_elev.ref_pressure_hpa = pressure_hpa;
    g_elev.nv_dirty = true;
    UM_DEBUG("elev_floor: set ref_pressure=%.2f\n", pressure_hpa);
    return 0;
}

int32_t elevator_floor_set_floor_height(float height_m)
{
    if (height_m <= 0.0f) {
        return -1;
    }
    g_elev.floor_height_m = height_m;
    g_elev.nv_dirty = true;
    UM_DEBUG("elev_floor: set floor_height=%.2f\n", height_m);
    return 0;
}

void elevator_floor_get_info(elev_floor_info_t *info)
{
    if (info == NULL) {
        return;
    }
    info->floor = g_elev.current_floor;
    info->floor_valid = g_elev.floor_valid;
    info->motion = g_elev.motion;
    info->direction = g_elev.direction;
    info->pressure_hpa = g_elev.pressure_filtered_hpa;
    info->height_m = (g_elev.pressure_filtered_hpa > 0.0f) ? elev_pressure_to_height(g_elev.pressure_filtered_hpa) : 0.0f;
}

static void elevator_floor_task(void *argument)
{
    (void)argument;

    while (1) {
        elev_check_and_save_nv();
        osDelay(1000);
    }
}

int32_t elevator_floor_init(void)
{
    int32_t ret;

    g_elev.ref_floor = 1;
    g_elev.floor_height_m = ELEV_FLOOR_DEFAULT_HEIGHT_M;
    g_elev.current_floor = -1;
    g_elev.floor_valid = false;
    g_elev.motion = ELEV_MOTION_UNKNOWN;
    g_elev.direction = ELEV_DIR_NONE;
    g_elev.last_save_tick = osKernelGetTickCount();

    ret = elev_load_nv();
    if (ret != 0) {
        UM_DEBUG("elev_floor: no valid NV, auto calibrate to floor 1 after boot\n");
        /* 首次上电，等待静止后自动标定 1 楼 */
    }

    UM_DEBUG("elev_floor init ok, ref_floor=%d\n", g_elev.ref_floor);
    return 0;
}

void elevator_floor_task_create(void)
{
    osThreadAttr_t attr = {0};
    attr.name = "elevator_floor";
    attr.stack_size = 4096;
    attr.priority = osPriorityNormal;

    if (osThreadNew(elevator_floor_task, NULL, &attr) == NULL) {
        UM_DEBUG("elevator_floor task create failed\n");
    }
}
