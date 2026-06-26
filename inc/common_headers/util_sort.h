/**
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2025-2025. All rights reserved.
 *
 * Description:
 * Author: @CompanyNameTag
 * History:
 * 2025-01-09, Create file.
 */

#ifndef UTIL_SORT_H
#define UTIL_SORT_H
#include "soc_types.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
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