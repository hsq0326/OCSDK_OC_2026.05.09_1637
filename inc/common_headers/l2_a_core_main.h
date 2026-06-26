/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef L2_MAIN_H
#define L2_MAIN_H
#include "stack_message.h"
#include "stack.h"
#include "message_queue.h"
#include "soc_ue_etypes.h"

typedef enum {
    L2_A_CORE_PDCP_QUEUE = 0,
    L2_A_CORE_DL_QUEUE,
    L2_A_CORE_MAX_QUEUE,
} l2_a_core_queue_id;

ndynamic_task_queue* l2_a_core_get_queue_handle(l2_a_core_queue_id id);
extern void l2_a_core_create_queue(void);
void l2_a_core_delete_queue(void);
extern void l2_a_core_main(void* args);
extern void l2_a_core_send_message(stack_message_wrapper_t *wrapper);

#endif