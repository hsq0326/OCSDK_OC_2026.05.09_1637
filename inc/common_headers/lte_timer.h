/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef LTE_TIMER_H
#define LTE_TIMER_H
#include "stack_message.h"
#include "eutra_time.h"
#ifndef BUILD_WITH_ARMV9
#include "rtc.h"
#else
#include "rtc_stub.h"
#endif
#include "cmsis_os2.h"
#ifdef ST_TEST
#include "st_soc_timers.h"
#endif

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

#ifndef ST_TEST
#define NBIOT_TIMER_NULL  NULL                                     /**< Used to initialise an nb_iot_timer type. */
#define nbiot_init_timer(iot_timer) iot_timer = NBIOT_TIMER_NULL /**< Used to initialise an nb_iot_timer type within
                                                                     a function block. */
#define CRITICAL_PATH_CODE

/* Compilation safety: Wrapper around a FreeRTOS timer handle type. */
typedef osTimerId_t nb_iot_timer;   /**< Currently, nb_iot_timer is the FreeRTOS Timer Handle although it
                                             could be changed one day. */
#endif
/**
 * NB-IoT Timer Expiry Ind Message structure.
 */
typedef struct {
    stack_message_header_t   header;        /**< Standard stack message header. */
    osTimerId_t timer_handle;  /**< FreeRTOS Timer handle. */
}nb_iot_timer_expiry_ind;

bool nb_iot_timer_is_active(const nb_iot_timer *const iot_timer_p);

bool nb_iot_start_timer(nb_iot_timer *iot_timer, uint32_t msg_id, ms time_ms);

bool nb_iot_restart_timer(nb_iot_timer *iot_timer, uint32_t msg_id, ms time_ms);

bool nb_iot_start_or_restart_timer(nb_iot_timer *iot_timer_p, uint32_t msg_id, ms time_ms);

bool nb_iot_stop_timer(nb_iot_timer *iot_timer);

bool nb_iot_timer_expiry_valid(nb_iot_timer *iot_timer, osTimerId_t timer_hndl_in_msg);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif