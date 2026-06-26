/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: USIM 任务处理入口
 * Author:
 * Create: 2023-8-7
 */

#ifndef USIM_TASK_PROC_H
#define USIM_TASK_PROC_H

#include "soc_types.h"
#include "stack_message.h"
#include "usim_interface.h"
#include "usim_messages.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

typedef void (*usim_msg_pro_callback)(const stack_message_header_t *msg);

typedef struct {
    uint32_t           usim_msg_type;        /* 消息ID */
    usim_msg_pro_callback      proc_fun;             /* 处理函数 */
} usim_msg_fun_list;

void usim_create_queue(void);
void usim_task_dispatcher(void *context, void *msg);
void usim_task_entry(void *args);
void usim_msg_proc(stack_message_header_t *usim_msg);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif
