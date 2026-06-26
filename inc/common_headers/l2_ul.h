/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef L2_UL_H
#define L2_UL_H

#include "soc_ue_etypes.h"
#include "stack_message.h"
#include "l2_common.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

bool l2_ul_get_special_sm(void);
void l2_ul_handle_message_wrapper(void* context, void* wrapper);
void mac_ul_handle_message_wrapper(void* context, void* wrapper);

#if (defined (TARGET_CHIP_XX18) || defined (TARGET_CHIP_XX17)) && (defined NBV2RBIV100_FPGA_VERSION)
extern void l2_ul_send_message_fpga(stack_message_wrapper_t *wrapper);
#endif

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
