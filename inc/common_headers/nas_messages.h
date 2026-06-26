/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_MESSAGES_H
#define HI2131_L3_NAS_MESSAGES_H

#if defined (ROBOT_TEST)
#include "nas_rpc_debug.h"
#endif
#include "nas_rpm.h"
#include "emm_interface.h"
#include "nas_fsm.h"
#include "nas_debug.h"
#include "usim_interface.h"


typedef enum {
    /* MMC timers : placed here for NAS_DBG_TIMER log */
    TI_MMC_PTL_BASE_NO_TIMER = (msg_base(MMC) | msg_verbosity(NORMAL)) + 0x50,
    TI_NAS_MMC_AVAILABLE_TIMER,

    TI_NAS_MMC_WAIT_USIM_PART1_CNF,
    TI_NAS_MMC_WAIT_LMM_START_CNF,

    TI_NAS_MMC_REGISTRATION_MONITOR_TIMER,
    TI_NAS_MMC_PLMN_SEARCH_TIMER,
    TI_NAS_MMC_STORED_PLMN_SEARCH_TIMER,
    TI_NAS_MMC_HPPLMN_SEARCH_TIMER,
    TI_NAS_MMC_BG_PLMN_SEARCH_TIMER,
    TI_NAS_MMC_UPDATE_REG_UNKNOWN_STAT_TIMER,
#ifdef UE_TYPE_LTE
    TI_NAS_MMC_ANY_CELL_SELECT_TIMER,
    TI_NAS_MMC_EMER_FAST_PLMN_SEL_TIMER,
#endif
    TI_EMM_PTL_T3245,
    TI_EMM_PTL_T3247,
    TI_EMM_PTL_SEVERE_NET_FAILURE,
    TI_EMM_PTL_TH_NBIOT_NOT_ALLOWED, /* 23.122 CR349 */
    TI_NAS_POWER_OFF_GUARD_TIMER, /* read from KV, power down guard timer */
    TI_NAS_MMC_TIMER_BUTT,

    TI_EMM_PTL_BASE_NO_TIMER = (msg_base(EMM) | msg_verbosity(NORMAL)) + 0xD0,
    TI_EMM_PTL_T3402,
    TI_EMM_PTL_T3410,
    TI_EMM_PTL_T3411,
    TI_EMM_PTL_T3412,
    TI_EMM_PTL_T3416,
    TI_EMM_PTL_T3417,
    TI_EMM_PTL_T3418,
    TI_EMM_PTL_T3420,
    TI_EMM_PTL_T3421,
    TI_EMM_PTL_T3430,
    TI_EMM_PTL_T3440,
    TI_EMM_PTL_BACK_OFF, /* T3346 */
    TI_EMM_PTL_T3325,
    TI_EMM_PTL_T3324, /* T3324 */
#ifdef UE_TYPE_NB_IOT
    TI_EMM_PTL_ACCESS_BAR_REL,
#endif
    TI_EMM_PTL_RPM_T1,
    TI_EMM_PTL_RPM_N1,
    TI_EMM_PTL_RPM_LR1,
    TI_EMM_PTL_RPM_LR2,
    TI_EMM_PTL_CP_DATA_BACK_OFF, /* T3448 */
    TI_EMM_PTL_T3449,
    TI_EMM_PTL_T3447,
    TI_EMM_PTL_DEL_FORB_TA_PROID,
    TI_EMM_PTL_TI_BUTT,

    TI_NAS_AT_TIMER_BASE = (msg_base(AT) | msg_verbosity(NORMAL)) + 0x50,
    AT_POWER_ON_TIMER_EXPIRY,
    TI_NAS_AT_TIMER_BUTT,

    TI_NAS_TAF_TIMER_BASE = (msg_base(TAF) | msg_verbosity(NORMAL)) + 0x50,
    TAF_TIMER_TX_MONITOR,
    TAF_PLMN_RATE_CTRL_TIMER,
    TAF_LB_DELAY_TIMER,
    TAF_SERVICE_MONITOR_TIMER,
    TAF_APN_RATE_CTRL_TOTAL_DATA_TIMER,
    TAF_APN_RATE_CTRL_EXPT_DATA_TIMER,
    TI_NAS_TAF_TIMER_BUTT,

    TI_NAS_ESM_TIMER_BASE = (msg_base(ESM) | msg_verbosity(NORMAL)) + 0x50,
    ESM_TIMER_T3480,
    ESM_TIMER_T3481,
    ESM_TIMER_T3482,
    ESM_TIMER_T3492,
    ESM_TIMER_T3396,
    ESM_TIMER_RPM_LR3,
    ESM_TIMER_RPM_FX,
    ESM_TIMER_RPM_F4,
    ESM_TIMER_FREE_PTI,
    ESM_TIMER_RETRANS_PTI,
    TI_NAS_ESM_TIMER_BUTT,
} nas_timer_id_t;

