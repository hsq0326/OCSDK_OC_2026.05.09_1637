/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_EMM_MESSAGES_H
#define HI2131_L3_NAS_EMM_MESSAGES_H


#include "nas_messages.h"
#include "stack_message.h"
#include "emm_esm_types.h"
#include "mmc_interface.h"
#include "emm_state.h"
#include "pdcp_messages.h"
#include "emm_interface.h"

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
/* 等效PLMN最大数 */
#define EMM_MAX_EQUPLMN_NUM         (8)

#define EMM_ATTACH_STATUS_DETACHED  0
#define EMM_ATTACH_STATUS_ATTACHED  1

#define EMERGENCY_NUM_MAX_SIZE 12
#define EMERGENCY_NUM_LIST_MAX_SIZE 20

typedef enum {
    EMC_SERVICE_POLICE           = 0x01,
    EMC_SERVICE_AMBULANCE        = 0x02,
    EMC_SERVICE_FIRE_BRIGADE     = 0x04,
    EMC_SERVICE_MARINE_GUARD     = 0x08,
    EMC_SERVICE_MOUNTAIN_RESCUE  = 0x10,
} emergency_service_value_t;

/*****************************************************************************
  3 Massage Declare
*****************************************************************************/


/*****************************************************************************
  4 Enum
*****************************************************************************/
typedef enum {
    EMM_BASE = msg_base(EMM) | msg_verbosity(NORMAL),
    /* power on/off = EMM_BASE+0x00 */
    EMM_INIT_REQ,
    EMM_INIT_CNF,
    EMM_DEINIT_REQ,
    EMM_DEINIT_CNF,
    EMM_SIM_DATA_NTF,
    EMM_RESTART_REQ,

    /* Attach = EMM_BASE+0x10 */
    EMM_ATTACH_NTF = EMM_BASE + 0x10,
    EMM_ATTACH_IND,
    EMM_INTRA_ATTACH_NTF,
    EMM_ATTACH_CONFIG_NTF,
    EMM_ATTACH_START_IND,
    EMM_PLMN_SRCH_IND,
    EMM_SYS_INFO_NTF,
    EMM_PLMN_SEARCH_START_NTF,
    EMM_NO_PLMN_NTF,
    EMM_NO_SERVICE_NTF,
    EMM_OOS_INIT_NTF,
    EMM_OOS_END_IND,
    EMM_CON_MODE_INFO_NTF,
    EMM_STAY_ON_CURRENT_PLMN_NTF,  // 当搜网结束且未发起小区选择, 通知EMM保持在当前的PLMN上s

    /* Detach = EMM_BASE+0x20 */
    EMM_DETACH_REQ = EMM_BASE + 0x20,
    EMM_DETACH_CNF,
    EMM_DETACH_IND,
    EMM_INTRA_DETACH_NTF,

    /* TAU/Service = EMM_BASE+0x30 */
    EMM_TAU_RESULT_IND = EMM_BASE + 0x30,
    EMM_SERVICE_RESULT_IND,

    /* EMM ESM = EMM_BASE+0x40 */
    EMM_ESM_DATA_REQ = EMM_BASE + 0x40,
    EMM_ESM_DATA_CNF,
    EMM_ESM_DATA_IND,
    EMM_ESM_PDN_CON_RSP,
    EMM_ESM_PDN_CON_NTF,
    EMM_ESM_PDN_CON_IND,
    EMM_ESM_PDN_REJ_NTF,
    EMM_BEARER_STATUS_NTF,
    EMM_BEARER_STATUS_IND,
    EMM_ESM_STATUS_IND,
#ifdef NAS_FEATURE_CP
    EMM_ESM_SUSPEND_IND,
    EMM_ESM_RESUME_IND,
#endif
    EMM_SERVICE_IND,
    EMM_RB_SETUP_IND,
    EMM_TAF_REL_REQ,
    EMM_ESM_CFG_IND,
    EMM_ESM_PLMN_IND,
    EMM_RPM_INIT_IND,
    EMM_RPM_GET_COUNTS_IND,
    EMM_RPM_GET_COUNTS_RSP,
    EMM_ESM_RELEASE_BEARER_IND,

    /* EMM CDS = EMM_BASE+0x60 */
    EMM_REESTABLISH_REQ = EMM_BASE + 0x60,
    EMM_REESTABLISH_CNF,
    EMM_REESTABLISH_IND,

    EMM_DRB_INFO_IND,
    EMM_UP_SUSPEND_IND,
    EMM_UP_RESUME_IND,
    EMM_SUPPORTED_FEATURES_IND,
#ifdef NAS_FEATURE_CP
    EMM_SERV_PLMN_RATE_RESET_IND,
#endif
    EMM_CDS_STATE_IND,

    EMM_TEST_LOOPBACK_CLOSE_REQ,
    EMM_TEST_LOOPBACK_OPEN_REQ,

    /* EMM LPP = EMM_BASE+0x70 */
    EMM_LPP_INIT_REQ = EMM_BASE + 0x70,
    EMM_LPP_DATA_REQ,
    EMM_LPP_DATA_CNF,
    EMM_LPP_DATA_IND,
    EMM_LPP_ERR_IND,
    EMM_LPP_STATUS_IND,
    EMM_LPP_CELL_CHANGE_IND,
    EMM_LPP_DEACTIVATE_REQ,
    EMM_LPP_REL_REQ,

    /* EMM SMS = EMM_BASE+0x80 */
    EMM_SMS_DATA_REQ = EMM_BASE + 0x80,
    EMM_SMS_DATA_CNF,
    EMM_SMS_REL_NTF,
    EMM_SMS_DATA_IND,
    EMM_SMS_ERR_IND,

    /* PSM = EMM_BASE+0x90 */
    EMM_ENTER_PSM_REQ = EMM_BASE + 0x90,
    EMM_ENTER_PSM_IND,
    EMM_EXIT_PSM_REQ,
    EMM_EXIT_PSM_IND,
    EMM_ABORT_SEARCH_IND,
    EMM_ABORT_SEARCH_RSP,
    EMM_PSM_STATUS_IND,
    EMM_RRC_START_ENTER_PSM_IND,
    EMM_RRC_STOP_ENTER_PSM_IND,

    /* Reserved Messages */

    /* OTHERS Messages */
    EMM_POWER_MODE_SET_REQ = EMM_BASE + 0xB0,
    EMM_EDRX_SET_REQ,
    EMM_SET_CIOT_OPT_REQ,
#if defined UE_TYPE_NB_IOT
    EMM_SET_NB_S1_DRX_REQ,
#endif
    EMM_SET_WB_S1_DRX_REQ,
    EMM_RAI_REQ,
    EMM_EDRX_RETURN_IND,
    EMM_T3324_T3412EXT_CHANGE_IND,
    EMM_PAGE_IND,
    EMM_INFORMATION_IND,
    EMM_CONN_STATUS_IND,
    EMM_ERROR_CODE_IND,
    EMM_GUTI_REALLOC_IND,
    EMM_RESET_PLMN_SELECTION_IND,
    EMM_INTRA_MRRC_CONN_FAIL,
    EMM_FAKE_CELL_DETECTED_IND,
#ifdef UE_TYPE_NB_IOT
    EMM_INTRA_SMC_NOTIFY,
#endif
} nas_emm_msg_id_t;

typedef enum {
    EMM_VERBOSE_LOG_BASE = msg_base(EMM) | MSG_LOG | msg_verbosity(VERBOSE),

    EMM_NORMAL_LOG_BASE = msg_base(EMM) | MSG_LOG | msg_verbosity(NORMAL),
    EMM_FSM_LOG,
    EMM_FSM_CACHE,
    EMM_CONN_STATE,
    EMM_INTRA_MSG,
    EMM_ATTACH_LOG,
    EMM_DETACH_LOG,
    EMM_MSG_UNHANDLE,

    EMM_WARRNING_LOG_BASE = msg_base(EMM) | MSG_LOG | msg_verbosity(WARNING),

    EMM_ERROR_LOG_BASE = msg_base(EMM) | MSG_LOG | msg_verbosity(ERROR),
} nas_emm_log_id_t;

typedef struct {
    bool enabled;
    uint8_t   f[RPM_NUM_FX];
    uint8_t   c_pdn[RPM_NUM_FX];
} esm_rpm_param;

typedef struct {
    stack_message_header_t header;
    bool              need_clear;
    esm_rpm_param          param;
    uint8_t                lr3;
} emm_rpm_init_ind_t;

typedef struct {
    stack_message_header_t header;
} emm_rpm_get_counts_ind_t;

typedef struct {
    stack_message_header_t header;
    bool reset_ftai_no_search;
} emm_reset_plmn_selection_ind_t;

typedef struct {
    stack_message_header_t header;
    uint8_t   c_pdn[USIM_RPM_NUM_FX];
} emm_rpm_get_counts_rsp_t;


typedef enum {
    EMM_SERVICE_IDLE,
    EMM_SERVICE_CONNECT,
} emm_service_status;

typedef struct {
    stack_message_header_t header;
    emm_service_status status;
} emm_service_ind_t;

typedef stack_empty_message_t emm_taf_rel_req_t;

typedef struct {
    stack_message_header_t header;
    bool ebi_status[MS_MAX_EBI_VAL + 1]; /*!< indexed by ebi, true if DRB/EBC setup */
    bool check_uplane_only;
} emm_rb_setup_ind_t;

typedef enum emm_attach_rslt_enum {
    EMM_ATT_RSLT_SUCCESS,
    EMM_ATT_RSLT_SUCCESS_W_O_PARA,             /* 已经attach过，不需要再发起attach */
#ifdef UE_TYPE_LTE
    EMM_ATT_RSLT_UPDATE_EMR_ONLY,              /* UE注册后，仅有一个承载且为紧急承载时 更新注册状态 */
#endif
    EMM_ATT_RSLT_CN_REJ,                       /* 网侧明确拒绝, 或ESM失败 */
    EMM_ATT_RSLT_FAILURE_W_PARA,               /* 24.301 - 5.5.1.2.6的b) c) d)情况，需要上报尝试次数 */
    EMM_ATT_RSLT_FAILURE,                      /* 其他ATTACH未指定原因的失败 */
    EMM_ATT_RSLT_FORBID_PLMN,                  /* PLMN被禁 */
    EMM_ATT_RSLT_FORBID_PLMN_FOR_GPRS,         /* PLMN FOR GRPS被禁 */
    EMM_ATT_RSLT_FORBID_TA_FOR_ROAMING,        /* TA FOR ROAM被禁 */
    EMM_ATT_RSLT_FORBID_TA_FOR_RPOS,           /* TA FOR RPOS被禁 */
    EMM_ATT_RSLT_SEVERE_NETWORK_FAILURE_PLMN,  /* severe network failure plmn */
    EMM_ATT_RSLT_FORBID_NBIOT_PLMN,            /* forbidden nbiot plmn */
    EMM_ATT_RSLT_MO_DETACH_FAILURE,            /* ATTACH未成功前收到用户detach请求 */
    EMM_ATT_RSLT_MT_DETACH_FAILURE,            /* ATTACH未成功前收到网侧detach请求 */
    EMM_ATT_RSLT_CN_REJ_EXT_CAUSE_NOT_ALLOWED,           /* 网侧拒绝原因#15且extended cause指示为nbiot/eutra-not-allowed
                                                  仅做入参，不会出现在消息中 */
    EMM_ATT_RSLT_ACCESS_BAR,                   /* Access Barred */
    EMM_ATT_RSLT_EST_SIG_REJ_W_O_EXT_TIMER,    /* NAS signalling connection establishment rejected by the network
                                                  without "Extended wait time" received from lower layers */
    EMM_ATT_RSLT_IMSI_CATCHER_DETECTED,
    EMM_ATT_RSLT_IMPLICIT_FAILURE,             /* 小区服务状态不支持请求的注册类型，未发起attach */
    EMM_ATT_RSLT_LOW_LAYER_FAILURE,            /* 底层失败 */
    EMM_ATT_RSLT_ADD_TEMP_FPLMN,               /* 通知MMC将当前plmn加入临时fplmn列表，搜下一个plmn */
    EMM_ATT_RSLT_BUTT
} emm_attach_rslt;

typedef enum emm_tau_rslt_enum {
    EMM_TAU_RSLT_SUCCESS,
    EMM_TAU_RSLT_SUCCESS_W_O_PARA,             /* 驻留后TAI in TAI list & EU1，位置信息已同步 */
    EMM_TAU_RSLT_CN_REJ,                       /* TAU网侧拒绝 */
    EMM_TAU_RSLT_FAILURE_W_PARA,               /* 更新失败，24.301 - 5.5.3.2.6 的b) c) d)情况，需要上报尝试次数 */
    EMM_TAU_RSLT_FAILURE,                      /* 其他未指定原因的失败 */
    EMM_TAU_RSLT_FORBID_PLMN,                  /* PLMN被禁 */
    EMM_TAU_RSLT_FORBID_PLMN_FOR_GPRS,         /* PLMN FOR GRPS被禁 */
    EMM_TAU_RSLT_FORBID_TA_FOR_ROAMING,        /* TA FOR ROAM被禁 */
    EMM_TAU_RSLT_FORBID_TA_FOR_RPOS,           /* TA FOR RPOS被禁 */
    EMM_TAU_RSLT_SEVERE_NETWORK_FAILURE_PLMN,  /* severe network failure plmn */
    EMM_TAU_RSLT_FORBID_NBIOT_PLMN,            /* forbidden nbiot plmn */
    EMM_TAU_RSLT_CN_REJ_NBIOT_NOT_ALLOWED,     /* 网侧拒绝原因#15且extended cause指示为nbiot-not-allowed
                                                  仅做入参，不会出现在消息中 */
    EMM_TAU_RSLT_CN_REJ_EUTRAN_NOT_ALLOWED,

    EMM_TAU_RSLT_ACCESS_BAR,                   /* Access Barred */
    EMM_TAU_RSLT_IMSI_CATCHER_DETECTED,
    EMM_TAU_RSLT_ADD_TEMP_FPLMN,               /* 通知MMC将当前plmn加入临时fplmn列表，搜下一个plmn */
    EMM_TAU_RSLT_BUTT
} emm_tau_rslt;

typedef enum emm_attach_type_enum {
    EMM_ATT_TYPE_NONE              = 0,
    EMM_ATT_TYPE_EPS_ONLY          = 1,
    EMM_ATT_TYPE_COMBINED_EPS_IMSI = 2,
    EMM_ATT_TYPE_EMERGENCY         = 6
} emm_attach_type;

typedef enum emm_attach_cause_enum {
    EMM_ATT_CAUSE_NONE                  = 0,
    EMM_ATT_CAUSE_FOR_INIT_EMER_BEARER  = 1,
    EMM_ATT_CAUSE_NORMAL                = 2,
} emm_attach_cause;

typedef enum emm_camped_type_enum {
    EMM_CAMPED_ON_AUTO_PLMN        = 0,
    EMM_CAMPED_ON_MANUAL_PLMN      = 1,
    EMM_CAMPED_NOT_ON_MANUAL_PLMN  = 2  /* Auto plmn search switch to manual plmn */
} emm_camped_type;


/*****************************************************************************
 枚举名    : emm_detach_rslt_enum
 协议表格  :
 ASN.1描述 :
 枚举说明  : DETACH的结果类型
*****************************************************************************/
typedef enum {
    EMM_DETACH_RSLT_SUCCESS = 0,
    EMM_DETACH_RSLT_ACCESS_BARRED,

    EMM_DETACH_RSLT_BUTT
} emm_detach_rslt_enum;

typedef enum {
    EMM_PLMN_SEL_ABORT,
    EMM_EST_REQ_ABORT,
    EMM_DETACH_REQ_ABORT,
} emm_abort_type;

typedef enum emm_detach_mode_enum {
    NAS_EMM_DETACH_MODE_NOT_SWITCH_OFF  = 0x00,
    NAS_EMM_DETACH_MODE_SWITCH_OFF      = 0x08,
    NAS_EMM_DETACH_MODE_SWITCH_OFF_USIM_RMV = 0x09,
    NAS_EMM_DETACH_MODE_BUTT
} emm_detach_mode;

/*****************************************************************************
 结构名    : emm_eplmn_stru
 协议表格  :
 ASN.1描述 :
 结构说明  : 等效PLMN数据结构
*****************************************************************************/
typedef struct {
    uint16_t                    eplmn_num;                              /* 等效 PLMN 个数   */
    osal_plmn_id                eplmn_list[EMM_MAX_EQUPLMN_NUM];
} emm_eplmn_stru;

typedef struct {
    uint8_t num;
    network_call_emergency_content ecc_content[NAS_EMER_NUM_LIST_MAX_LEN];
} num_list_stru;

/*****************************************************************************
结构名称    :mm_cn_cause_enum
使用说明    :24301 9.9.3.7 EMM cause
*****************************************************************************/
enum mm_cn_cause_enum {
    NAS_EMM_CAUSE_NULL                                       = 0x00, /* NULL（无原因）                           */
    NAS_EMM_CAUSE_IMSI_UNKNOWN_IN_HSS                        = 0x02, /* IMSI unknown in HLR                      */
    NAS_EMM_CAUSE_ILLEGAL_UE                                 = 0x03, /* Illegal MS                               */

    NAS_EMM_CAUSE_IMEI_NOT_ACCEPTED                          = 0x05, /* IMEI not accepted                        */
    NAS_EMM_CAUSE_ILLEGAL_ME                                 = 0x06, /* Illegal ME                               */
    NAS_EMM_CAUSE_EPS_SERV_NOT_ALLOW                         = 0x07, /* GPRS services not allowed                */
    NAS_EMM_CAUSE_EPS_SERV_AND_NON_EPS_SERV_NOT_ALLOW        = 0x08, /* GPRS services and non-GPRS
                                                                       services not allowed                     */
    NAS_EMM_CAUSE_UE_ID_NOT_DERIVED                          = 0x09, /* MS identity cannot be derived
                                                                       by the network                           */
    NAS_EMM_CAUSE_IMPLICIT_DETACHED                          = 0x0A, /* Implicitly detached                      */
    NAS_EMM_CAUSE_PLMN_NOT_ALLOW                             = 0x0B, /* PLMN not allowed                         */
    NAS_EMM_CAUSE_TA_NOT_ALLOW                               = 0x0C, /* Location area not allowed                */
    NAS_EMM_CAUSE_ROAM_NOT_ALLOW                             = 0x0D, /* Roaming not allowed in
                                                                       this location area                       */
    NAS_EMM_CAUSE_EPS_SERV_NOT_ALLOW_IN_PLMN                 = 0x0E, /* GPRS services not allowed in this PLMN   */
    NAS_EMM_CAUSE_NO_SUITABL_CELL                            = 0x0F, /* No Suitable Cells In Location Area       */
    NAS_EMM_CAUSE_MSC_UNREACHABLE                            = 0x10, /* MSC temporarily not reachable            */
    NAS_EMM_CAUSE_NETWORK_FAILURE                            = 0x11, /* Network failure                          */
    NAS_EMM_CAUSE_CS_NOT_AVAIL                               = 0x12,
    NAS_EMM_CAUSE_ESM_FAILURE                                = 0x13,
    NAS_EMM_CAUSE_MAC_FAILURE                                = 0x14, /* MAC failure                              */
    NAS_EMM_CAUSE_SYNCH_FAILURE                              = 0x15, /* Synch failure                            */
    NAS_EMM_CAUSE_PROCEDURE_CONGESTION                       = 0x16, /* Congestion                               */
    NAS_EMM_CAUSE_UE_SECU_CAP_MISMATCH                       = 0x17,
    NAS_EMM_CAUSE_SECU_MODE_REJECTED_UNSPECIFIED             = 0x18,
    NAS_EMM_CAUSE_NOT_AUTHORIZED_FOR_THIS_CSG                = 0x19,

    NAS_EMM_CAUSE_REQUESTED_SER_OPTION_NOT_AUTHORIZED_IN_PLMN = 0x23, /* Requested service option not authorized
                                                                         in this PLMFN */

    NAS_EMM_CAUSE_CS_FALLBACK_CALL_EST_NOT_ALLOWED           = 0x26,
    NAS_EMM_CAUSE_CS_DOMAIN_TMP_NOT_ALLOWED                  = 0x27,
    NAS_EMM_CAUSE_NO_EPS_BEARER_CONTEXT_ACTIVATED            = 0x28,

    NAS_EMM_CAUSE_SERVER_NETWORK_FAILURE                     = 0x2A,

    NAS_EMM_CAUSE_SEMANTICALLY_INCORRECT_MSG                 = 0x5F, /* Semantically incorrect message           */
    NAS_EMM_CAUSE_INVALID_MANDATORY_INF                      = 0x60, /* Invalid mandatory information            */
    NAS_EMM_CAUSE_MSG_NONEXIST_NOTIMPLEMENTE                 = 0x61, /* Message type non-existent or
                                                                       not implemented                          */
    NAS_EMM_CAUSE_MSG_TYPE_NOT_COMPATIBLE                    = 0x62, /* Message type not compatible with the
                                                                       protocol state                           */
    NAS_EMM_CAUSE_IE_NONEXIST_NOTIMPLEMENTED                 = 0x63, /* Information element non-existent or
                                                                       not implemented                          */
    NAS_EMM_CAUSE_CONDITIONAL_IE_ERROR                       = 0x64, /* Conditional IE error                     */
    NAS_EMM_CAUSE_MSG_NOT_COMPATIBLE                         = 0x65, /* Message not compatible with protocol state  */
    NAS_EMM_CAUSE_PROTOCOL_ERROR                             = 0x6F, /* Protocol error, unspecified              */

    NAS_EMM_CAUSE_NOT_PRESENT                                = 0xFF  /* 信元中不包含emm cause              */
};
typedef uint8_t emm_cn_cause;

/*****************************************************************************
  5 STRUCTURE
*****************************************************************************/

/*****************************************************************************
 结构名称: emm_init_req_t
 协议表格:
 ASN.1 描述:
 结构说明:
*****************************************************************************/
typedef struct {
    stack_message_header_t header;                                          /* _H2ASN_Skip */
    bool      usim_state;
} emm_init_req_t;


/*****************************************************************************
 结构名称: emm_sim_data_ntf_t
 协议表格:
 ASN.1 描述:
 结构说明:
*****************************************************************************/
typedef struct {
    stack_message_header_t header;                                          /* _H2ASN_Skip */
    bool              is_sim_data_update;
    bool              dcn_id_present;
    uint16_t               dcn_id;
} emm_sim_data_ntf_t;

/*****************************************************************************
 结构名称: emm_deinit_cnf_t
 协议表格:
 ASN.1 描述:
 结构说明:
*****************************************************************************/
typedef stack_empty_message_t emm_deinit_cnf_t;

/*****************************************************************************
 结构名称: emm_deinit_req_t
 协议表格:
 ASN.1 描述:
 结构说明:
*****************************************************************************/
typedef struct {
    stack_message_header_t header;                                          /* _H2ASN_Skip */
    bool     force_power_off;
} emm_deinit_req_t;

/*****************************************************************************
 结构名称: emm_init_cnf_t
 协议表格:
 ASN.1 描述:
 结构说明:
*****************************************************************************/
typedef struct {
    stack_message_header_t header;                                          /* _H2ASN_Skip */

    /* 执行结果 */
    uint32_t result;
} emm_init_cnf_t;

/*****************************************************************************
 结构名称: emm_detach_req_t
 协议表格:
 ASN.1 描述:
 结构说明:MMC_LMM_DETACH_REQ_STRU结构
*****************************************************************************/
typedef struct {
    stack_message_header_t header;                                          /* _H2ASN_Skip */

    /* 执行结果 */
    emm_detach_mode detach_mode;
} emm_detach_req_t;

typedef stack_empty_message_t emm_detach_ntf_t;
typedef stack_empty_message_t emm_intra_detach_ntf_t;

typedef struct {
    stack_message_header_t header;
    emm_attach_cause       attach_cause;
    bool                   reg_without_pdn;
    emm_camped_type        camped_type;     /* 仅用于attach之后 再次发起attach */
    bool                   higher_prio_plmn_exists;         /* 仅用于attach之后 再次发起attach */
    bool                   is_user_attach;
} emm_attach_config_ntf_t;

typedef stack_empty_message_t   emm_attach_ntf_t;
typedef stack_empty_message_t   emm_intra_attach_ntf_t;
typedef stack_empty_message_t   emm_attach_start_ind_t;
typedef stack_empty_message_t   emm_plmn_srch_ind_t;


typedef struct {
    stack_message_header_t header;
    emm_attach_rslt   result;
    emm_cn_cause      rej_cause;          /* Attach Reject时的拒绝原因 */
    bool         ext_cause;          /* 是否有extended cause - NBIoT not allowed */
    uint8_t           attempt_count;      /* ATTACH尝试次数 */
    eps_update_status update_status;      /* 当前EPS update status */
    bool         intg_protected;     /* Attach Reject是否有完保 */
    tracking_area_id  cur_tai;
    emm_eplmn_stru    eplmn_list;         /* 等效PLMN LIST, CN消息中的EPLMN */
    bool              emergency_attach;
    num_list_stru     emergency_num_list;
    bool              sms_forbidden;
} emm_attach_ind_t;

typedef struct {
    stack_message_header_t header;
    emm_tau_rslt      result;
    emm_cn_cause      rej_cause;          /* 拒绝时的原因值 */
    bool         ext_cause;          /* 是否有extended cause - NBIoT not allowed */
    uint8_t           attempt_count;      /* TAU尝试失败次数 */
    eps_update_status update_status;      /* 当前EPS update status */
    bool         intg_protected;     /* TAU Reject是否有完保 */
    tracking_area_id  cur_tai;
    emm_eplmn_stru    eplmn_list;         /* 网侧分配的等效PLMN LIST */
    bool         sms_forbidden;      /* TAU Accept but "SMS services not available in this PLMN" */
} emm_tau_result_ind_t;

/*****************************************************************************
 结构名    : LMM_MMC_SERVICE_RESULT_IND_STRU
 协议表格  :
 ASN.1描述 :
 结构说明  : LMM_MMC_SERVICE_RESULT_IND_STRU数据结构
*****************************************************************************/
typedef struct {
    stack_message_header_t header;
    mmc_lmm_service_rslt   result;
    emm_cn_cause       cn_cause;
} emm_service_result_ind_t;

typedef struct {
    stack_message_header_t header;
    eps_update_status update_status;
} emm_oos_end_ind_t;

/*****************************************************************************
 结构名称: nas_lmm_mmc_detach_ind_t
 协议表格:
 ASN.1 描述:
 结构说明:LMM_MMC_DETACH_IND_STRU结构,若ATTACH过程中收到CN发送的MT DETACH消息，
 LMM 通过此消息响应，不会再发送LMM_MMC_ATTACH_CNF或LMM_MMC_ATTACH_IND消息
*****************************************************************************/
typedef struct {
    stack_message_header_t header;                                          /* _H2ASN_Skip */

    uint32_t                          bit_op_cn_req_type  : 1;
    uint32_t                          bit_op_cn_cause     : 1;
    uint32_t                          bit_op_loc_det_type : 1;
    uint32_t                          bit_spare           : 29;

    /* DETACH的响应结果:网侧触发的DETACH或本地DETACH */
    uint32_t     detach_type;

    /* 本地DETACH类型 */
    uint32_t loc_det_type;
    /* 网侧触发的DETACH类型 */
    uint32_t  cn_req_type; /* 接口文档中需说明 */

    /* 网侧下发的原因值 */
    uint8_t         cn_cause;
    bool        intg_protected;
}emm_detach_ind_t;

/*****************************************************************************
 结构名称: LMM_MMC_DETACH_CNF_STRU
 协议表格:
 ASN.1 描述:
 结构说明:LMM_MMC_DETACH_CNF_STRU结构,若ATTACH过程中收到MMC发送的DETACH REQ消息，
 LMM 通过此消息响应，不会再发送LMM_MMC_ATTACH_CNF或LMM_MMC_ATTACH_IND消息
*****************************************************************************/
typedef struct {
    stack_message_header_t header;                                          /* _H2ASN_Skip */
    /* UE触发的DETACH响应结果 EMM_DETACH_RSLT_ENUM */
    emm_detach_rslt_enum   result;
}emm_detach_cnf_t;

typedef stack_empty_message_t emm_plmn_search_start_ntf_t;
typedef stack_empty_message_t emm_no_service_ntf_t;
typedef stack_empty_message_t emm_oos_init_ntf_t;
typedef stack_empty_message_t emm_stay_on_current_plmn_ntf_t;
typedef stack_empty_message_t emm_page_ind_t;

typedef struct {
    stack_message_header_t header;

    osal_plmn_id           plmn_id;
    tracking_area_code     tac;
    uint32_t               cell_id;

    bool              in_ac11_to_15;
    bool              reg_without_pdn;     /* 驻留的PLMN是否支持reg without pdn */
#ifdef FEATURE_SUPPORT_EDT
    bool              cp_edt_supported;    /*!< UE is allowed to initiate CP-EDT in the cell */
    bool              up_edt_supported;    /*!< UE is allowed to initiate UP-EDT in the cell */
#endif
    bool              search_needed;
    bool              is_anycell_select;       /* 当前小区是否是anycell搜网模式下搜到的 */
    bool              ims_emergency_support;
    bool              search_aborted;          /* 当前小区是否是中断搜网后驻留的 */
} emm_sys_info_ntf_t, emm_con_mode_info_ntf_t;

typedef struct {
    stack_message_header_t header;                                          /* _H2ASN_Skip */
} emm_no_plmn_ntf_t;

typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    bool                mode;
    uint16_t                 requested_periodic_tau;
    uint16_t                 requested_active_time;
} emm_power_mode_set_req_t;

typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    bool                mode;
    uint8_t                  requested_edrx_value;
    uint8_t                  requested_window_len;
} emm_edrx_set_req_t;

typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    uint16_t                 drx_cycle;
} emm_set_wb_s1_drx_req_t;

typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    uint8_t                  supported_ue_opt;
    uint8_t                  preferred_ue_opt;
} emm_set_ciot_opt_req_t;

typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    uint16_t                 requested_nb_s1_drx;
} emm_set_nb_s1_drx_req_t;

/*******************EMM structs for TAF Begin******************************/
typedef struct {
    stack_message_header_t  header;         /*!< Header of the primitive */
#ifdef NAS_FEATURE_SUPPORT_CP_CIOT_OPTIMIZATION
    bool               exception_data; /*!< Normal or Exception reestablish type */
#endif
#ifdef FEATURE_SUPPORT_EDT
    /* R15 only */
    pdcp_ul_data_t          edt_data; /*!< EDT user plane data included if edt_allowed and resuming a connection */
#endif
    bool emergency;
} emm_reestablish_req_t;

typedef struct {
    stack_message_header_t header;
    nas_ul_pdu_status cause;
} emm_reestablish_cnf_t;

typedef stack_empty_message_t emm_reestablish_ind_t;

typedef stack_empty_message_t emm_sms_data_cnf_t;

typedef stack_empty_message_t emm_restart_req_t;

typedef struct {
    stack_message_header_t  header; /* Header of the primitive */
#ifdef FEATURE_SUPPORT_EDT
    /* release 15 only */
    bool                    up_edt_supported;  /*!< if UP-EDT supported by UE and network in current cell */
#endif
} emm_up_resume_ind_t;

typedef stack_empty_message_t emm_up_suspend_ind_t;
typedef stack_empty_message_t emm_esm_resume_ind_t;
typedef stack_empty_message_t emm_esm_suspend_ind_t;

typedef struct {
    stack_message_header_t  header; /*!< Header of the primitive */
    uint8_t                 mode;
} emm_rai_req_t;

typedef struct {
    stack_message_header_t  header; /*!< Header of the primitive */

    bool                emm_reg_without_pdn_conn;

    bool                cplane_ciot_opt_support;
    bool                h_comp_cplane_ciot_opt_support;

    bool                s1u_data_trans_support;
    bool                uplane_ciot_opt_support;
    uint8_t                  uplane_ciot_opt_preferred;
} emm_supported_features_ind_t;

typedef struct {
    stack_message_header_t  header; /*!< Header of the primitive */

    uint8_t                   num_drbs;
    drb_mapping             drb_list[MAX_DRB];
} emm_drb_info_ind_t;

typedef stack_empty_message_t emm_serv_plmn_rate_reset_ind_t;

typedef enum {
    EMM_STATE_OUT_OF_SERVICE = 0, /* lost service while registered, no UL/DL data */
    EMM_STATE_DETACHED,
    EMM_STATE_POWER_SAVING_MODE,  /* entered Power Saving Mode, no DL data can be received */
    EMM_STATE_IN_SERVICE,         /* entered normal service, UL/DL data possible */
    EMM_STATE_BACKOFF_STARTED,    /* no UL data can be sent while back off timer running */
    EMM_STATE_BUTT,
} emm_cds_state;

typedef struct {
    stack_message_header_t       header; /*!< Header of the primitive */

    emm_cds_state   state;
    bool       on_ehplmn;
} emm_cds_state_ind_t;


typedef stack_empty_message_t emm_test_loopback_open_req_t;

typedef struct {
    stack_message_header_t       header; /*!< Header of the primitive */

    ue_test_loop_mode        test_loop_mode;

    loop_a_drb_list          lb_drb_list;    /*!< loop A, LB DRB list */
    ms                       delay;          /*!< loop B/G, delay in milli seconds */
    loopback_operation_mode  operation_mode; /*!< loop G, op mode */
    uint8_t                    repetition;     /*!< loop G, repetition */
} emm_test_loopback_close_req_t;

typedef enum {
    EMM_MMC_CONN_IDLE   = 0x00,       /* 无连接存在 */
    EMM_MMC_CONN_ESTING = 0x01,       /* 建链过程中 */
    EMM_MMC_CONN_DATA   = 0x02,       /* 有连接 */
    EMM_MMC_CONN_BUTT,
} emm_conn_status;

typedef enum {
    CAUSE_NONE               = 0x00,    // 无状态切换码
    CAUSE_IDLE_WAIT_SYS_INFO = 0x01,    // 切换至idle，但需要等待RRC上报RRC_CELL_SELECT_IND
} emm_status_cause;
typedef struct {
    stack_message_header_t       header; /*!< Header of the primitive */
    emm_conn_status              status;
    emm_status_cause             cause;
} emm_conn_status_ind_t;

typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */

    uint8_t           act_type;
    uint8_t           requested_edrx_value;
    uint8_t           requested_paging_time_window;
    uint8_t           nw_provided_edrx_value;
    uint8_t           paging_time_window;
} emm_edrx_return_ind_t;

typedef stack_empty_message_t emm_t3324_t3412ext_change_ind_t;

typedef struct {
    stack_message_header_t                   header; /*!< Header of the primitive */

    uint8_t                local_time_zone;
    bool              local_time_zone_available;

    uint8_t                universal_and_local_time_zone[EMM_UNI_LOCAL_TZ_LEN];
    bool              universal_and_local_time_zone_available;

    uint8_t                network_daylight_saving_time;
    bool              network_daylight_saving_time_available;
} emm_information_ind_t;

typedef struct {
    stack_message_header_t            header; /*!< Header of the primitive */
    soc_ue_pcell_info                 fake_cell_info;
} emm_fake_cell_detected_ind_t;

/* PSM related messages structure */

typedef struct {
    stack_message_header_t       header; /*!< Header of the primitive */
    psm_mode_t                   psm_mode;
    enter_psm_cause_t            enter_psm_cause;
} emm_enter_psm_req_t;

typedef struct {
    stack_message_header_t       header; /*!< Header of the primitive */
    bool                    psm_reject;
    psm_status_t                 psm_status;
} emm_enter_psm_ind_t;

typedef struct {
    stack_message_header_t       header; /*!< Header of the primitive */
    exit_psm_cause_t             exit_psm_cause;
} emm_exit_psm_req_t;

typedef struct {
    stack_message_header_t       header; /*!< Header of the primitive */
    exit_psm_cause_t             exit_psm_cause;
} emm_exit_psm_ind_t;

typedef struct {
    stack_message_header_t header;
    psm_status_t         psm_status;
} emm_psm_status_ind_t;

typedef stack_empty_message_t emm_rrc_start_enter_psm_ind_t;
typedef stack_empty_message_t emm_rrc_stop_enter_psm_ind_t;

typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    emm_abort_type           type;
} emm_abort_search_ind_t;

typedef stack_empty_message_t emm_abort_search_rsp_t;
typedef stack_empty_message_t emm_part1_data_update_ntf_t;

typedef struct {
    stack_message_header_t       header; /*!< Header of the primitive */
    emm_cn_cause             cause;
} emm_error_code_ind_t;

typedef struct {
    stack_message_header_t       header; /*!< Header of the primitive */
    osal_plmn_id                 plmn_id; /* Update for rplmn */
} emm_guti_realloc_ind_t;

/*****************************************************************************
 结构名称: emm_sms_data_req_t
 协议表格:
 ASN.1 描述:
 结构说明:
*****************************************************************************/
typedef struct {
    stack_message_header_t header;
    ul_sms_data_node       nas_data;
} emm_sms_data_req_t;

typedef stack_empty_message_t emm_sms_rel_ntf_t;
/*****************************************************************************
 结构名称: emm_sms_data_ind_t
 协议表格:
 ASN.1 描述:
 结构说明:
*****************************************************************************/
typedef struct {
    stack_message_header_t header;
    nas_data_pdu           nas_data;
} emm_sms_data_ind_t;

/*****************************************************************************
 结构名称: emm_sms_err_ind_t
 协议表格:
 ASN.1 描述:
 结构说明:
*****************************************************************************/
typedef struct {
    stack_message_header_t header;
    nas_ul_pdu_status      cause;
} emm_sms_err_ind_t;

typedef stack_empty_message_t emm_intra_smc_notify_t;

/*******************EMM structs for TAF End******************************/


typedef struct {
    stack_message_header_t      header; /*!< Default message header, containing src, destination, length etc */
    emm_parallel_fsm        emm_fsm_id;
    emm_main_state          cur_main_state;    /*!< additional info, e.g. current EMM state, cause etc */
    emm_sub_state           cur_sub_state;
    emm_main_state          dest_main_state;    /*!< additional info, e.g. current EMM state, cause etc */
    emm_sub_state           dest_sub_state;
} emm_fsm_log_t;

typedef struct {
    stack_message_header_t      header;
    emm_rrc_conn_state      cur_state;
    emm_rrc_conn_state      dest_state;
} emm_conn_state_t;

typedef struct {
    stack_message_header_t      header;
    stack_msg_id                message_id;
} emm_msg_unhandle_t;

typedef emm_msg_unhandle_t      emm_intra_msg_t;

typedef struct {
    stack_message_header_t      header;
    uint8_t                     attach_type;
    bool                   reg_without_pdn;
    uint8_t                     camped_type;
    bool                        higher_prio_plmn_exists;
    uint8_t                     attempt_count;
} emm_attach_log_t;

typedef struct {
    stack_message_header_t      header;
    uint8_t                     detach_type_mo;
    uint8_t                     detach_mode;
    uint8_t                     detach_atmp_cnt;
    uint8_t                     mt_detach_acc_tx_cnt;
    uint8_t                     cause;
} emm_detach_log_t;

/*****************************************************************************
  6 UNION
*****************************************************************************/


/*****************************************************************************
  7 Extern Global Variable
*****************************************************************************/

/*****************************************************************************
  8 Fuction Extern
*****************************************************************************/

/*****************************************************************************
  9 OTHERS
*****************************************************************************/

#ifdef __cplusplus
    #if __cplusplus
        }
    #endif
#endif

#endif /* end of HI2131_L3_NAS_EMM_MESSAGES_H */
