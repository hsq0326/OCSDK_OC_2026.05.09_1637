/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: xxx
 * Author:
 * Create:
 */

#ifndef TAF_MAIN_H
#define TAF_MAIN_H

#include "stack_message.h"
#include "nv_common.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

void taf_task_dispatcher(void *context, void *msg);
void taf_create_queue(void);
void taf_init(void);
void taf_main(void *args);
void taf_handle_msg(stack_message_header_t *msg_header);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif


#endif
