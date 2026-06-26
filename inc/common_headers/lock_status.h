/**
 * Copyright (c) @CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: Get lock status of SEC IP.
 * Author: @CompanyNameTag
 * Create: 2023-10-21
*/

#ifndef LOCK_STATUS_H
#define LOCK_STATUS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

/**
 * @if Eng
 * @brief  PKE lock status get.
 * @return true Locked by another core.
 * @return false Locked by current core or no core lock the PKE module.
 * @else
 * @brief  PKE 模块 lock 状态获取。
 * @return true 模块被其他核占用
 * @return false 模块被当前核占用或者没有占用。
 */
bool uapi_drv_cipher_pke_is_locked_by_another_core(void);

/**
 * @if Eng
 * @brief  HASH lock status get.
 * @return true Locked by another core.
 * @return false Locked by current core or no core lock the HASH module.
 * @else
 * @brief  HASH 模块 lock 状态获取。
 * @return true 模块被其他核占用
 * @return false 模块被当前核占用或者没有占用。
 */
bool uapi_drv_cipher_hash_is_locked_by_another_core(void);

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif