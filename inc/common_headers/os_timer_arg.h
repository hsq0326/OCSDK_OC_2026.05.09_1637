/*
 * Copyright (c) @CompanyNameMagicTag 2023-2023. All rights reserved.
 * File name     :  os_timer_arg.h
 * Description   :  os redirect func
 */
#ifndef OS_TIMER_ARG_H
#define OS_TIMER_ARG_H
#include "cmsis_os2.h"
#if !defined(UT_TEST) && !defined(IT_TEST) && !defined(ST_TEST)
#include "los_swtmr_pri.h"
#endif

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

#if !defined(UT_TEST) && !defined(IT_TEST) && !defined(ST_TEST)
osStatus_t osTimerGetArg(osTimerId_t timer_id, uint32_t *msg_id);
osStatus_t osTimerUpdateArg(osTimerId_t timer_id, uint32_t msg_id);
osStatus_t osTimerDeleteArg(osTimerId_t timer_id);
#endif

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif