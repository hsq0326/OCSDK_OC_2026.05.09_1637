/*
 * Copyright (c) CompanyNameMagicTag 2025-2025. All rights reserved.
 * Description: taf interface for lfs
 */

#ifndef TAF_LFS_NET_H
#define TAF_LFS_NET_H

#include "soc_radio_types.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

typedef enum {
    SUSPEND_TASK_NONE,
    SUSPEND_TASK_LFS,
    SUSPEND_TASK_WIFISCAN,
    SUSPEND_TASK_BUTT,
} suspend_task_enum_t;

bool uapi_lte_net_suspend(uint32_t timeout_ms, suspend_task_enum_t suspend_task);
void uapi_lte_net_recover(suspend_task_enum_t suspend_task);

void taf_ul_suspend_and_psm_semaphore_create(void);
void taf_ul_data_suspend_mutex_create(void);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif
