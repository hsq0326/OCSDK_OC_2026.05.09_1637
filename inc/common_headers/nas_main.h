/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_MAIN_H
#define HI2131_L3_NAS_MAIN_H
#include "message_queue.h"
#include "stack_message.h"

ndynamic_task_queue nas_get_task_queue_from_wrapper(stack_message_wrapper_t *wrapper);
void nas_init(void);
void nas_main(void* args);
void nas_create_queue(void);
void nas_delete_queue(void);

#endif

