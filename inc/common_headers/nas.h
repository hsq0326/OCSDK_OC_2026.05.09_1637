/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_PUBLIC_NAS_H
#define HI2131_L3_NAS_PUBLIC_NAS_H

#include "soc_types.h"
#include "esm_interface.h"

/**
 * nas_free Macro to Free and then NULL a pointer.
 */
#define nas_free(ptr) do { \
    uapi_free((ptr)); \
    (ptr) = NULL; \
} while (0)

typedef struct {
    stack_message_header_t header;
    uint32_t msg_name;
} msg_header_stru;

typedef struct {
    mmc_mml_context_report          mmc_mml_ctx;
    mmc_context_ctrl_info_report    mmc_context;
    esm_entry_report                esm_entry;
    emm_attach_report               emm_attach;
    emm_detach_report               emm_detach;
    emm_rpm_ctrl_data               emm_rpm;
    emm_secu_report                 emm_secu;
    emm_ser_report                  emm_ser;
    emm_tau_report                  emm_tau;
    emm_pub_info_report             emm_pub_info;
    uint8_t                         emm_t3440_rel_cau;
    emm_bar_rel_timer_info          emm_bar_rel_timer;
    emm_backoff_timer_info          emm_backoff_timer;
    emm_main_context_report         emm_main_context;
    usim_info_report                usim_info;
} report_nas_stat;

extern void nas_send_messages(stack_message_wrapper_t *wrapper);

#if defined(ROBOT_TEST)
extern void robot_change_queue_flag(int flag);
extern void robot_triger_pdh_message_handle(void);
void rpc_send_message(stack_message_wrapper_t *wrapper);
#endif

#ifdef USE_DIAG
soc_errno diag_report_nas_stat(uint16_t cmd_id, void* in_param, uint16_t in_param_size,
    void **out_param, uint16_t *out_param_size);
#endif

#endif
