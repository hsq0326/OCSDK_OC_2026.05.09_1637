/**
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2025-2025. All rights reserved.
 *
 * Description: power down memory pool
 * Author: @CompanyNameTag
 * History:
 * 2025-01-09, Create file.
 */
#ifndef __POWER_DOWN_POOL_H__
#define __POWER_DOWN_POOL_H__
#include "stdint.h"
#include "soc_errno.h"
#include "soc_mem.h"
#include "memory_pool.h"
#include "soc_mem_internal.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif /* __cplusplus */
#endif /* __cplusplus */

typedef struct {
    soc_mempool_item item[SOC_LPC_PD_MEM_GRP_MAX];
} soc_mempool_ctrl;

void *pd_pool_malloc(uint32_t id, size_t size, bool add_cnt, uint32_t lr);
void pd_pool_free(uint32_t id, void* ptr, bool sub_cnt, uint32_t lr);
void pd_pool_init(void);
void pd_pool_restore(soc_lpc_pd_mem_grp grp);
ext_errno pd_pool_get_info(soc_lpc_pd_mem_grp grp, soc_mem_info *mem_inf, soc_mempool_item *pool_info);
soc_mempool_ctrl *pd_pool_get_mempool_ctrl(void);

/**
 * @}
 */
#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif
