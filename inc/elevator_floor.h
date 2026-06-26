#ifndef __ELEVATOR_FLOOR_H__
#define __ELEVATOR_FLOOR_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "stdint.h"
#include "stdbool.h"

#define ELEV_FLOOR_MAX_FLOOR            40
#define ELEV_FLOOR_MIN_FLOOR            (-5)
#define ELEV_FLOOR_DEFAULT_HEIGHT_M     3.0f

/* 运动状态 */
typedef enum {
    ELEV_MOTION_UNKNOWN = 0,
    ELEV_MOTION_STATIONARY,
    ELEV_MOTION_STABILIZING,
    ELEV_MOTION_MOVING_UP,
    ELEV_MOTION_MOVING_DOWN,
} elev_motion_state_t;

typedef enum {
    ELEV_DIR_NONE = 0,
    ELEV_DIR_UP,
    ELEV_DIR_DOWN,
} elev_direction_t;

typedef struct {
    int16_t     floor;
    bool        floor_valid;
    elev_motion_state_t motion;
    elev_direction_t    direction;
    float       pressure_hpa;
    float       height_m;
} elev_floor_info_t;

/* 初始化和任务 */
int32_t elevator_floor_init(void);
void elevator_floor_task_create(void);

/* 供 bmi160_adapter 调用，通知 IMU 状态变化 */
void elevator_floor_on_motion_state(elev_motion_state_t motion, elev_direction_t dir);

/* 手动标定接口，也可供 MQTT 调用 */
int32_t elevator_floor_set_floor(int16_t floor);
int32_t elevator_floor_set_ref_pressure(float pressure_hpa);
int32_t elevator_floor_set_floor_height(float height_m);

/* 查询当前楼层信息 */
void elevator_floor_get_info(elev_floor_info_t *info);

/* 强制保存 NV */
int32_t elevator_floor_save_nv(void);

#ifdef __cplusplus
}
#endif

#endif
