/**
 * @file um_wdt.h
 * @brief 看门狗API
 * @details 提供看门狗使能等 API
 * @version 1.0
 * @date 2025-09-15
 * @author unionman IOT
 *
 * @note
 *
 * @copyright Copyright (c) 2025
 */


#ifndef __UM_WDT_H__
#define __UM_WDT_H__

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "um_errno.h"

/**
 * @defgroup 枚举类型定义
 * @{
 */
typedef enum
{
    UM_WDT_OFF,
    UM_WDT_ON,
}um_wdt_e;

/**
 * @defgroup 函数接口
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
 * @brief 使能看门狗
 * @details 使能看门狗
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 传入NULL可以取消回调注册
 *
 */
EXTERN int32_t um_wdt_enable(void);

/**
 * @brief 关闭看门狗
 * @details 关闭看门狗
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 返回值表示当前USB的连接状态
 *
 */
EXTERN int32_t um_wdt_disable(void);

/**
 * @brief 获取watchdag 状态
 * @details 获取当前watchdag 状态
 *
 * @return 看门狗状态
 *
 * @note 返回值表示当前USB的连接状态
 *
 */
EXTERN um_wdt_e um_wdt_status(void);


/** @} */

#undef EXTERN
#ifdef __cplusplus
}
#endif

#endif /* __UM_WDT_H__ */

/**
 * @}
 */
