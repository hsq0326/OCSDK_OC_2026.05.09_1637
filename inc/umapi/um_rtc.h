
/**
 * @file um_rtc.h
 * @brief RTC (Real Time Clock) 实时时钟接口头文件
 * @details 提供实时时钟设置、闹钟管理、时区配置等功能的API接口
 * @version 1.0
 * @date 2025-07-07
 * @author unionman IOT
 *
 * @note 当前版本特性：
 *       - 支持Unix时间戳格式
 *       - 支持时区设置
 *       - 支持闹钟功能
 *       - 支持回调通知机制
 *
 * @copyright Copyright (c) 2025
 */

#ifndef __UM_RTC_H__
#define __UM_RTC_H__

#include <stdint.h>
#include <stdbool.h>
#include <time.h>
#include "um_errno.h"

/**
 * @defgroup RTC_ERROR_CODES RTC错误码定义
 * @note RTC模块使用统一错误码，详见 um_errno.h
 * @{
 */
#define    UM_RTC_OK                  UM_ERR_OK                    /*!< 操作成功 */
#define    UM_RTC_ERR_INVALID_PARAM   UM_ERR_CODE_INVALID_PARAM    /*!< 无效参数 */
#define    UM_RTC_ERR_INVALID_TIME    UM_ERR_CODE_RTC_INVALID_TIME /*!< 时间无效 */
#define    UM_RTC_ERR_ALARM_ERROR     UM_ERR_CODE_RTC_ALARM_ERROR  /*!< 闹钟错误 */
#define    UM_RTC_ERR_TIMEZONE_ERROR  UM_ERR_CODE_RTC_TIMEZONE_ERROR /*!< 时区错误 */
#define    UM_RTC_ERR_NULL_POINTER    UM_ERR_CODE_NULL_POINTER     /*!< 空指针错误 */
/** @} */

/**
 * @defgroup RTC_CONSTANTS RTC常量定义
 * @{
 */
#define    UM_RTC_MIN_TIMEZONE        (-12)     /*!< 最小时区: UTC-12 */
#define    UM_RTC_MAX_TIMEZONE        (14)      /*!< 最大时区: UTC+14 */
#define    UM_RTC_UNIX_EPOCH_YEAR     (1970)    /*!< Unix纪元年份 */
/** @} */

/**
 * @defgroup RTC_TYPES RTC类型定义
 * @{
 */
typedef enum {
    UM_RTC_TIMEOUT_TYPE_SEC = 0,    /*!< RTC 超时时间单位，单位秒 */
    UM_RTC_TIMEOUT_TYPE_MS,         /*!< RTC 超时时间单位，单位毫秒 */
    UM_RTC_TIMEOUT_TYPE_100US,      /*!< RTC 超时时间单位，单位100 微秒 */
    UM_RTC_TIMEOUT_TYPE_TICKS,      /*!< RTC 超时时间单位，一个ticks */
    UM_RTC_TIMEOUT_TYPE_INVALID,    /*!< RTC 超时时间单位，无效值 */
}UM_RTC_TIMEOUT_TYPE_E;

typedef enum {
    UM_RTC_FLAG_NORMAL = 0, /*!< 正常RTC ，只执行一次 */
    UM_RTC_FLAG_PERMANENT,  /*!< 永久RTC ，只执行一次，需要确保有足够的资源供使用,允许重置定时器，stop 定时器 */
    UM_RTC_FLAG_PERIOD,     /*!< 周期RTC ，周期执行，需要确保有足够的资源供使用 */
    UM_RTC_FLAG_MAX,        /*!< 大于等于UM_RTC_FLAG_MAX  均为无效值 */
}UM_RTC_FLAG_TYPE_E;

/**
 * @brief RTC闹钟回调函数类型
 * @details 闹钟触发时调用的回调函数
 */
typedef void (*um_rtc_alarm_cb)(void);

/**
 * @brief RTC闹钟句柄
 */
typedef void* um_rtc_handle;

/** @} */

/**
 * @defgroup RTC_FUNCTIONS RTC函数接口
 * @{
 */

#ifdef __cplusplus
#define EXTERN extern "C"
extern "C"
{
#else
#define EXTERN extern
#endif


/**
 * @brief 设置RTC当前时间
 * @details 设置RTC的当前时间，使用Unix时间戳格式
 *
 * @param[in] second Unix时间戳（秒），从1970年1月1日00:00:00 UTC开始的秒数
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 时间戳应该是有效的Unix时间戳
 * @warning 设置时间会影响系统的所有时间相关功能
 *
 */
EXTERN int32_t um_rtc_set_current_time(uint64_t second);

/**
 * @brief 获取RTC当前时间
 * @details 获取RTC的当前时间，返回Unix时间戳格式
 *
 * @return Unix时间戳（秒），从1970年1月1日00:00:00 UTC开始的秒数
 *
 * @note 返回值为0表示RTC未初始化或时间无效
 *
 */
EXTERN uint64_t um_rtc_get_current_time(void);

/**
 * @brief 设置时区
 * @details 设置RTC的时区偏移量
 *
 * @param[in] timezone 时区偏移量，范围：-48到+56（一个单位15 分钟）
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 时区范围：UTC-12 到 UTC+14
 * @note 正值表示东时区，负值表示西时区
 *
 */
EXTERN int32_t um_rtc_set_timezone(int32_t timezone);

/**
 * @brief 获取当前时区
 * @details 获取RTC当前设置的时区偏移量
 *
 * @return 时区偏移量（相对于UTC的偏移），范围：-48到+56 （一个单位15 分钟）
 *
 * @note 返回值为0表示UTC时区
 * @note 正值表示东时区，负值表示西时区
 *
 */
EXTERN int32_t um_rtc_get_timezone(void);

/**
 * @brief 创建闹钟
 * @details 根据闹钟，且返回句柄
 *
 * @param[out] handle 闹钟句柄
 * @param[in] time_type 超时时间单位，参见 UM_RTC_TIMEOUT_TYPE_E
 * @param[in] time_out 超时时间，单位 参见 time_type 
 * @param[in] cb 回调函数
 * @param[in] flag 参见 UM_RTC_FLAG_TYPE_E
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 
 *
 */
EXTERN int32_t um_rtc_timer_create(um_rtc_handle *handle, uint8_t time_type, uint32_t time_out, um_rtc_alarm_cb callback, uint8_t flag);

/**
 * @brief 重置闹钟
 * @details 根据句柄重置闹钟
 *
 * @param[in] handle 闹钟句柄
 * @param[in] time_type 超时时间单位，参见 UM_RTC_TIMEOUT_TYPE_E
 * @param[in] time_out 超时时间，单位参见 time_type
 * @param[in] cb 回调函数
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 只有 UM_RTC_FLAG_PERMANENT 永久型的rtc 才能执行
 *
 */
EXTERN int32_t um_rtc_timer_reset(um_rtc_handle handle, uint8_t time_type, uint32_t time_out, um_rtc_alarm_cb cb);

/**
 * @brief 停止闹钟
 * @details 根据句柄停止闹钟
 *
 * @param[in] handle 闹钟句柄
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 只有 UM_RTC_FLAG_PERMANENT 永久型的rtc 才能执行
 *
 */
EXTERN int32_t um_rtc_timer_stop(um_rtc_handle handle);

/**
 * @brief 删除闹钟
 * @details 根据句柄删除闹钟
 *
 * @param[in] handle 闹钟句柄
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 
 *
 */
EXTERN int32_t um_rtc_timer_delete(um_rtc_handle handle);

/**
 * @brief 获取rtc tciks
 * @details 获取rtc tciks
 *
 * @return rtc ticks
 */
EXTERN uint64_t um_rtc_get_time(void);

/**
 * @brief 获取rtc 时间，单位us
 * @details 获取rtc 时间
 *
 * @return rtc 时间
 */
EXTERN uint64_t um_rtc_get_time_us(void);

/**
 * @brief 获取rtc 时间，单位ms
 * @details 获取rtc 时间
 *
 * @return rtc 时间
 */
EXTERN uint64_t um_rtc_get_time_ms(void);

/**
 * @brief 获取rtc 时间，单位s
 * @details 获取rtc 时间
 *
 * @return rtc 时间
 */
EXTERN uint32_t um_rtc_get_time_s(void);

/**
 * @brief 将rtc 时间, 单位 us，转换成ticks
 * @details 转换rtc 时间
 *
 * @return rtc ticks
 */
EXTERN uint64_t um_rtc_convert_time_to_ticks(uint64_t time_period_in_us);

/**
 * @brief 将rtc 时间, 单位 ms，转换成ticks
 * @details 转换rtc 时间
 *
 * @return rtc ticks
 */
EXTERN uint64_t um_rtc_ms_convert_to_rtc(uint32_t rtc_ms);

/** @} */


#undef EXTERN
#ifdef __cplusplus
}
#endif

#endif /* __UM_RTC_H__ */

/** @}*/