typedef nb_iot_timer_expiry_ind usim_chan_setup_timeout_t;
typedef nb_iot_timer_expiry_ind usim_chan_rel_timeout_t;
typedef nb_iot_timer_expiry_ind usim_chan_pdn_track_timeout_t;
typedef nb_iot_timer_expiry_ind usim_uicc_deact_timeout_t;

typedef nb_iot_timer_expiry_ind ti_emm_ptl_t3402_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_t3410_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_t3411_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_t3412_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_t3416_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_t3417_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_t3418_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_t3420_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_t3421_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_t3430_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_t3440_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_back_off_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_severe_net_failure_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_th_nbiot_not_allowed_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_t3325_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_t3324_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_access_bar_rel_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_t3245_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_t3247_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_rpm_t1_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_rpm_n1_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_rpm_lr1_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_rpm_lr2_t;

typedef nb_iot_timer_expiry_ind ti_emm_ptl_cp_data_back_off_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_t3449_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_t3447_t;
typedef nb_iot_timer_expiry_ind ti_emm_ptl_del_forb_ta_proid_t;

typedef nb_iot_timer_expiry_ind ti_emm_state_wait_switch_off_timer_t;
typedef nb_iot_timer_expiry_ind ti_emm_state_switch_off_timer_t;

typedef nb_iot_timer_expiry_ind emm_back_off_timer_expiry_t;
typedef nb_iot_timer_expiry_ind emm_cp_data_backoff_timer_expiry_t;
typedef nb_iot_timer_expiry_ind emm_hpplmn_search_timer_expiry_t;
typedef nb_iot_timer_expiry_ind emm_plmn_search_timer_expiry_t;
typedef nb_iot_timer_expiry_ind emm_stored_plmn_search_timer_expiry_t;
typedef nb_iot_timer_expiry_ind emm_power_down_timer_expiry_t;
typedef nb_iot_timer_expiry_ind emm_severe_net_faliure_timer_expiry_t;
typedef nb_iot_timer_expiry_ind emm_t3325_timer_expiry_t;
typedef nb_iot_timer_expiry_ind emm_t3245_timer_expiry_t;
typedef nb_iot_timer_expiry_ind emm_t3247_timer_expiry_t;
typedef nb_iot_timer_expiry_ind emm_forb_ta_delete_timer_expiry_t;
typedef nb_iot_timer_expiry_ind emm_access_bar_rel_timer_expiry_t;
typedef nb_iot_timer_expiry_ind emm_avail_plmn_search_timer_expiry_t;
typedef nb_iot_timer_expiry_ind emm_t3449_timer_expiry_t;  /* 24.301 CR3001 */
typedef nb_iot_timer_expiry_ind emm_t3447_timer_expiry_t;  /* 24.301 CR2982 */
typedef nb_iot_timer_expiry_ind emm_th_timer_expiry_t;     /* 23.122 CR349 */

typedef nb_iot_timer_expiry_ind esm_pti_timer_t;
typedef nb_iot_timer_expiry_ind esm_timer_t3481_t;
typedef nb_iot_timer_expiry_ind esm_timer_t3482_t;
typedef nb_iot_timer_expiry_ind esm_timer_t3492_t;
typedef nb_iot_timer_expiry_ind esm_timer_t3396_t;
typedef nb_iot_timer_expiry_ind esm_timer_rpm_lr3_t;
typedef nb_iot_timer_expiry_ind esm_timer_rpm_fx_t;
typedef nb_iot_timer_expiry_ind esm_timer_rpm_f4_t;
typedef nb_iot_timer_expiry_ind emmsm_rpm_fx_timer_expiry_t;
typedef nb_iot_timer_expiry_ind emmsm_rpm_f4_timer_expiry_t;
typedef nb_iot_timer_expiry_ind esm_timer_free_pti_t;
typedef nb_iot_timer_expiry_ind esm_timer_retrans_pti_t;

typedef nb_iot_timer_expiry_ind at_power_on_timer_expiry_t;
typedef nb_iot_timer_expiry_ind at_cfun_monitor_timer_t;
typedef nb_iot_timer_expiry_ind at_registration_monitor_timer_t;
typedef nb_iot_timer_expiry_ind at_nsq_change_monitor_timer_t;

typedef nb_iot_timer_expiry_ind taf_timer_tx_monitor_t;
typedef nb_iot_timer_expiry_ind taf_plmn_rate_ctrl_timer_t;
typedef nb_iot_timer_expiry_ind taf_lb_delay_timer_t;
typedef nb_iot_timer_expiry_ind taf_service_monitor_timer_t;
typedef nb_iot_timer_expiry_ind taf_apn_rate_ctrl_total_data_timer_t;
typedef nb_iot_timer_expiry_ind taf_apn_rate_ctrl_expt_data_timer_t;

typedef nb_iot_timer_expiry_ind usim_status_timer_expiry_t;
typedef nb_iot_timer_expiry_ind usim_proact_timer_expiry_t;
typedef nb_iot_timer_expiry_ind usim_poll_timer_expiry_t;
typedef nb_iot_timer_expiry_ind usim_susp_timer_expiry_t;
typedef nb_iot_timer_expiry_ind usim_edrx_timer_expiry_t;

typedef nb_iot_timer_expiry_ind usim_chan_setup_timer_expiry_t;
typedef nb_iot_timer_expiry_ind usim_chan_rel_timer_expiry_t;
typedef nb_iot_timer_expiry_ind usim_uicc_deact_timer_expiry_t;

typedef nb_iot_timer_expiry_ind sms_tr1m_expiry_t;
typedef nb_iot_timer_expiry_ind sms_tr2m_expiry_t;
typedef nb_iot_timer_expiry_ind sms_mo_tc1m_expiry_t;
typedef nb_iot_timer_expiry_ind sms_mt_tc1m_expiry_t;
typedef nb_iot_timer_expiry_ind sms_conc_expiry_t;

typedef nb_iot_timer_expiry_ind mn_power_on_timer_expiry_t;

typedef stack_empty_message_t emm_error_back_off_timer_expiry_t;

typedef struct {
    stack_message_header_t header;

    bool r15;
    bool edt_supported;
    bool drbs_suspended;
    bool one_pdu_queued;
    bool nas_rai_req;
} nas_edt_dbg_t;

typedef nas_edt_dbg_t nas_dbg_cp_edt_t;
typedef nas_edt_dbg_t nas_dbg_up_edt_t;

/* DEBUG PRIMITIVES */
typedef enum {
    /* VERBOSE */
    NAS_LOG_VERBOSE = msg_base(NAS) | MSG_LOG | msg_verbosity(VERBOSE),
    MMC_LOG_DBG,

    /* NORMAL */
    NAS_LOG_NORMAL = msg_base(NAS) | MSG_LOG | msg_verbosity(NORMAL),
    NAS_LOG_EMMSM_INFO,
    NAS_DBG_INTEGRITY_PARAMS,
    NAS_DBG_SECURITY_PARAMS,
    NAS_DBG_ENCRYPTION_TIME,
    NAS_DBG_TIMER,
    NAS_DBG_PLMN,
    NAS_DBG_NAS_MSG,
    NAS_DBG_STATE_INFO,
    NAS_DBG_EMM_RPM_COUNTS,
    NAS_DBG_ESM_RPM_COUNTS,
    NAS_DBG_RPM_FX_COUNT,
    NAS_DBG_IP_PACKET,
    NAS_DBG_AT_CMD_IN_PROGRESS,
    NAS_DBG_LOG_RPC_IND,
    NAS_DBG_UP_EDT,
    NAS_DBG_CP_EDT,

    NAS_LOG_MMC_FSM,
    NAS_DBG_PLMN_SELECT_LIST,
    NAS_LOG_PSM,
    NAS_LOG_REJECT_ERROR,
    NAS_INTRA_MSG,
    NAS_FSM_CACHE,
    NAS_DBG_PLMNWACT,
    /* WARNING */
    NAS_LOG_WARNING = msg_base(NAS) | MSG_LOG | msg_verbosity(WARNING),

    /* ERROR */
    NAS_LOG_ERROR = msg_base(NAS) | MSG_LOG | msg_verbosity(ERROR),
} nas_log_id_t;

/** Structure to print EMMSM event logs of different verbosity */
typedef struct {
    stack_message_header_t      header; /*!< Default message header, containing src, destination, length etc */

    nas_dbg_type              event;   /*!< debug info */
    uint16_t                      info;    /*!< additional info, e.g. current EMMSM state, cause etc */
    uint16_t                      info2;
} nas_log_error_t, nas_log_warning_t, nas_log_normal_t, nas_log_verbose_t;

typedef struct {
    stack_message_header_t      header; /*!< Default message header, containing src, destination, length etc */
    bool     psm_enhance_config;
    bool     wait_for_as_enter_psm_ind;
    bool     react_from_psm;
    bool     wait_rrc_activated;
    bool     detach_req_pend_in_psm;
    bool     t3324_expired;
    bool     t3324_running;
    psm_status_t  psm_status;
    exit_psm_cause_t  psm_exit_action;
    as_state_t    as_state;
    psm_log_id_t  id;
} nas_log_psm_t;

typedef struct {
    stack_message_header_t      header; /*!< Default message header, containing src, destination, length etc */

    uint32_t                      log_fsm_id;    /*!< additional info, e.g. current EMMSM state, cause etc */
    uint32_t                      src_sta;
    uint32_t                      dst_sta;    /*!< additional info, e.g. current EMMSM state, cause etc */
    uint32_t                      event;
} nas_log_mmc_fsm_t;

typedef nas_log_verbose_t nas_log_emmsm_info_t;

#if defined (ENABLE_SECURITY_INFO_DBG)
/** Structure to print EMM security info */
typedef struct {
    stack_message_header_t      header; /*!< Default message header, containing src, destination, length etc */

    uint8_t       k_asme[K_ASME_SIZE];
    uint8_t       k_nas_int[EMM_K_NAS_SIZE];
    uint8_t       k_nas_enc[EMM_K_NAS_SIZE];
    uint8_t       e_ksi;
    uint32_t      uplink_nas_count;
    uint32_t      dnlink_nas_count;
    uint8_t       integrity_algorithm;
    uint8_t       ciphering_algorithm;
} nas_dbg_security_params_t;

/** Structure to print input to EMM F9 integrity algorithm */
typedef struct {
    stack_message_header_t      header; /*!< Default message header, containing src, destination, length etc */

    uint8_t       integrity_algorithm;
    uint32_t      count;
    uint16_t      direction;
    uint8_t       mac[EMM_MAC_CODE_SIZE];
} nas_dbg_integrity_params_t;

/** Structure to print encryption time. */
typedef struct {
    stack_message_header_t      header; /*!< Default message header, containing src, destination, length etc */

    uint8_t   encryption_algorithm;
    uint16_t  data_len;
    uint16_t  direction;
    uint32_t  encryption_time_us;
} nas_dbg_encryption_time_t;
#endif

/** Structure to indicate start/stop EMMSM timers */
typedef struct {
    stack_message_header_t      header; /*!< Default message header, containing src, destination, length etc */

    nas_dbg       action;
    nas_timer_id_t prim_id;
    secnds          duration;
} nas_dbg_timer_t;

/** Structure to log PLMN lists from USIM */
typedef struct {
    stack_message_header_t      header; /*!< Default message header, containing src, destination, length etc */

    nas_dbg   plmn_type;
    osal_plmn_id     plmn_id;
} nas_dbg_plmn_t;

typedef struct {
    stack_message_header_t      header; /*!< Default message header, containing src, destination, length etc */

    nas_dbg   plmn_type;
    osal_plmn_id     plmn_id;
    bool             lte_supported;
    uint8_t          acc_tech[USIM_ACC_TECH_LEN];
} nas_dbg_plmnwact_t;

/** Structure to log NAS (EMM ESM TEST) L3 message */
#define NAS_MAX_NAS_MSG_LEN  300
typedef struct {
    stack_message_header_t      header; /*!< Default message header, containing src, destination, length etc */

    nas_dbg             direction;                 /**< UL or DL PDU */
    emm_sec_hdr_type    security_hdr;              /**< NAS security header type */
    nas_msg_type        msg_type;                  /**< L3 NAS message type */
    uint16_t              len;                       /**< Length of #data[] */
    uint8_t               data[NAS_MAX_NAS_MSG_LEN]; /**< non-security protected msg, dynamically set to correct size */
} nas_dbg_nas_msg_t;

typedef stack_empty_message_t  nas_log_reject_error_t;

typedef nas_dbg_nas_msg_t  nas_dbg_ip_packet_t;

typedef struct {
    stack_message_header_t  header; /*!< Default message header */

    /* -------------------------   EMM States   ---------------------------- */
    bool    paging_rsp_required;
    bool    rai_pending;
    bool    dereg_entry_detected;
    bool    est_req_in_progress;
    bool    abort_est_req_in_progress;
    bool    nas_signalling_connection_recovery;
    bool    eps_reg_status;
    bool    out_of_service_when_attached;

    /* -------------------------   ESM States   ---------------------------- */
    bool    esm_local_bearer_deactivation;

    /* -------------------------   ATTACH States   ---------------------------- */
    bool    user_attach_pending;
    bool    attach_pending;
    bool    user_attach_req;
    bool    proc_rej_action_in_progress;    /* this flag is attach, tau, service req */
    bool    reg_without_pdn_connection;

    /* -------------------------   Detach States   ------------------------- */
    bool    detach_pending;
    bool    user_detach_req_rxd;

    /* -------------------------   TAU States   ------------------------- */
    bool    signalling_active_flag;
    bool    tau_pending;
    bool    user_plane_data_suspended;

    /* ----------------------    PSM States  ------------------------- */
    psm_status_t psm_status;
    bool    psm_re_activation_needed;

    /* -------------------------   USIM States   ------------------------- */
    bool    valid_for_ps;

    /* -------------------------   PLMN States   ---------------------------- */
    bool    plmn_search_in_progress;
    bool    manual_plmn_selection_in_progress;
    bool    manual_plmn_search_in_progress;
    bool    plmn_selection_in_progress;
    bool    user_reselection_in_progress;
    bool    user_plmn_search_req_rxed;
    bool    cell_available;
    bool    available_plmn_search_is_pending;

    /* -------------------------   HPLMN States   ---------------------------- */
    bool    hplmn_search_in_progress;
    bool    hplmn_selection_in_progress;
} nas_dbg_state_info_t;

/** Structure to log RPM counts */
typedef struct {
    stack_message_header_t      header; /*!< Default message header, containing src, destination, length etc */

    uint8_t   n1;
    uint8_t   cur_n1;
    uint8_t   c_br_1;
    uint8_t   c_r_1;
} nas_dbg_emm_rpm_counts_t;

typedef struct {
    stack_message_header_t      header; /*!< Default message header, containing src, destination, length etc */

    uint8_t   c_pdn[USIM_RPM_NUM_FX];
} nas_dbg_esm_rpm_counts_t;

typedef struct {
    stack_message_header_t      header; /*!< Default message header, containing src, destination, length etc */

    rpm_ctrl_type  fx_type;
    uint8_t   max_count;
    uint8_t   cur_count;
} nas_dbg_rpm_fx_count_t;

typedef intra_msg_t nas_intra_msg_t;

typedef fsm_cache_log_t nas_fsm_cache_t;

typedef struct {
    uint8_t                 count;
    uint8_t                 priority;
    uint8_t                 flags;
    uint16_t                proc_times;
    stack_msg_id            message_id;
} nas_log_cache_msg;

typedef struct {
    stack_message_header_t   header;
    uint16_t                 key;
    soc_ret                  error;
} nas_log_get_kv_error_t;

#if defined (ROBOT_TEST)
typedef struct {
    stack_message_header_t      header; /*!< Default message header, containing src, destination, length etc */

    PROTOCOL_TO_APPLICATION_COMMANDS rpc_command;
    rpc_data                             data;
} nas_dbg_log_rpc_ind_t;
#endif

typedef enum {
    PANIC_NAS_CREATE_QUEUE_FAIL = 0,
    PANIC_NAS_SET_TASK_TO_NOTIFY_FAIL,
    PANIC_NAS_TASK_QUEUE_SEND_FAIL,
    PANIC_NAS_REGISTRATION_MONITOR_TIMEOUT,
    PANIC_NAS_UNEXPECTED_STATE,
} nas_panic_id;

void nas_send_messages(stack_message_wrapper_t *wrapper);

#endif
