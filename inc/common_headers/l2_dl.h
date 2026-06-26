/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef L2_DL_H
#define L2_DL_H

#include "l2_common.h"
#include "stack_message.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

bool l2_dl_get_special_sm(void);
extern void l2_dl_handle_message_wrapper(void* context, void* wrapper);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
