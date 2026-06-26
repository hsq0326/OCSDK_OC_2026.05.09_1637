/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef _MEMORY_POOL_INTERFACE_H_
#define _MEMORY_POOL_INTERFACE_H_

#include "soc_types.h"
#include "soc_ret.h"
#include "securec.h"
#include "memory_pool.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

/* if free mem less than 32K, enable flow control, in Hi2118 should be 25K */
#define MIN_FREE_MEM_FOR_FLOW_CONTROL (32 * 1024)
/*
 * if mem is close to min free size, ul need to trigger poll to accelerate data cnf,
 * dl need to send sr to accelerate in-sequence delivery
 */
#define FREE_MEM_SR_AND_POLL_OFFSET   (1 * 1024)

#define SHR_MEM_PERCENT_FOR_DATA_IND_DISCARD   86 /* if 86% of shr ram is used, discard dl data */
#define SHR_MEM_PERCENT_FOR_DISCARD   84 /* if 84% of shr ram is used, discard dl data */
#define SHR_MEM_PERCENT_FOR_SR        82 /* if 82% of shr ram is used, trigger SR */
#define SHR_C_CORE_OFFSET             15 /* additional offset due to inter core time */
#define HUNDRED_PERCENT              100

#define SHR_MEM_PERCENT_FOR_UL_DISCARD   70 /* if 70% of shr ram is used, discard ul data */
#define SHR_MEM_PERCENT_FOR_UL_SR        68 /* if 68% of shr ram is used, trigger SR */

uint32_t uapi_get_pool_total_size(soc_lpc_pd_mem_grp grp);
uint32_t uapi_get_pool_used_size(soc_lpc_pd_mem_grp grp);
uint32_t uapi_get_pool_free_size(soc_lpc_pd_mem_grp grp);
uint32_t uapi_get_a_core_shr_pool_total_size(void);
uint32_t uapi_get_a_core_shr_pool_used_size(void);
uint32_t uapi_get_c_core_shr_pool_total_size(void);
uint32_t uapi_get_c_core_shr_pool_used_size(void);
void* uapi_malloc(size_t size);
void* uapi_zalloc(size_t size);
void* uapi_malloc_sw_pd(size_t size);
void* uapi_zalloc_sw_pd(size_t size);
void* uapi_malloc_hw_pd(size_t size);
void* uapi_zalloc_hw_pd(size_t size);
void* uapi_malloc_panicking_sw_pd(size_t size);
void* uapi_malloc_panicking_hw_pd(size_t size);
void* uapi_malloc_panicking(size_t size);
void *uapi_malloc_shr_pd(size_t size);
void *uapi_zalloc_shr_pd(size_t size);
void *uapi_malloc_panicking_shr_pd(size_t size);
void  uapi_free(void* ptr);
void *uapi_malloc_sw_shr_pd(size_t size);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif