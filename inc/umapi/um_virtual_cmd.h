
/**
 * @file um_virtual_cmd.h
 * @brief 虚拟AT 命令头文件
 * @details 提供发送虚拟AT的接口
 * @version 1.0
 * @date 2025-08-11
 * @author unionman IOT
 *
 *
 * @copyright Copyright (c) 2025
 */

#ifndef __UM_VIRTUAL_CMD_H__
#define __UM_VIRTUAL_CMD_H__

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "um_errno.h"

/**
 * @defgroup  常量定义
 * @{
 */
typedef enum{
    UM_VIRTUAL_CMD_RET_OK = UM_ERR_OK,
    UM_VIRTUAL_CMD_RET_PARAM_ERROR = UM_ERR_CODE_INVALID_PARAM,
    UM_VIRTUAL_CMD_RET_BUSY = UM_ERR_CODE_BUSY,
    UM_VIRTUAL_CMD_RET_NO_MEMORY = UM_ERR_CODE_NO_MEMORY,
    UM_VIRTUAL_CMD_RET_ERROR = UM_ERR_CODE_INVALID_DATA,
    UM_VIRTUAL_CMD_RET_TIMEOUT = UM_ERR_CODE_TIMEOUT,
}um_virtual_cmd_ret_e;


/**
 * @defgroup 类型定义
 * @{
 */

/**
 * @brief 处理虚拟AT的回调函数
 * @param[in] res_data AT回复的数据
 * @param[in] res_len AT回复的数据长度
 */
typedef void (*um_cmd_res_callback)(uint8_t* res_data, uint32_t res_len);


/** @} */

/**
 * @defgroup  虚拟AT命令函数接口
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
 * @brief 虚拟AT
 * @details 发送虚拟AT命令并结束返回结果
 *
 * @param[in] cmd 需要执行的命令
 * @param[in] cmd_len 命令长度
 * @param[in] timeout_ms 虚拟AT的超时时间，单位 毫秒
 * @param[in] callback 处理虚拟AT的回调函数
 * @param[in] ok_fmt at命令成功返回的结果标识,没有就为NULL
 * @param[in] ok_flag: 一般为1，
 * @param[in] err_fmt: at命令错误的标识
 * @param[in][out] rsp: at命令返回内容
 * @param[in][out] rsp_len: 输入rsp buf长度，输出 at命令返回内容长度
 * @return 操作结果，参见 @ref um_virtual_cmd_ret_e
 *
 * @note 
 *
 */
int32_t um_virtual_at_cmd(uint8_t *cmd, uint32_t cmd_len, int32_t timeout_ms, uint8_t *ok_fmt, uint8_t ok_flag, uint8_t *err_fmt, uint8_t *rsp, uint32_t *rsp_len);

/**
 * @brief 虚拟AT
 * @details 打开虚拟AT 的回调，回调内是AT的返回结果
 *
 * @param[in] callback 虚拟AT的回调函数
 *
 * @return 操作结果，参见 @ref um_virtual_cmd_ret_e
 *
 * @note 只能注册一个回调函数，新的注册会覆盖旧的
 *
 */
int32_t um_virtual_at_open(um_cmd_res_callback callback);

/**
 * @brief 虚拟AT
 * @details 关闭虚拟AT 的回调，回调内是AT的返回结果
 *
 *
 * @return 操作结果，参见 @ref um_virtual_cmd_ret_e
 *
 * @note 
 *
 */
int32_t um_virtual_at_close(void);

/**
 * @brief 虚拟AT
 * @details 发送虚拟AT命令
 *
 * @param[in] cmd 需要执行的命令
 * @param[in] cmd_len 命令长度
 *
 * @return 操作结果，参见 @ref um_virtual_cmd_ret_e
 *
 * @note AT命令结束时返回
 *
 */
int32_t um_virtual_at_send(uint8_t *cmd, uint32_t cmd_len);

/** @} */

#undef EXTERN
#ifdef __cplusplus
}
#endif

#endif /* __UM_VIRTUAL_CMD_H__ */

/**
 * @}
 */
