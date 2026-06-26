#ifndef __BMI160_ADAPTER_H__
#define __BMI160_ADAPTER_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "stdint.h"
#include "stdbool.h"
#include "elevator_floor.h"

#define BMI160_ADAPTER_I2C_ADDR         (0x68)  /* SDO 接 GND */
#define BMI160_ADAPTER_INT_GPIO         UM_GPIO_NUM_36

/* 1: 使用轮询方式读取 BMI160；0: 使用 GPIO 中断方式
 * 当前用于中断准确性诊断，默认 0 */
#define BMI160_POLL_MODE                (1)

/* 中断测试回环 GPIO，需用跳线连接该 GPIO 到 BMI160_ADAPTER_INT_GPIO */
#define BMI160_TEST_LOOP_GPIO           UM_GPIO_NUM_35

typedef struct {
    float accel_x_g;
    float accel_y_g;
    float accel_z_g;
    float gyro_x_dps;
    float gyro_y_dps;
    float gyro_z_dps;
    float temperature_c;
} bmi160_adapter_data_t;

int32_t bmi160_adapter_init(void);
int32_t bmi160_adapter_read(bmi160_adapter_data_t *out_data);
void bmi160_adapter_task_create(void);

/* 读取原始数据（已在 I2C 锁内时使用） */
int32_t bmi160_adapter_read_raw(bmi160_adapter_data_t *out_data);

/* 中断测试接口 */
void bmi160_adapter_sw_int_test(uint32_t count);
void bmi160_adapter_gpio_loop_test(uint32_t count);

/* 查询当前运动状态 */
elev_motion_state_t bmi160_adapter_get_motion_state(void);
elev_direction_t bmi160_adapter_get_direction(void);

#ifdef __cplusplus
}
#endif

#endif
