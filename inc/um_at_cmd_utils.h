/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Author:
 * Create: 2023-4-3
 */


#ifndef _UM_AT_CMD_UTILS_H_
#define _UM_AT_CMD_UTILS_H_

#include <stdint.h>
#include <stdbool.h>
#include <ctype.h>
#include "securec.h"
#include "at.h"
#include "soc_ret.h"

#define AT_LOG_LEVEL_VERBOSE  0
#define AT_LOG_LEVEL_NORMAL   1
#define AT_LOG_LEVEL_WARNING  2
#define AT_LOG_LEVEL_ERROR    3


#define AT_CMD_ARGS_1               0x01
#define AT_CMD_ARGS_2               0x02
#define AT_CMD_ARGS_3               0x04
#define AT_CMD_ARGS_4               0x08
#define AT_CMD_ARGS_5               0x10
#define AT_CMD_ARGS_6               0x20
#define AT_CMD_ARGS_7               0x40
#define AT_CMD_ARGS_8               0x80
#define AT_CMD_ARGS_9               0x100
#define AT_CMD_ARGS_10              0x200
#define AT_CMD_ARGS_11              0x400
#define AT_CMD_ARGS_12              0x800
#define AT_CMD_ARGS_13              0x1000
#define AT_CMD_ARGS_14              0x2000
#define AT_CMD_ARGS_15              0x4000
#define AT_CMD_ARGS_16              0x8000
#define AT_CMD_ARGS_17              0x10000
#define AT_CMD_ARGS_18              0x20000
#define AT_CMD_ARGS_19              0x40000
#define AT_CMD_ARGS_20              0x80000
#define AT_CMD_ARGS_21              0x100000
#define AT_CMD_ARGS_22              0x200000
#define AT_CMD_ARGS_23              0x400000
#define AT_CMD_ARGS_24              0x800000
#define AT_CMD_ARGS_25              0x1000000
#define AT_CMD_ARGS_26              0x2000000
#define AT_CMD_ARGS_27              0x4000000
#define AT_CMD_ARGS_28              0x8000000
#define AT_CMD_ARGS_29              0x10000000
#define AT_CMD_ARGS_30              0x20000000
#define AT_CMD_ARGS_31              0x40000000


/**
 * @brief  向默认通道输出AT打印信息。
 * @param  [in]  rsp_string AT主动上报信息，自动添加起始换行和末尾换行。
 * @param  [in]  len AT主动上报长度。
 */
void at_urc_to_channel_broadcast(const char *rsp_string, size_t len);

/**
 * @brief  向默认通道输出AT打印信息。
 * @param  [in]  str AT打印信息，自动添加起始换行和末尾换行。
 */
void app_at_send_rsp_with_log_with_rn(const char* rsp_string);

/**
 * @brief  向默认通道输出AT打印信息。
 * @param  [in]  str AT打印信息，自动添加起始换行和末尾换行。
 */
void app_at_send_rsp_with_rn(const char* rsp_string);

/**
 * @brief  设不自动退出交互模式（透传）的标识。
 * @param  [in]  is_end_by_other 为true 时不自动退出交互模式。
 * @note  配合 uapi_at_interactivity_func_register 使用，当AT 处理函数返回 
 *  AT_RET_PROC_WAIT_INTERACTIVITY 时进入交互模式（透传）
 * 进入（透传）交互模式前将标志设置 为true，且使用uapi_at_interactivity_func_register 注册交互模式（透传）回调函数，
 * 在回调中判断是否退出（回调函数值除 AT_RET_PROC_WAIT_INTERACTIVITY 
 * 外，均是退出），退出交互模式（透传）前将标志设置为false。
 */
void at_channel_set_inter_end_other(bool is_end_by_other);

/**
 * @brief  返回不自动退出交互模式（透传）的标识是否生效。
 * @return 标识是否生效
 */
bool at_channel_get_inter_end_other(void);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif
