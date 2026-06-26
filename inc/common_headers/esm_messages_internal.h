/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_ESM_MESSAGES_INTERNAL_H
#define HI2131_L3_NAS_ESM_MESSAGES_INTERNAL_H

/*****************************************************************************
  1 Include HeadFile
*****************************************************************************/

#include "esm_public.h"
#include "esm_private.h"
#include "esm_messages.h"
#include "emm_messages.h"
#include "mmc_messages.h"

#include "esm_error.h"


#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif
/*****************************************************************************
  2 macro
*****************************************************************************/
#define ESM_PLMN_RATE_COUNT_MAX     0xFFFF
#define ESM_MAX_EBI_VAL  15

/*****************************************************************************
  3 Enum
*****************************************************************************/
typedef enum {
    ESM_VERBOSE_LOG_BASE = msg_base(ESM) | MSG_LOG | msg_verbosity(VERBOSE),
    ESM_FSM_LOG,

    ESM_NORMAL_LOG_BASE = msg_base(ESM) | MSG_LOG | msg_verbosity(NORMAL),
    ESM_ROHC_INFO_LOG,
    ESM_ROHC_STATUS_LOG,

    ESM_UNHANDLED_MSG_LOG,
    ESM_PROC_FAIL_LOG,
    ESM_RAI_PACKET_ENCODED,
    ESM_APN_INFO_LOG,
    ESM_WARRNING_LOG_BASE = msg_base(ESM) | MSG_LOG | msg_verbosity(WARNING),

    ESM_ERROR_LOG_BASE = msg_base(ESM) | MSG_LOG | msg_verbosity(ERROR),
} esm_log_id;

/*****************************************************************************
  4 STRUCT
*****************************************************************************/
typedef struct {
    stack_message_header_t  header;
    esm_error               error;
    uint32_t                value1;
    uint32_t                value2;
} esm_proc_fail_log_t;

typedef struct {
    stack_message_header_t  header;
    esm_apn_source          apn_source;
    uint8_t                 nv_apn_index;
    uint8_t                 auth_prot;
    uint8_t                 cur_auth_prot;
    esm_apn_adapt_t         apn_adapt;
} esm_apn_info_log_t;

typedef esm_proc_fail_log_t esm_unhandled_msg_log_t;
typedef stack_empty_message_t esm_rai_packet_encoded_t;

typedef struct {
    stack_message_header_t  header;
    uint8_t                 ebi;
    cp_rohc_info            rohc_info;
} esm_rohc_info_log_t;

typedef struct {
    stack_message_header_t  header;
    bool               rohc_status[ESM_MAX_EBI_VAL + 1];
} esm_rohc_status_log_t;


typedef struct {
    stack_message_header_t  header;
    stack_msg_id            message_id;
    uint32_t                current_state;
    uint16_t                data_num;
    uint16_t                excpt_num;
    uint16_t                ping_num;
    uint16_t                wait_cnf_num;
    uint32_t                tx_total_size;
    uint32_t                tx_total_num;
} esm_fsm_log_t;


/*****************************************************************************
  5 Extern Global Variable
*****************************************************************************/


/*****************************************************************************
  6 Fuction Extern
*****************************************************************************/
void esm_unhandled_msg_entry(const esm_messages_t *esm_msg, esm_error error);
void esm_proc_fail_log(esm_error error);
void esm_log_apn_info(esm_pdn_t *pdn);
void esm_proc_fail_log_value(esm_error error, uint32_t value1, uint32_t value2);

void esm_send_emm_pdn_con_rsp_msg(uint32_t result, nas_data_pdu *nas_data, bool emergency, bool pdn_type_non_ip);
void esm_send_emm_pdn_con_ntf_msg(nas_data_pdu *nas_data, uint32_t result);
void esm_send_emm_esm_data_transport(uint16_t data_seq, bool exception_data, uint8_t rai, nas_data_pdu *nas_data);
void esm_send_emm_esm_msg(const nas_data_pdu *nas_data, uint16_t data_seq, bool emergency);
void esm_send_mmc_attach_req(bool emergency);
void esm_send_mmc_detach_req(void);
void esm_send_emm_bearer_status_nft(emm_esm_bearer_mode mode);
void esm_send_pdp_setup(uint8_t cid, uint32_t result, stack_msg_id msg_id,
                        esm_pdn_trigger_type trigger, esm_pdn_addr *pdn_address);
void esm_send_pdp_release(uint8_t cid, uint32_t result, stack_msg_id msg_id, esm_pdn_trigger_type trigger);
void esm_send_pdp_modify(uint8_t cid, uint32_t result, stack_msg_id msg_id);
void esm_send_taf_esm_data_cnf(uint32_t result, uint16_t data_seq);
void esm_send_taf_esm_data_ind(uint8_t ebi, nas_data_pdu *data);
void esm_send_usim_register_status_ind(net_reg_status status, uint8_t ebi,
                                       uint8_t cause, nas_pdn_type pdn_type, const nas_apn *apn);
void esm_send_usim_msisdn_ind(const esm_msisdn_t *msisdn);
void esm_send_at_esm_error_code(uint8_t cid, esm_cause cause);
void esm_send_eps_activate_ind(esm_nw_msg_t *nw_msg, esm_pdn_t *pdn, esm_eps_info_t *eps);
void esm_send_eps_modification_ind(esm_nw_msg_t *nw_msg, esm_eps_info_t *eps);
void esm_send_eps_deactivate_ind(esm_eps_info_t *eps);
void esm_send_cgtftrdp_cnf(esm_eps_info_t *eps);
void esm_send_cgeqosrdp_cnf(esm_eps_info_t *eps);
void esm_send_emm_pdn_rej_ntf_msg(esm_cause cause, emm_cause emm_cause_value, bool reattach);
#ifdef SUPPORT_VOLTE_IMSA
void esm_send_emer_pdp_release_ind(void);
#endif

#ifdef __cplusplus
#if __cplusplus
            }
#endif
#endif


#endif
