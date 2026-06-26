/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_ESM_INTERFACE_H
#define HI2131_L3_NAS_ESM_INTERFACE_H

#include "soc_radio_types.h"
#include "esm_public.h"
#include "esm_messages.h"
#include "emm_messages.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

#define ESM_MSG_TYPE_IE_INDEX      2

typedef struct {
    uint8_t             ps_status;
    uint8_t             plmn_eps_max;
    uint8_t             plmn[PLMN_ID_LEN];
} esm_ctx_t_report;

typedef struct {
    esm_ctx_t_report        ctx;
    uint8_t                 attach_cid;
    uint8_t                 eps_num;
    uint8_t                 pti_num;
    uint16_t                data_num;
    esm_rpm_param           rpm_param;
} esm_entry_report;

typedef enum {
    ESM_CHECK_AVAIL,
    ESM_CHECK_UNAVAIL,
    ESM_CHECK_UNAVAIL_BLOCKED,
} esm_check_stat;

#ifdef USE_DIAG
void get_esm_report_stat(esm_entry_report *esm_entry_rpt);
#endif
bool esm_attach_pdn_is_emergency(void);
esm_check_stat esm_check_def_pdn_avail_stat(void);
bool esm_check_t3396_timer(uint8_t cid, ms *remainder_timer);
bool esm_sending_exception_data(void);
bool esm_action_limited_by_backoff(uint8_t msg, const nas_apn *apn, bool nslpi);
void esm_process_msg(stack_message_wrapper_t *wrapper);
esm_rpm_param *esm_get_rpm_info(void);

uint8_t esm_get_pdn_num(void);
bool esm_get_pdn(uint8_t cid, esm_pdn_t *pdn);
uint8_t *esm_aps_get_cntx_list(uint16_t *cids_length);
bool esm_is_activating_pdn_context(void);
bool esm_get_pdn_auth(uint8_t cid, soc_cgauth_param *auth);
bool esm_get_pdn_eqos(uint8_t cid, esm_pdn_eqos_t *eqos);
bool esm_get_pdn_tft(uint8_t cid, uint8_t packet_filter, soc_tft_context *tft_cfg);
uint8_t esm_get_pdn_tft_pf_num(uint8_t cid);
esm_pdn_state esm_get_pdn_state(uint8_t cid, esm_pdn_config_module module);
bool esm_cid_check_app_cntx_apn_state(uint8_t cid);
bool esm_cid_check_app_pdn_cntx_exists(uint8_t cid);
bool esm_cid_check_non_ip_send(uint8_t cid);
bool esm_cid_check_pdn_tft(uint8_t cid, uint8_t pfi, uint8_t eval);
uint8_t esm_get_active_pdn_num(void);
bool esm_has_emergency_eps_only(void);
bool esm_get_not_inactive_emergency_pdn(void);
bool esm_get_app_cntx_detail_by_cid(uint8_t cid, soc_pdp_context *context);
uint8_t esm_get_default_pdn_cid(bool is_emergency);
bool esm_pdn_stored_in_kv(uint8_t cid);
uint8_t esm_get_default_eps_num(void);
bool esm_check_exist_link_pdn(void);
bool esm_check_is_dedicated_pdn_by_cid(uint8_t cid);
esm_pdn_t *esm_get_cid_context(uint8_t cid);
uint8_t esm_assign_auth_id(void);
uint8_t esm_assign_ipcp_id(void);
bool esm_check_is_non_gbr_qci(uint8_t qci);
bool esm_has_processing_procedure(void);
void esm_reset_auto_apn(void);
#ifdef __cplusplus
    #if __cplusplus
        }
    #endif
#endif


#endif

