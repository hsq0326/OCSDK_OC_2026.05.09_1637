/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_CONFIG_H
#define HI2131_L3_NAS_CONFIG_H

#include "lte_timer.h"
#include "soc_ue_etypes.h"
#include "usim_interface.h"
#include "emm_identity_etypes.h"
#include "esm_public.h"
#include "app_nas_comm.h"
#include "esm_public.h"
#include "emm_messages.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

#ifndef FEATURE_ON
#define FEATURE_ON (1)
#endif

#define FEATURE_IPV6                                FEATURE_ON

#define NAS_EMM_PLMN_ID_INDEX0                      0
#define NAS_EMM_PLMN_ID_INDEX1                      1
#define NAS_EMM_PLMN_ID_INDEX2                      2

#define NAS_CONFIG_CONTEXT_DEFAULT_CID      0
#define NAS_CONFIG_CONTEXT_DEFAULT_INDEX    0
#define NAS_CONFIG_CONTEXT_IMS_CID          9
#define NAS_CONFIG_CONTEXT_IMS_INDEX        1
#define NAS_CONFIG_CONTEXT_EMERGENCY_CID    10
#define NAS_CONFIG_CONTEXT_EMERGENCY_INDEX  2

#define NAS_DRX_PROTOCOL_STD_TRUE           1

/* OOS PLMN search parameters */
typedef struct {
    ms     first_search_interval;  /*!< Time before first PLMN search after entering OOS */
    ms     max_search_interval;    /*!< Maximum interval between PLMN searches in OOS */
    uint16_t search_interval_mult; /*!< Interval multiplier between searches */
#ifdef UE_TYPE_NB_IOT
    uint16_t num_fast_searches;    /*!< number of fast (shallow) searches before start deep searches */
#endif
} plmn_search_kv_config;

typedef enum {
    NAS_IMSI_CATCHER_DETECT_OFF = 0,
    NAS_IMSI_CATCHER_DETECT_MODE_1 = 1,
    NAS_IMSI_CATCHER_DETECT_MODE_2 = 2
} nas_imsi_catcher_detect_mode;

void nas_config_init(void);
void nas_get_sim_config(ue_secu_capability_t *security_caps);
bool nas_get_ctx_reg_with_out_pdn(void);
nas_pdn_type nas_default_context_pdn_type(uint8_t cid);
uint8_t nas_default_h_comp(uint8_t cid);
bool nas_deault_nslpi(uint8_t cid);
uint8_t nas_get_default_context_auth_parameter(uint8_t cid, uint8_t *login_len, uint8_t *login_str,
                                               uint8_t *password_len, uint8_t *password_str);
uint8_t nas_default_context_apn(uint8_t cid, uint8_t **apn);
bool nas_autostart_enabled(osal_plmn_id *manual_plmn_id);
bool nas_store_eps_nsc_params(nas_kv_usim_eps_nsc_t *dest_eps_nsc, const usim_eps_nas_security_ctx *eps_nsc);
bool nas_read_usim_eps_loci_params(usim_eps_loci_t *eps_loci);
bool nas_read_usim_eps_nsc_params(usim_eps_nas_security_ctx *eps_nsc);
bool nas_read_usim_eps_params(usim_eps_loci_t *eps_loci, usim_eps_nas_security_ctx *eps_nas_security_context);
void nas_store_usim_eps_params(const usim_imsi_t *sim_imsi, const usim_eps_loci_t *eps_loci,
                               const usim_eps_nas_security_ctx *eps_nas_security_context);
void nas_write_usim_eps_params(void);
void nas_get_plmn_search_settings(plmn_search_kv_config *full_search_config,
                                  plmn_search_kv_config *stored_search_config);
void nas_get_nas_config_settings(nas_kv_nas_config_t *kv_nas_config);
soc_ret nas_get_ue_capability_config(nas_ue_capability_config_t *ue_capability_config);
void nas_write_reg_w_o_pdn_config(bool reg_without_pdn_supported);
void nas_write_ue_capability_config(bool psm_supported, uint8_t req_psm_active_timer,
                                    uint8_t req_ext_periodic_timer);
uint16_t nas_read_barring_release_delay_config(void);
void nas_set_ctx_pdn(uint8_t cid, const esm_pdn_cntx_t *esm_pdn, bool secure_pco);
void nas_get_ctx_pdn(uint8_t cid, esm_pdn_cntx_t *cntx);
void nas_set_ctx_pdn_auth(uint8_t cid, const esm_pdn_auth_t *auth);
void nas_get_ctx_pdn_auth(uint8_t cid, esm_pdn_auth_t *auth);
void nas_read_timer_remainders(nas_kv_timer_remainders_t *remainder);
void nas_write_timer_remainders(nas_kv_timer_remainders_t *remainder);
void nas_free_ram_remainder(void);
void nas_free_ram_back_off_plmn(void);
void nas_read_backoff_plmn(osal_plmn_id plmn_id);
void nas_write_backoff_plmn(const osal_plmn_id plmn_id);
bool nas_read_eplmn_list_info(eplmn_list_store_info_t *eplmn_list);
void nas_write_eplmn_list_info(const e_equiv_plmn_list_t *eplmn_list);
bool nas_sim_presence_detection_enabled(void);
bool nas_sim_power_saving_enabled(void);
void  nas_set_ctx_reg_with_out_pdn(bool without_pdn_type);
#ifdef NAS_FEATURE_EDRX
void nas_write_edrx_ptw_params(const nas_kv_edrx_ptw_config_t *edrx_params);
void nas_get_edrx_ptw_config(nas_kv_edrx_ptw_config_t *edrx_params);
void nas_get_psm_edrx_default_value(uint8_t *req_psm_active_timer, uint8_t *req_ext_periodic_timer,
                                    edrx_information *edrx_info);
#endif
uint16_t nas_get_rpm_enabled(void);
soc_ret nas_store_rpm_enabled(uint16_t rpm_enabled);
void nas_get_rpm_settings(rpm_information *rpm_data);
void nas_store_rpm_counts(const rpm_counters *rpm_counts);
uint8_t nas_get_rpm_n1_value(void);
void nas_store_rpm_n1_value(uint8_t n1_value);
bool nas_read_dcn_id_list_info(
    emm_dcn_list_s *dcn_id_list, bool *default_dcn_id_present, uint16_t *default_dcn_id);
void nas_write_dcn_id_list_info(
    const emm_dcn_list_s *dcn_id_list, bool default_dcn_id_present, uint16_t default_dcn_id);
soc_ret nas_set_pdp_context_dynamic_param_request_item(soc_pdp_context_dynamic_param param_item, bool state);
bool nas_get_pdp_context_dynamic_param_request_item(soc_pdp_context_dynamic_param param_item);
soc_ret nas_set_pco_ie_type(uint16_t pco_type);
uint16_t nas_get_pco_ie_type(void);
void nas_write_usim_imsi(const imsi_s *imsi);
void nas_config_delete_sim_related_kv_if_imsi_changed(const usim_imsi_t *imsi);
void nas_read_usim_fplmn_list(usim_fplmn_list_info *fplmn_list);
void nas_write_usim_fplmn_list(const usim_imsi_t *sim_imsi, const usim_fplmn_list_info *fplmn_list);
bool nas_get_apn_rate_control_support(void);
bool nas_get_non_ip_no_sms_flag(void);
soc_ret nas_set_support_sms(uint16_t enabled);
uint16_t nas_get_support_sms(void);
soc_ret nas_set_support_roaming(bool enabled);
bool nas_get_support_roaming(void);
soc_ret nas_set_support_sim_insert_auto_con(bool enabled);
bool nas_get_support_sim_insert_auto_con(void);
bool nas_get_support_sgc(void);
soc_ret nas_set_hpplmn_search_enabled(uint16_t enabled);
uint16_t nas_get_hpplmn_search_enabled(void);
uint16_t ue_get_ps_data_off_supported(void);
uint16_t nas_get_ue_ps_data_off_support(void);
bool nas_get_ps_data_off_active(void);
uint16_t nas_read_sim_power_saving_from_kv_nvram(void);
soc_ret nas_set_sim_power_saving(uint16_t enabled);
uint16_t nas_get_poff_guard_time(void);
soc_ret nas_set_poff_guard_time(uint16_t delay);
void nas_set_pin1_pincode_to_kv_nvram(const pin_puk_data *pin);
soc_ret nas_get_pin1_pincode_from_kv_nvram(pin_puk_data *pin);
bool nas_get_ue_config_is_remainder_stored_in_kv_enabled(void);
bool nas_get_write_uplmn_list_to_sim_enabled(void);
soc_ret nas_read_attach_optimize_config(nas_kv_attach_optimize_t *attach_optimize);
#ifdef UE_TYPE_NB_IOT
bool ue_config_check_capability_change(void);
void ue_config_update_last_reported_capabilities(void);
#endif
#ifdef UE_TYPE_NB_IOT
soc_ret nas_read_roaming_config(nas_kv_roaming_config_t *roaming_config);
soc_ret nas_store_romaing_config(const soc_roaming_config *roaming_config_from_at, const nas_apn *format_apn);
#endif
#ifdef UE_TYPE_LTE
wb_s1_drx_parameter nas_read_wb_s1_drx_parameter(void);
bool nas_get_always_on_anycell(void);
#endif
nas_imsi_catcher_detect_mode nas_get_quick_recover_from_imsi_catcher(void);

void nas_read_drx_parameter(nas_drx_parameter *drx_parameter);
soc_ret nas_set_drx_parameter(uint16_t drx_len);

bool nas_check_drx_cycle_valid(uint16_t drx_cycle);
bool nas_check_drx_cycle_protocol_std(uint16_t drx_cycle);
uint8_t nas_get_drx_params_protocol_std(void);
void nas_set_drx_params_protocol_std(uint8_t protocol_std);
uint16_t nas_get_drx_params_drx_cycle(void);
void nas_set_drx_params_drx_cycle(uint16_t drx_cycle);

uint8_t nas_read_update_reg_unknown_stat_timer_len(void);
bool nas_get_power_on_ignore_guti(void);
bool nas_get_attach_rej1315_reattempt(void);
bool nas_get_attach_rel_reattempt(void);
bool nas_get_nas_backoff_timer_enable(void);
uint16_t nas_get_nas_nv_t3346_value(void);
uint16_t nas_get_nas_nv_t3396_value(void);
uint8_t nas_get_attach_reattempt_time(void);
bool nas_overseas_search_opt_enabled(void);
void nas_read_hpplmn_search_override(nas_kv_nas_hpplmn_search_override_t *nas_hpplmn_timer_settings);
void nas_get_user_high_prio_plmn(nas_kv_user_high_prio_plmn_t *high_prio_plmns);
bool nas_read_keep_attach_enable(void);
bool nas_get_tau_est_rej_not_start_t3411(void);
bool nas_get_enodebid_changed_init_tau_enable(void);
soc_ret nas_read_nv_apn(nas_kv_nas_apn_size_t *apn, uint8_t index);
soc_ret nas_write_nv_apn(nas_kv_nas_apn_size_t *apn, uint8_t index);
soc_ret nas_read_nv_priori_apn(nas_kv_nas_priori_apn_size_t *apn);
soc_ret nas_write_nv_priori_apn(nas_kv_nas_priori_apn_size_t *apn);
bool nas_get_auto_apn_enable(void);
uint8_t nas_get_apn_no_reponse_reattempt_times(void);
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
