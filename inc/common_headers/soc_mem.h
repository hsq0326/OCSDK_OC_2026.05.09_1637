/**
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2025-2025. All rights reserved.
 *
 * Description: MEM HEADER.
 * Author: @CompanyNameTag
 * History:
 * 2025-01-09, Create file.
 */

#ifndef __SOC_MEM_H__
#define __SOC_MEM_H__

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "soc_errno.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif /* __cplusplus */
#endif /* __cplusplus */

typedef struct {
    uint32_t total;              /**< Total space of the memory pool (unit: byte) */
    uint32_t used;               /**< Used space of the memory pool (unit: byte) */
    uint32_t free;               /**< Free space of the memory pool (unit: byte) */
    uint32_t free_node_num;      /**< Number of free nodes in the memory pool */
    uint32_t used_node_num;      /**< Number of used nodes in the memory pool */
    uint32_t max_free_node_size; /**< Maximum size of the node in the free space of the memory pool (unit: byte) */
    uint32_t malloc_fail_count;  /**< Number of memory application failures */
    uint32_t peek_size;          /**< Peak memory usage of the memory pool */
} soc_mem_info;

typedef void *(*soc_malloc_hook)(uint32_t id, size_t size, bool add_cnt, uint32_t lr);
typedef void (*soc_free_hook)(uint32_t id, void *ptr, bool sub_cnt, uint32_t lr);

typedef void *(*soc_malloc_pd_hook)(uint32_t id, size_t size, bool add_cnt, uint32_t lr);
typedef void (*soc_free_pd_hook)(uint32_t id, void *ptr, bool sub_cnt, uint32_t lr);
typedef bool (*soc_shared_free_pd_hook)(uint32_t id, void *ptr, bool sub_cnt, uint32_t lr);

void *uapi_malloc(size_t size);
void uapi_free(void *ptr);
void *uapi_zalloc(size_t size);
ext_errno uapi_mem_get_info(soc_mem_info *mem_inf);
/**
 * @brief register malloc and free debug function
 *
 * @param malloc_hook
 * @param free_hook
 */
void uapi_mem_register_hook(soc_malloc_hook malloc_hook, soc_free_hook free_hook);

void uapi_mem_register_pd_free_shared_hook(soc_shared_free_pd_hook free_shared_hook);

extern soc_shared_free_pd_hook g_shared_pd_free_hook;

/**
 * @}
 */
#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif

