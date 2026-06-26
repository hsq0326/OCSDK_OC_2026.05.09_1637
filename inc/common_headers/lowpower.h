/**
 * Copyright (c) @CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: Set loepower mode of SEC IP.
 * Author: @CompanyNameTag
 * Create: 2023-10-21
*/

#ifndef LOWPOWER_H
#define LOWPOWER_H

#include <stdint.h>
#include <stdbool.h>
#include "errcode.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

/**
 * @if Eng
 * @brief  Set HASH module lowpower mode. Default is open.
 * @param  [in]   enable true or false, true: open lowpower mode, false: close lowpower mode.
 * @return ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t
 * @else
 * @brief  配置 HASH 模块的低功耗模式。默认开启低功耗。
 * @param  [in]   enable true：开启低功耗，false：关闭低功耗
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_drv_cipher_hash_low_power_set(bool enable);

/**
 * @if Eng
 * @brief  Set PKE module lowpower mode. Default is open.
 * @param  [in]   enable true or false, true: open lowpower mode, false: close lowpower mode.
 * @return ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t
 * @else
 * @brief  配置 PKE 模块的低功耗模式。默认开启低功耗。
 * @param  [in]   enable true：开启低功耗，false：关闭低功耗
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_drv_cipher_pke_low_power_set(bool enable);

/**
 * @if Eng
 * @brief  Get HASH module lowpower mode.
 * @param  [out]  enable true or false, true: lowpower mode open, false: lowpower mode close.
 * @return ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t
 * @else
 * @brief  获取 HASH 模块的低功耗配置模式
 * @param  [out]  enable true：低功耗开启，false：低功耗关闭
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_drv_cipher_hash_low_power_get(bool *enable);

/**
 * @if Eng
 * @brief  Get PKE module lowpower mode.
 * @param  [out]  enable true or false, true: lowpower mode open, false: lowpower mode close.
 * @return ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t
 * @else
 * @brief  获取 PKE 模块的低功耗配置模式
 * @param  [out]  enable true：低功耗开启，false：低功耗关闭
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_drv_cipher_pke_low_power_get(bool *enable);

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif