/*
  * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: USIM 定时器处理
 * Author:
 * Create: 2023-10-19
 */

#ifndef USIM_TIMER_PROC_H
#define USIM_TIMER_PROC_H

#include "soc_types.h"
#include "stack_message.h"
#include "usim_messages.h"
#include "usim_base_apdu_common.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

#define USIM_STATUS_PERIOD_MS       29500
#define USIM_PRESENCE_CHECK_MS      100
#define USIM_NUM_MS_IN_ONE_SECOND   1000

void usim_timer_start(nb_iot_timer *timer, usim_message_ids prim_id, ms duration);
void usim_timer_stop(nb_iot_timer *timer, usim_message_ids prim_id);
bool usim_timer_is_active(const nb_iot_timer* const usim_timer);
void usim_set_presence_check_needed(void);
void usim_stop_presence_timer(void);
void usim_stop_all_usim_relate_timer(void);
void usim_start_presence_timer(usim_pres_status pres_timer_status, ms duration);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif
