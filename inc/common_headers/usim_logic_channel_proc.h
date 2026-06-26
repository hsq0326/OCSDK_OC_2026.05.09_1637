/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Author:
 * Create: 2023-4-3
 */

#ifndef USIM_LOGIC_CHANNEL_H
#define USIM_LOGIC_CHANNEL_H

#include <stdint.h>
#include "stack_message.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

void usim_create_logical_channel_mutex(void);
void usim_delete_logical_channel_mutex(void);
void usim_logical_channel_semaphore_take(void);
void usim_logical_channel_semaphore_give(void);
bool usim_logical_channel_is_enabled(void);
void usim_logical_channel_deactive_req(void);
void usim_close_channel_handle(const stack_message_header_t *msg);
void usim_open_channel_handle(const stack_message_header_t *msg);
void usim_status_control_handle(const stack_message_header_t *msg);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif
