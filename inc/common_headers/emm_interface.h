/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_EMM_INTERFACE_H
#define HI2131_L3_NAS_EMM_INTERFACE_H

#include "nas_kv_relevant.h"
#include "soc_utils.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

/*****************************************************************************
*****************************************************************************/
/*****************************************************************************
  1 Include Headfile
*****************************************************************************/


/*****************************************************************************
  2 Macro
*****************************************************************************/
#define  EMM_UNI_LOCAL_TZ_LEN     7
#define  EMM_TZ_INDEX             6
#define NAS_MAX_EDRX_VALUE        15
#define NAS_MAX_PTW_VALUE         15
/**
 * @brief  TAC  as defined in 24.301
 *
 */
#define TAC_INDEX_0               0
#define TAC_INDEX_1               1
#define LAC_INDEX_0               0
#define LAC_INDEX_1               1
#define EMM_TAC_SIZE              2
#define MME_GROUP_ID_LEN          2
#define M_TMSI_LEN                4
#define EMM_TAI_SIZE              (PLMN_ID_LEN + EMM_TAC_SIZE)
#define EMM_MAX_TAI_LIST_SIZE     16     /* limit to 16 - 24.301 - 9.9.3.33  */
#define EMM_INVALID_KSI           0x7

#define NAS_EMM_ATMP_COUNT_MAX    5
#define NAS_EMERGENCY_NUM_MAX_LEN 100
#define NAS_EMER_NUM_LIST_MAX_LEN 20
#define NAS_EMC_NUM_INFO_MIN_LEN  2
#ifdef UE_TYPE_LTE
#define DELAYED_AC_BAR_IND_NOT_EXIST                0
#define DELAYED_AC_BAR_IND_EXIST_MASK               0xFF00
#endif
/*****************************************************************************
  3 Massage Declare
*****************************************************************************/


/*****************************************************************************
  4 Enum
*****************************************************************************/
/* EMM SERVICE STATUS */
typedef enum {
    EMM_NOT_REGISTERED_NOT_SEARCH = 0,
    EMM_REGISTERED_HOME_NETWORK,
    EMM_NOT_REGISTERED_BUT_SEARCHING,
    EMM_REGISTRATION_DENIED,
    EMM_UNKNOWN_REGISTERED_STATUS,
    EMM_REGISTERED_ROAMING,
    EMM_REGISTERED_SMS_HOME,     /* attached without PDN connectivity */
    EMM_REGISTERED_SMS_ROAMING,  /* attached without PDN connectivity */
    EMM_CREG_NOT_INIT
} emm_cereg_status;

/* EMM Connection States */
typedef enum {
    EMM_IDLE = 0,
    EMM_CONNECTED
} emm_con_state;

typedef enum {
    TEST_LOOP_MODE_A   = 0, /*!< user plane: loopback PDCP SDUs, applying scaling */
    TEST_LOOP_MODE_B   = 1, /*!< user plane: loopback IP packets, applying UL TFT function */
    TEST_LOOP_MODE_G   = 6, /*!< control plane: loopback contents of ESM Data Transport via EMM or RLC */
    TEST_LOOP_MODE_H   = 7, /*!< control plane: loopback SMS TPDU data via EMM or RLC */
    TEST_LOOP_MODE_I   = 8, /*!< control plane: loopback IP packets in ESM Data Transport, applying UL TFT */
    TEST_LOOP_UNDEFINE = 255
} ue_test_loop_mode;

/* 0 means data return at the EMM entity for UE test loop mode G or the SMR SAP for UE test loop mode H
 * 1 means data return at RLC AM-SAP of SRB1bis for NB-IoT UE */
typedef enum {
    EMM_SMR_SAP            = 0,
    RLC_AM_SAP             = 1,
    LOOP_BACK_SAP_UNDEFINE = 255
} loopback_operation_mode;

typedef enum {
    NAS_UL_PDU_STATUS_OK = 0,
    NAS_UL_PDU_STATUS_ESTAB_FAIL,
    NAS_UL_PDU_STATUS_ACCESS_BARRED,
    NAS_UL_PDU_STATUS_FAIL_TX,
    NAS_UL_PDU_STATUS_CONNECTION_RELEASE,
    NAS_UL_PDU_STATUS_ABNORMAL_RELEASE,
    NAS_UL_PDU_STATUS_DETACHED,
    NAS_UL_PDU_STATUS_MEMORY_ALLOC_FAIL,
    NAS_UL_PDU_STATUS_SERVICE_NOT_SUPPORTED,
    NAS_UL_PDU_STATUS_BACKOFF_RUNNING,  // 定时器已启动不具备发送条件
    NAS_UL_PDU_STATUS_NO_CELL,
    NAS_UL_PDU_STATUS_WRONG_STATE,
    NAS_UL_PDU_STATUS_CONNECTION_REESTAB,
    NAS_UL_PDU_STATUS_RRC_PREPARING, // rrc正在读取MIB等系统消息，等完成后会上报RRC_CELL_SELECT_IND恢复发数
    NAS_UL_PDU_STATUS_NEED_RETRANS,
    NAS_UL_PDU_STATUS_TX_NOT_ALLOW,
    NAS_UL_PDU_STATUS_CONGESTION  // service被拒且启动了相关定时器
} nas_ul_pdu_status;

/**
 * @brief  Activation Status Codes
 */
typedef enum {
    ACT_STATUS_OK = 0,            /*!<  AS Activated and running. */
    ACT_STATUS_ERROR              /*!<  Error during AS Activation. */
} activation_status_codes;

/**
 * @brief  Deactivation scenario
 */
typedef enum {
    SWITCH_OFF_DEACTIVATION_TYPE = 0, /*!< Switch off mode */
    PSM_DEACTIVATION_TYPE             /*!< power saving mode */
} de_activation_type;

/**
 * @brief  Cause of establishment in RRC_EST_REQ
 */
typedef enum {
    INVALID_EST_CAUSE = 0,
    ORIGINATING_CALLS_EST_CAUSE,          /*!< For Service Req for uplink data  */
    ORIGINATING_SIGNALLING_EST_CAUSE,     /*!< For ESM messaging */
    TERMINATING_CALL_EST_CAUSE,           /*!< For paging response */
    EMERGENCY_EST_CAUSE,                  /*!< For emergency */
    HIGH_PRIOR_ACCESS_ESTAB_CAUSE,        /*!< For AC11 TO 15 - not directly passed in the prim */
    DELAY_TOLERANT_EST_CAUSE,             /*!< For Service req for uplink data for low priority devices */
    MO_VOICE_CALL_EST_CAUSE,              /*!< For VOLTE - not directly passed in the prim */
    MO_EXCEPTION_DATA_EST_CAUSE,          /*!< For Control plane Service Req for exception data(NBIOT only) */
} establish_cause;

/**
 * @brief  Call type associated with the RRC establishment cause
 */
typedef enum {
    EMM_CALL_TYPE_NONE = 0,
    EMM_CALL_TYPE_ORIGINATING_CALLS,
    EMM_CALL_TYPE_ORIGINATING_SIGNALLING,
    EMM_CALL_TYPE_TERMINATING_CALLS,
    EMM_CALL_TYPE_EMERGENCY_CALLS,
    EMM_CALL_TYPE_ORIGINATING_MMTEL_VOICE,
    EMM_CALL_TYPE_ORIGINATING_SMS,
    EMM_CALL_TYPE_ORIGINATING_SMSOIP,
} emm_call_type;

typedef enum {
    NAS_EMM_NO_BAR_REL_ACTION = 0,
    NAS_EMM_TAU_BAR_REL_ACTION,
    NAS_EMM_ATTACH_BAR_REL_ACTION,
    NAS_EMM_SMS_LPP_BAR_REL_ACTION,
    NAS_EMM_UL_USER_DATA_BAR_REL_ACTION,
    NAS_EMM_DETACH_BAR_REL_ACTION
} emm_bar_rel_action;

typedef enum {
    NAS_EMM_NO_BACKOFF_EXPIRY_ACTION = 0,
    NAS_EMM_ATTACH_BACKOFF_EXPIRY_ACTION,
    NAS_EMM_TAU_BACKOFF_EXPIRY_ACTION,
    NAS_EMM_SERVICE_REQ_BACKOFF_EXPIRY_ACTION
} emm_backoff_timer_action;

/*****************************************************************************
  5 STRUCTURE
*****************************************************************************/
typedef struct {
    bool   e_drx_info_valid;   /* Indicates whether e_drx_info is valid or not ?? */
    uint8_t  paging_time_window;    /* as received from network */
    uint8_t  edrx_value;            /* as received from network */
    uint16_t paging_time_window_ms; /* in mS */
    uint16_t t_edrx;                /* eDRX cycle parameter 'TeDRX' */
} edrx_nw_info;

typedef struct {
#if defined(ROBOT_TEST) || defined(ROBOT_SINGLE)
    bool  sim_file_present;          /* robot only */
#endif
    nas_kv_nas_config_t nas_config;
} usim_nas_config;

typedef uint8_t  tracking_area_code[EMM_TAC_SIZE];

/**
 * @brief  Tracking Area Id Type: PLMN and TAC
 *
 */
typedef struct {
    osal_plmn_id            plmn_id;
    tracking_area_code      tac;
} tracking_area_id;

/**
 * @brief  List of shared TAI for the cell stored in emm_location_info
 */
typedef struct {
    uint8_t          num_tais;
    tracking_area_id tai_list[EMM_MAX_TAI_LIST_SIZE];
} tracking_area_list;

typedef tracking_area_id location_area_id;
typedef uint8_t   nas_k_asme[K_ASME_SIZE];
typedef uint8_t   emm_mme_code;             /* MME Code part of GUTI */
typedef uint8_t   emm_mtmsi[M_TMSI_LEN];    /* M-TMSI Format 24.301 */

/**
 * @brief  S-Temporary Mobile Subcriber identity
 */
typedef struct {
    bool    valid;      /*!< TRUE means s_tmsi is valid */
    emm_mme_code mme_code;
    emm_mtmsi    m_tmsi;     /*!< M-Temporary Mobile Subcriber identity */
} nas_s_tmsi;

typedef struct {
    uint8_t               attach_type;
    bool             reg_without_pdn;
    uint8_t               camped_type;
    bool                  higher_prio_plmn_exists;
    uint8_t               attempt_count;
    uint8_t               attach_complete_count;
} emm_attach_report;

typedef struct {
    uint8_t                                detach_mode;
    bool                              detach_req_send_succ;
    uint8_t                                detach_atmp_cnt;
    uint8_t                                cause;
} emm_detach_report;

typedef struct {
    uint8_t     ksiasme;
    uint32_t    ul_nas_count;
    uint32_t    dl_nas_count;
    uint32_t    fail_times;
    uint8_t     integrity_check_fail_times;
} emm_secu_report;

typedef struct {
    uint8_t                   ser_start_cause;
    uint8_t                   est_cause;
    bool                 data_valid;
    uint8_t                   attempt_count;
#ifdef NAS_FEATURE_SUPPORT_CP_CIOT_OPTIMIZATION
    bool                 start_in_conn;
#endif
} emm_ser_report;

typedef struct {
    uint8_t                      emm_tau_type;
    uint8_t                      tau_start_cause;
    uint8_t                      tau_attempt_cnt;
    bool                    idle_tau;
    bool                    active_flag;
    bool                    signalling_active_flag;
    bool                    t3412_expired;
    uint8_t                      settings_sync_status;
    uint8_t                      settings_to_sync;
    uint8_t                      trigger_tau_rrc_rel;
    bool                    local_bearer_deactivation;
    bool                    wait_as_camp_on;
} emm_tau_report;

typedef struct {
    uint8_t                        as_state;
    uint8_t                        drb_status;
    uint8_t                        sim_stat;
    uint8_t                        ps_sim_validity;
} emm_pub_info_report;

typedef struct {
    uint8_t        msg_buff_count;
    uint8_t        rrc_conn_state;
    uint16_t        emm_state;
    uint16_t        secu_state;
} emm_main_context_report;

typedef struct {
    uint8_t                      bar_attempt_counter;
    uint16_t                     bar_req_cause_mask;
    emm_bar_rel_action           bar_rel_action;
#ifdef UE_TYPE_LTE
    uint8_t                      barred_start_cause;        /* 记录NAS_EMM_UL_USER_DATA_BAR_REL_ACTION发起原因 */
#endif
} emm_bar_rel_timer_info;

typedef struct {
    bool                   low_priority_flag;
    bool                   exception_flag;
    osal_plmn_id                backoff_plmn;
    ms                          start_time;
    emm_backoff_timer_action    expiry_action;
} emm_backoff_timer_info;

typedef struct {
    bool enabled;
    uint8_t   n1;
    uint8_t   t1;
    uint8_t   c_br_1;
    uint8_t   c_r_1;
    uint8_t   cur_n1_count;
}emm_rpm_ctrl_data;

typedef enum {
    CALL_EMER_CATEGORG_INVAILD          = 0,
    CALL_EMER_CATEGORG_POLICE           = 0x01,
    CALL_EMER_CATEGORG_AMBULANCE        = 0x02,
    CALL_EMER_CATEGORG_FIRE_BRIGADE     = 0x04,
    CALL_EMER_CATEGORG_MARINE_GUARD     = 0x08,
    CALL_EMER_CATEGORG_MOUNTAIN_RESCUE  = 0x10,
    CALL_EMER_CATEGORG_MAN_INIT_ECALL   = 0x20,
    CALL_EMER_CATEGORG_AUTO_INIT_ECALL  = 0x40,
    CALL_EMER_CATEGORG_BUTT             = 0x80,
} network_call_emergency_cat;

typedef struct {
    uint8_t                                     category_value;
    uint8_t                                     emer_num_len;
    uint8_t                                     emer_num_value[NAS_EMERGENCY_NUM_MAX_LEN];
} network_call_emergency_content;

typedef enum {
    EMM_SEND_ALLOWED            = 0,
    EMM_SEND_BARRED             = 1,
    EMM_SEND_NOT_ALLOWED_OTHERS = 2,

    EMM_SEND_REJ_BUTT = 0xFFFFFFFF,
} emm_send_state;
/*****************************************************************************
  6 UNION
*****************************************************************************/


/*****************************************************************************
  7 Extern Global Variable
*****************************************************************************/

/*****************************************************************************
  8 Fuction Extern
*****************************************************************************/

void emm_init(void);
void emm_task_dispatcher(void* context, void* wrapper);
uint8_t emm_get_con_state_by_app(void);
bool emm_get_w_o_pdn_required(void);
bool emm_check_back_off_is_running(void);
ms emm_get_back_off_timer_remainder(void);
bool emm_check_cp_data_back_off_is_running(void);
#ifdef NAS_FEATURE_CP_BACKOFF
ms emm_get_cp_data_back_off_timer_remainder(void);
#endif
uint64_t emm_get_t3412_value(void);
uint8_t emm_get_service_state(void);
bool emm_get_nw_supports_sms(void);
uint8_t emm_get_emm_state(uint8_t *emm_sub_state);
bool emm_is_registered(void);
bool emm_is_connected_or_activity_in_progress(void);
uint8_t emm_get_cereg_reject_cause(void);
bool emm_get_cereg_reject_flag(void);
uint8_t emm_get_ceer_reject_cause(void);
uint8_t emm_get_ceer_reject_flag(void);
uint16_t emm_get_t3324_value(void);
#ifdef UE_TYPE_LTE
uint16_t emm_get_enhanced_ac_bar_ind(void);
#endif
bool emm_has_no_attach_cause(void);
bool emm_is_attach_for_init_emer_bear(void);
bool emm_is_attach_for_emer_bearer_service(void);
bool emm_will_attempt_emer_attach(void);
uint16_t emm_get_t3412_ext_value(void);
bool emm_get_emm_reg_w_o_pdn_conn_feature_support(void);
bool emm_check_service_gap_timer_applies(void);
ms emm_get_t3447_remainder(void);
bool emm_get_uplane_data_support(void);
void emm_save_variables(void);
edrx_nw_info *emm_get_e_drx_info(void);
bool emm_rpm_app_reset_allowed(void);
tracking_area_list *emm_get_forbid_tai_list_for_roaming(void);
tracking_area_list *emm_get_forbid_tai_list_for_rpos(void);
bool emm_is_ta_in_forbid_reg_service_tai_list(const tracking_area_id *ta);
nas_s_tmsi emm_get_s_tmsi(void);
bool emm_get_t3324_expired(void);
#if (defined(ROBOT_TEST) || defined(UT_TEST) || defined(IT_TEST)) && !defined(ROBOT_SINGLE)
void emm_process_msg(stack_message_wrapper_t *wrapper);
#endif
emm_send_state emm_check_for_sending_attach(bool emergency);
extern void emm_clear_forbidden_tai_list(void);
bool emm_check_rpm_t1_running(void);
#if defined(USE_DIAG)
void get_emm_attach_report_stat(emm_attach_report *emm_attach_rpt);
#endif
#if defined(USE_DIAG)
void get_emm_detach_report_stat(emm_detach_report *emm_detach_rpt);
#endif
#if defined(USE_DIAG)
void get_emm_secu_report_stat(emm_secu_report *emm_secu_rpt);
#endif
#if defined(USE_DIAG)
void get_emm_ser_report_stat(emm_ser_report *emm_ser_rpt);
#endif
#if defined(USE_DIAG)
void get_emm_tau_report_stat(emm_tau_report *emm_tau_rpt);
#endif
#if defined(USE_DIAG)
void get_emm_pub_info_report_stat(emm_pub_info_report *emm_pub_info_rpt);
#endif
#if defined(USE_DIAG)
void get_emm_t3440_rel_cause_report_stat(uint8_t *emm_t3440_rel_cause_rpt);
#endif
#if defined(USE_DIAG)
void get_emm_bar_rel_timer_info_report_stat(emm_bar_rel_timer_info *emm_bar_rel_timer_info_rpt);
#endif
#if defined(USE_DIAG)
void get_emm_backoff_timer_info_report_stat(emm_backoff_timer_info *emm_backoff_timer_info_rpt);
#endif
#if defined(USE_DIAG)
void get_emm_main_context_report_stat(emm_main_context_report *emm_main_context_rpt);
#endif
#if defined(USE_DIAG)
void get_emm_rpm_report_stat(emm_rpm_ctrl_data *emm_rpm_rpt);
#endif

#ifdef NAS_FEATURE_LPP
typedef void (*emm_lpp_send_message_fun)(stack_message_wrapper_t *wrapper);
void emm_lpp_send_message_fun_register(emm_lpp_send_message_fun fun);
#endif
/*****************************************************************************
  9 OTHERS
*****************************************************************************/

#ifdef __cplusplus
    #if __cplusplus
        }
    #endif
#endif

#endif /* end of HI2131_L3_NAS_EMM_INTERFACE_H */
