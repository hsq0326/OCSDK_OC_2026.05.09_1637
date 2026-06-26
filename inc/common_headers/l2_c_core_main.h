/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef L2_C_CORE_MAIN_H
#define L2_C_CORE_MAIN_H
#include "stack_message.h"
#include "stack.h"
#include "message_queue.h"
#include "soc_ue_etypes.h"

typedef enum {
    L2_C_CORE_UL_QUEUE = 0,
    L2_C_CORE_DL_QUEUE,
    L2_C_CORE_MAX_QUEUE,
} l2_c_core_queue_id;

typedef enum {
    L2_C_MAC_UL_QUEUE = 0,
    L2_C_RLC_UL_QUEUE,
    L2_C_NUM_QUEUES
} l2_c_queue_id;

#ifdef BUILD_WITH_ARMV9 /* FPGA stage: L2 UL,L2_DL run on C core(ARMV9) */
ndynamic_task_queue* l2_c_core_get_queue_handle(l2_c_core_queue_id id);
#else /* L2_UL placed in C core */
ndynamic_task_queue* l2_c_core_get_queue_handle(l2_c_queue_id id);
#endif
extern void l2_c_core_create_queue(void);
void l2_c_core_delete_queue(void);
extern void l2_c_core_main(void* arg);
extern void l2_c_core_send_message(stack_message_wrapper_t *wrapper);

#endif