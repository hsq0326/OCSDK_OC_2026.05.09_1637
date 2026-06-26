/**
 * Copyright (c) @CompanyNameMagicTag 2022-2022. All rights reserved. \n
 *
 * Description: Provides PWM driver api \n
 * Author: @CompanyNameTag \n
 * History: \n
 * 2022-09-16， Create file. \n
 */

#ifndef PWM_H
#define PWM_H

#include <stdint.h>
#include <stdbool.h>
#include "errcode.h"
#include "securec.h"
#include "soc_mem.h"
#include "platform_core.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif /* __cplusplus */
#endif /* __cplusplus */

/**
 * @defgroup drivers_driver_pwm PWM
 * @ingroup  drivers_driver
 * @{
 */

#define PWM_CYCLES_MAX_NUMBER      32767  /* Max number of PWM cycles */
#define PWM_MAX_DUTY_CYCLE         1000
#define PWM_DEFAULT_CLOCK          26000000

/**
 * The min duty(on phase times) in nano second equal the time of 1 tick
 * The max duty(on phase times) in nano second equal the times of 16777215 ticks
 * The value 16777215 means (2^8 * 65536 - 1), (8 = max scale, 65536 = max high count)
*/
#define PWM_MAX_DUTY_IN_NS          ((16777215 / g_ticks_per_us) * 1000)
#define PWM_MIN_DUTY_IN_NS          ((1 * 1000) / g_ticks_per_us)

#define PWM_MAX_DUTY_IN_US          (16777215 / g_ticks_per_us)
#define PWM_MIN_DUTY_IN_US          1

#define PWM_MAX_DUTY_IN_MS          (PWM_MAX_DUTY_IN_US / 1000)
#define PWM_MIN_DUTY_IN_MS          1

typedef enum {
    PWM_PERIOD_TYPE_TICK,
    PWM_PERIOD_TYPE_NS,
    PWM_PERIOD_TYPE_US,
    PWM_PERIOD_TYPE_MS,
    PWM_PERIOD_TYPE_US_DUTY_CYCLE,
    PWM_PERIOD_TYPE_MAX,
} pwm_period_type;

typedef struct {
    uint16_t on_ticks;    /** Clock cycles spent in on phase */
    uint16_t off_ticks;   /** Clock cycles spent in off phase */
    uint8_t scale_factor; /** scaling factor */
    uint8_t repeat_count; /** number of times to repeat data pattern */
} pwm_data;

typedef struct {
    pwm_data *data;             /** PWM data buffer pointer */
    uint32_t data_length;       /** PWM data length */
    uint32_t cycles;            /** iterations of pwm_data to execute */
    uint32_t data_pos;          /** Current PWM data position */
    uint32_t cycles_to_execute; /** Current PWM cycles left to execute */
} pwm_state;

/** PWM data */
typedef struct {
    pwm_period_type type;
    union {
        struct {
            uint32_t on_period;
            uint32_t off_period;
        } pwm_cycles;

        struct {
            uint32_t period;
            uint32_t duty_cycle;
        } pwm_duty;
    } pwm_data;
    uint8_t repeat_count;
} pwm_clock_data;

typedef struct {
    pwm_clock_data *pwm_data;
    uint16_t length;
    uint32_t cycles;
} pwm_configuration;

/**
 * @if Eng
 * @brief  Definition of PWM configuration.
 * @else
 * @brief  PWM配置类型定义。
 * @endif
 */
typedef struct pwm_config {
    uint32_t low_time;               /*!< @if Eng PWM working clock cycle count low level part,
                                                  PWM work frequency @ref uapi_pwm_get_frequency().
                                          @else   PWM工作时钟周期计数个数低电平部分，
                                                  频率参考 @ref uapi_pwm_get_frequency()。  @endif */
    uint32_t high_time;              /*!< @if Eng PWM working clock cycle count high level part,
                                                  PWM work frequency @ref uapi_pwm_get_frequency().
                                          @else   PWM工作时钟周期计数个数高电平部分，
                                                  频率参考 @ref uapi_pwm_get_frequency()。  @endif */
    uint32_t offset_time;            /*!< @if Eng PWM offset time.
                                          @else   PWM相位。  @endif */
    uint16_t cycles;                 /*!< @if Eng PWM cycles, range:0~32767 (15bit).
                                          @else   PWM重复周期，范围：0~32767 (15bit)。  @endif */
    uint16_t scaler;                 /*!< @if Eng PWM frequency divider.
                                          @else   PWM分频系数。  @endif */
    bool repeat;                     /*!< @if Eng Flag to indicate PWM should output continuously.
                                          @else   指示PWM应连续输出的标志。  @endif */
} pwm_config_t;

 /**
 * @if Eng
 * @brief  Definition of PWM callback type.
 * @param  [in]  channel PWM device.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t.
 * @else
 * @brief  PWM 回调类型定义。
 * @param  [in]  channel PWM设备。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
typedef errcode_t (*pwm_callback_t)(uint8_t channel);

/**
 * @if Eng
 * @brief  Initialize the PWM.
 * @param  [in]  channel PWM device to use.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t.
 * @else
 * @brief  初始化PWM。
 * @param  [in]  channel 使用的PWM设备。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_pwm_init(pwm_channel_t channel);

/**
 * @if Eng
 * @brief  Deinitialize the PWM.
 * @param  [in]  channel PWM device to use.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t.
 * @else
 * @brief  去初始化PWM。
 * @param  [in]  channel 使用的PWM设备。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_pwm_deinit(pwm_channel_t channel);

/**
 * @if Eng
 * @brief  Stop a running PWM.
 * @param  [in]  channel PWM device to use.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t.
 * @else
 * @brief  停止正在运行的PWM。
 * @param  [in]  channel 使用的PWM设备。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_pwm_stop(pwm_channel_t channel);

/**
 * @if Eng
 * @brief  Start up PWM.
 * @param  [in]  channel PWM device to use.
 * @param  [in]  pwm_config Config set to the PWM device.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t.
 * @else
 * @brief  开始PWM。
 * @param  [in]  channel 使用的PWM设备。
 * @param  [in]  pwm_config PWM设备的配置信息。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_pwm_start(pwm_channel_t channel, pwm_configuration *pwm_config);

/**
 * @if Eng
 * @brief  Register an interrupt callback for PWM.
 * @param  [in]  channel PWM device to use.
 * @param  [in]  callback Callback to register.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t.
 * @else
 * @brief  为PWM注册中断回调。
 * @param  [in]  channel 使用的PWM设备。
 * @param  [in]  callback 回调函数。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_pwm_register_interrupt(pwm_channel_t channel, pwm_callback_t callback);

/**
 * @if Eng
 * @brief  Unregister an interrupt callback.
 * @param  [in]  channel PWM device to use.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t.
 * @else
 * @brief  去注册中断回调。
 * @param  [in]  channel 使用的PWM设备。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_pwm_unregister_interrupt(pwm_channel_t channel);

/**
 * @}
 */

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif
