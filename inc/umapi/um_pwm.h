#ifndef _UM_PWM_H_
#define _UM_PWM_H_

#include <stdint.h>
#include <stdbool.h>
#include "um_errno.h"

#define UM_PWM_MAX_GROUP    5

/**
 * @brief PWM通道枚举
 * @details 定义系统中可用的PWM通道
 */
typedef enum{
    UM_PWM_0 = 0,           /*!< PWM通道0 */
    UM_PWM_1,               /*!< PWM通道1 */
    UM_PWM_NUM              /*!< PWM通道总数 */
} um_pwm_num_e;

typedef enum {
    UM_PWM_PERIOD_TYPE_NS  = 1,
    UM_PWM_PERIOD_TYPE_US  = 2,
    UM_PWM_PERIOD_TYPE_MS  = 3,
    UM_PWM_PERIOD_TYPE_MAX = 5,
} um_pwm_period_type_e;
    
/**
 * @brief PWM配置结构体
 * @details 用于获取PWM通道的状态信息
 */
typedef struct {
    uint8_t  cfg_num;                           /*!< PWM配置的组数 */
    um_pwm_period_type_e period_type[UM_PWM_MAX_GROUP];     /*!< PWM周期类型*/
    uint32_t period[UM_PWM_MAX_GROUP];          /*!< PWM周期，最多可以设置5组 */
    uint32_t duty[UM_PWM_MAX_GROUP];            /*!< PWM占空比(高电平时间)，最多可以设置5组 */
}um_pwm_cfg_t;

/**
 * @brief 设置pwm组数
 * @details 设置pwm组数
 *
 * @param[in] channel PWM通道号，参见 @ref um_pwm_num_e
 * @param[in] pwm_cfg PWM设置结构体，参见 @ref um_pwm_cfg_t
 
 * @return 操作结果，参见 @ref um_err_code_e
 */
int um_pwm_set_cfg(um_pwm_num_e channel, um_pwm_cfg_t pwm_cfg);

/**
 * @brief 获取pwm设置
 * @details 获取pwm设置
 *
 * @param[in] channel PWM通道号，参见 @ref um_pwm_num_e
 * @param[in] pwm_cfg PWM设置结构体，参见 @ref um_pwm_cfg_t
 
 * @return 操作结果，参见 @ref um_err_code_e
 */
int um_pwm_get_cfg(um_pwm_num_e channel, um_pwm_cfg_t* pwm_cfg);

/**
 * @brief 初始化PWM通道
 * @details 初始化指定PWM通道的硬件资源
 *
 * @param[in] channel PWM通道号，参见 @ref um_pwm_num_e
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @note 使用PWM功能前必须先调用此函数
 */
int um_pwm_init(um_pwm_num_e channel);

/**
 * @brief 启动PWM输出
 * @details 配置并启动指定PWM通道的信号输出
 *
 * @param[in] channel PWM通道号，参见 @ref um_pwm_num_e
 * @param[in] cycles  PWM循环周期数，配置为0则永久循环。
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @note 启动前必须先调用um_pwm_init初始化
 * @warning 当cfg配置只有一组周期时，循环不管设置几次都是永久循环。
 *          当设置为2组及以上周期时，输出循环cycles的次数。
 *          pwm设置组数以um_pwm_cfg_t的cfg_num为准
 *
 */
int um_pwm_start(um_pwm_num_e channel, uint32_t cycles);

int um_pwm_get_ticks_per_us(uint32_t *ticks_per_us);

int um_pwm_apply_running_ticks(um_pwm_num_e channel, uint32_t low_ticks, uint32_t high_ticks, uint8_t scale_factor);

/**
 * @brief 停止PWM输出
 * @details 停止指定PWM通道的信号输出
 *
 * @param[in] channel PWM通道号，参见 @ref um_pwm_num_e
 *
 * @return 操作结果，参见 @ref um_err_code_e
 */
int um_pwm_stop(um_pwm_num_e channel);

/**
 * @brief 去初始化PWM通道
 * @details 释放指定PWM通道的硬件资源
 *
 * @param[in] channel PWM通道号，参见 @ref um_pwm_num_e
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @note 反初始化后需要重新调用um_pwm_init才能使用
 */
int um_pwm_deinit(um_pwm_num_e channel);

#endif
