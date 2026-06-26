/**
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2025-2025. All rights reserved.
 *
 * Description: memory pool mngr
 * Author: @CompanyNameTag
 * History:
 * 2025-01-09, Create file.
 */

#ifndef __MEMORY_POOL_H__
#define __MEMORY_POOL_H__
#include "soc_errno.h"
#include "soc_mem.h"
#include "soc_mem_internal.h"
#include "los_typedef.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif /* __cplusplus */
#endif /* __cplusplus */

typedef struct {
    uint32_t addr;
    uint32_t size;
    uint32_t used_node_cnt;
    uint32_t mem_pd_id;
    uint32_t dfx_down_cnt;
    uint32_t peek_size;
    uint8_t is_init;
    uint8_t zero_times;
    uint8_t fail_times;
    uint8_t support_slab;
} soc_mempool_item;

typedef enum {
    SOC_LPC_PD_MEM_GRP_HW,
    SOC_LPC_PD_MEM_GRP_SHARE,
    SOC_LPC_PD_MEM_GRP_MAX,
} soc_lpc_pd_mem_grp;

uint32_t memory_pool_init(void);
void memory_pool_restore(soc_lpc_pd_mem_grp grp);
ext_errno memory_pool_get_info(soc_lpc_pd_mem_grp grp, soc_mem_info *mem_inf, soc_mempool_item *pool_info);
uint32_t uapi_get_pool_free_size(soc_lpc_pd_mem_grp grp);

/**
 * @}
 */
#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif
