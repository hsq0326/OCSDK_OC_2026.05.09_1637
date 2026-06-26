/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_ESM_MESSAGES_H
#define HI2131_L3_NAS_ESM_MESSAGES_H

#include "esm_public.h"
#include "soc_radio_types.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif


typedef enum {
    /* MMC <-> ESM */
    ESM_INIT_NTF = msg_base(ESM) | msg_verbosity(NORMAL),
    ESM_DEINIT_NTF,
    ESM_SIM_STATE_IND,

    /* L4 <-> ESM */
    ESM_SET_CGDCONT_NTF,
    ESM_SET_CGAUTH_NTF,
    ESM_SET_CGEQOS_NTF,
    ESM_SET_CGTFT_NTF,
    ESM_GET_CGEQOSRDP_REQ,
    ESM_GET_CGEQOSRDP_CNF,
    ESM_GET_CGTFTRDP_REQ,
    ESM_GET_CGTFTRDP_CNF,

    ESM_PDP_SETUP_REQ,
    ESM_PDP_SETUP_CNF,
    ESM_PDP_SETUP_IND,

    ESM_PDP_RELEASE_REQ,
    ESM_PDP_RELEASE_CNF,
    ESM_PDP_RELEASE_IND,
#ifdef SUPPORT_VOLTE_IMSA
    ESM_EMER_PDP_RELEASE_IND,
#endif
    ESM_PDP_MODIFY_REQ,
    ESM_PDP_MODIFY_CNF,
    ESM_PDP_MODIFY_IND,

    ESM_EPS_ACTIVATE_IND,
    ESM_EPS_DEACTIVATE_IND,
    ESM_EPS_MODIFICATION_IND,

#ifdef NAS_FEATURE_CP
    ESM_DATA_REQ,
    ESM_DATA_CNF,
    ESM_DATA_IND,

    ESM_FLUSH_UL_DATA_IND,
    ESM_CP_SUSPEND_IND,
    ESM_CP_RESUME_IND,
#endif
#ifdef NAS_FEATURE_ROHC
    ESM_DATA_HEAD_COMP_BACKUP_IND,
#endif
    ESM_APN_BACKOFF_IND,

    /* ESM <-> AT */
    ESM_ERROR_CODE_IND,
    /* TIMER */
    ESM_MSG_BUTT
} esm_message_id_t;

typedef enum {
    ESM_PARA_SETTING = 0,
    ESM_PARA_DELETE
} esm_config_type;

typedef stack_empty_message_t esm_cp_suspend_ind_t;
typedef stack_empty_message_t esm_cp_resume_ind_t;
typedef stack_empty_message_t esm_init_ntf_t;
typedef stack_empty_message_t esm_deinit_ntf_t;
#ifdef SUPPORT_VOLTE_IMSA
typedef stack_empty_message_t esm_emer_pdp_release_ind_t;
#endif
typedef struct {
    stack_message_header_t  header;
    bool                    card_present;
} esm_sim_state_ind_t;

typedef struct {
    uint8_t             num_packet_filters;
    soc_tft_context     pf[MAX_NUM_PACKET_FILTERS];
} esm_tft_info_t;

typedef struct {
    stack_message_header_t  header;
    esm_pdn_trigger_type    trigger;
    uint8_t                 cid;
} esm_pdp_setup_req_t;

typedef esm_pdp_setup_req_t esm_pdp_rel_req_t;
typedef struct {
    stack_message_header_t  header;
    uint8_t                 cid;
    uint32_t                result;
    esm_pdn_addr            pdn_address;
} esm_pdp_setup_cnf_t;

typedef esm_pdp_setup_cnf_t esm_pdp_setup_ind_t;

typedef struct {
    stack_message_header_t  header;
    esm_pdn_trigger_type    trigger;
    uint8_t                 cid;
} esm_pdp_release_req_t;

typedef struct {
    stack_message_header_t  header;
    uint32_t                result;
    uint8_t                 cid;
} esm_pdp_release_cnf_t;

typedef esm_pdp_release_cnf_t esm_pdp_release_ind_t;

typedef struct {
    stack_message_header_t  header;
    uint8_t                 cid;
} esm_pdp_modify_req_t;

typedef struct {
    stack_message_header_t  header;
    uint8_t                 cid;
    uint32_t                result;
} esm_pdp_modify_cnf_t;

typedef esm_pdp_modify_cnf_t esm_pdp_modify_ind_t;

typedef struct {
    stack_message_header_t  header;
    uint8_t                 cid;
    uint8_t                 ebi;
    uint8_t                 linked_ebi;
    esm_pdn_trigger_type    trigger;
    nas_pdn_type            request_pdn_type;
    esm_cause               cause;
    bool                    emergency;
    nas_apn                 apn;
    esm_pdn_addr            pdn_addr;
    esm_pdn_eqos_t          eqos;
    esm_pco_rx              recv_pco;
    esm_tft_info_t          tft;
#ifdef SUPPORT_VOLTE_IMSA
    bool                    already_activate;
#endif
} esm_eps_activate_ind_t;

typedef struct {
    stack_message_header_t  header;
    uint8_t                 cid;
    uint8_t                 ebi;
    esm_pdn_eqos_t          eqos;
    esm_pco_rx              recv_pco;
    esm_tft_info_t          tft;
} esm_eps_modification_ind_t;

typedef struct {
    stack_message_header_t  header;
    uint8_t                 cid;
    uint8_t                 ebi;
} esm_eps_deactivate_ind_t;

typedef struct {
    stack_message_header_t  header;
    nas_data_pdu            data;
    uint8_t                 ebi;
    uint8_t                 rai;
    uint8_t                 flags;
    uint16_t                data_seq;
} esm_data_req_t;

typedef struct {
    stack_message_header_t  header;
    uint32_t                result;
    uint16_t                data_seq;
} esm_data_cnf_t;

typedef struct {
    stack_message_header_t  header;
    uint8_t                 ebi;
    nas_data_pdu            data;
} esm_data_ind_t;

#if defined(NAS_FEATURE_ROHC)
typedef struct {
    stack_message_header_t  header;
    uint8_t       *origin_header;     /*!< ESM malloc origin ip header, used to recover origin ip header
                                           in zero copy */
    uint16_t       origin_header_len; /*!< ESM malloc origin ip header length */
    uint16_t        cds_seq;           /*!< Data proc id */
} esm_data_head_comp_backup_ind_t;
#endif
typedef stack_empty_message_t esm_flush_ul_data_ind_t;

typedef struct {
    stack_message_header_t  header;
    nas_apn                 apn;
    esm_apn_backoff_type    status;
} esm_apn_backoff_ind_t;

typedef struct {
    stack_message_header_t  header;
    esm_cause               cause;
    uint8_t                 cid;
} esm_error_code_ind_t;

typedef struct {
    stack_message_header_t  header;
    esm_config_type         config_type;
    uint8_t                 cid;
    bool                    secure_pco;
    esm_pdn_cntx_t          cntx;
} esm_set_cgdcont_ntf_t;

typedef struct {
    stack_message_header_t  header;
    uint8_t                 cid;
    esm_pdn_auth_t          auth;
} esm_set_cgauth_ntf_t;

typedef struct {
    stack_message_header_t  header;
    uint8_t                 cid;
    esm_pdn_eqos_t          eqos;
} esm_set_cgeqos_ntf_t;

typedef struct {
    stack_message_header_t  header;
    esm_config_type         config_type;
    uint8_t                 cid;
    soc_tft_context         tft;
} esm_set_cgtft_ntf_t;

typedef struct {
    stack_message_header_t  header;
    uint8_t                 cid;
} esm_get_cgtftrdp_req_t;

typedef struct {
    stack_message_header_t  header;
    uint8_t                 cid;
    esm_tft_info_t          tft;
} esm_get_cgtftrdp_cnf_t;

typedef struct {
    stack_message_header_t  header;
    uint8_t                 cid;
} esm_get_cgeqosrdp_req_t;

typedef struct {
    stack_message_header_t  header;
    uint8_t                 cid;
    esm_pdn_eqos_t          eqos;
} esm_get_cgeqosrdp_cnf_t;


#ifdef __cplusplus
    #if __cplusplus
        }
    #endif
#endif


#endif

