/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: USIM 各HANDL处理主函数
 * Author:
 * Create: 2023-7-25
 */

#ifndef USIM_MAIN_PROC_H
#define USIM_MAIN_PROC_H

#include "stack_message.h"
#include "ll1_messages.h"
#include "usim_hot_plug.h"
#include "usim_base_apdu_common.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

#define USIM_MIN_PROACT_CMD_LEN     11
#define USIM_DEFAULT_FAST_RECOVRY_TIMES     3
#define USIM_RECOVRY_INTERVAL_MS    200

typedef void (*pf_update_file_func)(const stack_message_header_t* msg);

void usim_init(void);
void usim_free_uicc(usim_deact_cause cause);
usim_sw_and_ret_check_enum usim_restart_uicc(usim_base_info_st *usim_ctx_info);
void usim_act_card_handle(const stack_message_header_t *msg);
void usim_deact_card_handle(const stack_message_header_t *msg);
void usim_authentication_handle(const stack_message_header_t *msg);
void usim_update_file_handle(const stack_message_header_t *msg);
void usim_pin_handle_cmd_req(const stack_message_header_t *msg);
void usim_register_control_handle(const stack_message_header_t *msg);
void usim_enter_psm_handle(const stack_message_header_t *msg);
void usim_exit_psm_handle(const stack_message_header_t *msg);
void usim_edrx_psm_info_handle(const stack_message_header_t *msg);
void usim_ll1_msg_handle(const stack_message_header_t *prim);
void usim_sms_pp_download_handle(const stack_message_header_t *prim);
void usim_sms_csca_handle(const stack_message_header_t *prim);
void usim_sms_tmpr_handle(const stack_message_header_t *prim);
void usim_sms_data_handle(const stack_message_header_t *prim);
void usim_status_timer_handle(const stack_message_header_t *prim);
void usim_proact_timer_handle(const stack_message_header_t *prim);
void usim_edrx_timer_handle(const stack_message_header_t *prim);
void usim_network_reject_handle(const stack_message_header_t *msg);
void usim_nas_availability_handle(const stack_message_header_t *msg);
void usim_rpm_handle(const stack_message_header_t *msg);
void usim_part1_data_handle(const stack_message_header_t *msg);
void usim_send_sms_default_settings_ind(void);
void usim_do_fetch_if_required(void);
void usim_act_or_restart_succ_post_proc(usim_base_info_st *usim_ctx_info);
void usim_check_status_handle(const stack_message_header_t *msg);
void usim_mask_pin_req_data(stack_message_header_t *usim_msg, stack_message_wrapper_t **new_wrapper);
void usim_mask_authentication_req_data(stack_message_header_t *usim_msg, stack_message_wrapper_t **new_wrapper);
void usim_sms_efsms_data_handle(const stack_message_header_t *msg);
void usim_inquire_sms_capacity_handle(const stack_message_header_t *msg);
void usim_mask_efsms_data_req(stack_message_header_t *usim_msg, stack_message_wrapper_t **new_wrapper);
void usim_clear_fplmn_cmd(const stack_message_header_t *msg);
void usim_check_presence_msg_handle(const stack_message_header_t *prim);
void usim_cpin_check_presence_handle(const stack_message_header_t *prim);
void usim_logical_channel_access_req_process(const stack_message_header_t *msg);
void usim_restricted_access_req_process(const stack_message_header_t *msg);
void usim_msisdn_info_ind_handle(const stack_message_header_t *msg);
void usim_reset_update_file_handle(const stack_message_header_t *msg);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif
