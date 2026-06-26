/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: Usim主动命令执行
 * Author:
 * Create: 2023-3-1
 */

#ifndef USIM_STK_HANDLE_H
#define USIM_STK_HANDLE_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "usim_stk_cmd_codec_comm.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

typedef uint32_t (*pf_sat_cmd_decode)(stk_u8_lvdata_stru *cmd, usim_stk_cmd_type cmd_type, stk_data_info *result);

typedef uint32_t (*pf_sat_cmd_pro)(stk_data_info *event);

typedef struct {
    usim_stk_cmd_type            cmd_type;
    pf_sat_cmd_decode            pf_decode_fun;
    pf_sat_cmd_pro               pf_proc_fun;
} stk_cmdhandle_list;

void usim_stk_proactive_cmd_handle(uint8_t *cmd_data, uint16_t cmd_len);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif


#endif