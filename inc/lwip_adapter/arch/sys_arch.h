/*
 * Copyright (c) CompanyNameMagicTag 2023-2024. All rights reserved.
 * Description: Final declarations for sys_arch,c that provides semaphores and mailboxes to lwIP.
 */

#ifndef SYS_ARCH_H_
#define SYS_ARCH_H_

#ifndef TEST_SUITE
#include "cmsis_os2.h"
#include "rtc.h"
#include "time.h"
#endif
/**
 * Define to control whether to use Semaphores or interrupt blocking for
 * sys_arch_protect and friends.
 */

/* osMessageQueuePut API Timeout value. */
#define osNoWait            0x0U

/**
 * Defines to set vars of sys_mbox_t and sys_sem_t to NULL.
 */
#define SYS_MBOX_NULL NULL
#define SYS_SEM_NULL NULL


/**
 * Type by which queues are referenced.  For example, a call to xQueueCreate() returns an queueHandle_t variable
 * that can then be used as a parameter to xQueueSend(), xQueueReceive(), etc.
 */
typedef void* queueHandle_t;
typedef void* taskHandle_t;
typedef void*  semaphoreHandle_t;

/**
 * Arch dependent types for the following objects
 *   sys_sem_t, sys_mbox_t, sys_thread_t, sys_prot_t
 */
typedef queueHandle_t sys_sem_t;
typedef queueHandle_t sys_mbox_t;
typedef taskHandle_t sys_thread_t;
#ifdef SYS_ARCH_PROTECT_SEMAPHORE
typedef semaphoreHandle_t sys_prot_t;
#else
typedef unsigned int sys_prot_t;
#endif

typedef void* sys_mutex_t;

/** Define LWIP_COMPAT_MUTEX if the port has no mutexes and binary semaphores
    should be used instead */
#ifndef LWIP_COMPAT_MUTEX
#define LWIP_COMPAT_MUTEX               0
#endif

#define TIME_UNIT   1000
#define CLOCK_MONOTONIC 1

#endif /* SYS_ARCH_H_ */
