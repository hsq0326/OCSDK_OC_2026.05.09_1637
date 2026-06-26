/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef MESSAGE_QUEUE_H
#define MESSAGE_QUEUE_H
#include "soc_types.h"
#include "cmsis_os2.h"
#include "nqueue.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

#ifndef BUILD_WITH_ARMV9
#ifndef osThreadGetId
#define osThreadGetId() ((osThreadId_t)1)
#endif
#endif

typedef void *(*SORT_COMPARE_FUNC)(void *elem_a, void *elem_b);

void util_sort_array(void* array,  uint32_t n_elem, size_t elem_size, SORT_COMPARE_FUNC cmp, void* swap_buff);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif