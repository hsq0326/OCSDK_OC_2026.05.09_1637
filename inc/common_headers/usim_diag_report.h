/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: 打点维测上报函数
 * Author:
 * Create: 2023-7-25
 */

#ifndef USIM_DIAG_REPORT_H
#define USIM_DIAG_REPORT_H

typedef struct {
    /* g_usim_update_count */
    uint32_t              usim_update_count;
    /* g_usim_base_info */
    uint32_t              usim_cur_state;
    uint32_t              usim_deactive_cause;
    uint32_t              pres_timer_status;
    uint32_t              sleep_veto_active;
    uint32_t              usim_ind_status;
} usim_info_report;

#ifdef USE_DIAG
void get_usim_info_stat(usim_info_report *usim_info);
#endif

#endif