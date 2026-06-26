/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Author:
 * Create: 2023-3-1
 */

#ifndef USIM_MESSAGES_H
#define USIM_MESSAGES_H

#include <stdint.h>
#include <stdbool.h>
#include "soc_ret.h"
#include "esm_public.h"
#include "lte_timer.h"
#include "stack_message.h"
#ifdef SUPPORT_VOLTE_IMSA
#include "imsa_mmc_message.h"
#endif
#include "usim_interface.h"
#include "usim_base_apdu.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

#define USIM_SMS_PDU_MAX_LEN              176   /* SMS 175 + STATU 1   */

typedef enum {
    /* AT to SIM */
    USIM_ACTIVE_CARD_REQ = msg_base(USIM) | msg_verbosity(NORMAL),
    USIM_ACTIVE_CARD_CNF,
    USIM_STK_REFRESH_IND,
    USIM_DEACTIVE_CARD_REQ,
    USIM_DEACTIVE_CARD_CNF,
    USIM_PAC_IND,
    USIM_CLEAR_FPLMN_IND,
    USIM_CPIN_CHECK_PRESENCE_REQ,
    USIM_CPIN_CHECK_PRESENCE_CNF,

    USIM_PIN_HANDLE_REQ,
    USIM_PIN_HANDLE_CNF,
    USIM_PIN_VERIFY_IND,
    USIM_OPEN_CHANEL_REQ,
    USIM_CLOSE_CHANEL_REQ,
    USIM_UICC_STATUS_CONTROL_REQ,
    USIM_EFSMS_DATA_REQ,
    USIM_EFSMS_DATA_CNF,
    USIM_INQUIRE_SMS_CAPACITY_REQ,
    USIM_INQUIRE_SMS_CAPACITY_CNF,

    /* EMM to USIM primitives */
    USIM_AUTHENTICATION_REQ,
    USIM_UPDATE_FILE_REQ,
    USIM_REGISTER_STATUS_NTF,
    USIM_EMM_AVAILABILITY_IND,
    USIM_EMM_NETWORK_REJECT_IND,
    USIM_EDRX_PSM_INFO_NTF,
    USIM_RPM_INFO_REQ, /* just used for module test */
    USIM_ENTER_PSM_STATE_NTF,
    USIM_EXIT_PSM_STATE_NTF,
    USIM_CHECK_PRESENCE_NTF,

    /* ESM to USIM primitives */
    USIM_MSISDN_INFO_IND,

    /* USIM to EMM primitives */
    USIM_PART1_DATA_UPDATE_IND,
    USIM_AUTHENTICATION_CNF,
    USIM_CARD_STATUS_IND,
    USIM_STEERING_ROAMING_IND,
    USIM_RPM_INFO_IND,

    /* USIM to ESM Primitive */
    USIM_PSDO_SETTINGS_IND,

    // 新增AT---USIM接口
    USIM_CLOSE_CHANEL_CNF,
    USIM_OPEN_CHANEL_CNF,
    USIM_AT_CMD_SIM_STATE_IND,
    USIM_UICC_STATUS_CONTROL_CNF,
    USIM_CHECK_STATUS_IND,
    USIM_RECV_AT_APDU_REQ,
    USIM_RECV_AT_APDU_CNF,
    USIM_RECV_AT_CRSM_REQ,
    USIM_RECV_AT_CRSM_CNF,
    USIM_RECV_AT_ICCID_REQ,
    USIM_RECV_AT_ICCID_CNF,
    USIM_RESET_UPDATE_FILE_NTF,

    /* MMC <---> EMM primitives */
    USIM_CARD_INSERT_IND,
    USIM_PART1_DATA_REQ,
    USIM_PART1_DATA_CNF,

    /* USIM timer Primitives */
    USIM_CHAN_SETUP_TIMER_EXPIRY,
    USIM_CHAN_REL_TIMER_EXPIRY,
    USIM_UICC_DEACT_TIMER_EXPIRY,
    USIM_STATUS_TIMER_EXPIRY,
    USIM_PROACT_TIMER_EXPIRY,
    USIM_EDRX_TIMER_EXPIRY,
    TI_NAS_USIM_TIMER_BUTT,

    /* USIM DEBUG LOG */
    USIM_LOG_DBG,
    USIM_DBG_TIMER,
} usim_message_ids;

typedef enum {
    USIM_PIN_VERIFY_PIN1_NEEDED     = SOC_RET_SIM_PIN_REQUIRED,
    USIM_PIN_VERIFY_PUK1_NEEDED     = SOC_RET_SIM_PUK_REQUIRED,
    USIM_PIN_VERIFY_PUK1_BLOCKED    = SOC_RET_SIM_PUK_BLOCKED,
    USIM_PIN_VERIFY_ADM_NEEDED,
    USIM_PIN_NO_NEED,
} usim_pin_verify_cause;

typedef enum {
    EMM_USIM_TYPE_EPS_ATTACH      = 0x09,
    EMM_USIM_TYPE_TA_UPDATE       = 0x0B,
    EMM_USIM_TYPE_PERIODIC_UPDATE = 0x0E
} update_attach_type_en;

typedef enum {
    NETWORK_REJ_CAUSE_IMSI_UNKNOWN_IN_HSS                              = 2,
    NETWORK_REJ_CAUSE_ILLEGAL_UE                                       = 3,
    NETWORK_REJ_CAUSE_IMEI_NOT_ACCEPTED                                = 5,
    NETWORK_REJ_CAUSE_ILLEGAL_ME                                       = 6,
    NETWORK_REJ_CAUSE_EPS_SERVICES_NOT_ALLOWED                         = 7,
    NETWORK_REJ_CAUSE_EPS_AND_NON_EPS_SERVICES_NOT_ALLOWED             = 8,
    NETWORK_REJ_CAUSE_UE_ID_NOT_DERIVED_BY_NETWORK                     = 9,
    NETWORK_REJ_CAUSE_IMPLICITLY_DETACHED                              = 10,
    NETWORK_REJ_CAUSE_PLMN_NOT_ALLOWED                                 = 11,
    NETWORK_REJ_CAUSE_TRACKING_AREA_NOT_ALLOWED                        = 12,
    NETWORK_REJ_CAUSE_ROAMING_NOT_ALLOWED_IN_THIS_TAI                  = 13,
    NETWORK_REJ_CAUSE_EPS_SERVICES_NOT_ALLOWED_IN_THIS_PLMN            = 14,
    NETWORK_REJ_CAUSE_NO_SUITABLE_CELLS_IN_TAI                         = 15,
    NETWORK_REJ_CAUSE_MSC_TEMPORARILY_NOT_ACCEPTABLE                   = 16,
    NETWORK_REJ_CAUSE_NETWORK_FAILURE                                  = 17,
    NETWORK_REJ_CAUSE_CS_DOMAIN_NOT_AVAILABLE                          = 18,
    NETWORK_REJ_CAUSE_ESM_FAILURE                                      = 19,
    NETWORK_REJ_CAUSE_MAC_FAILURE                                      = 20,
    NETWORK_REJ_CAUSE_SYNC_FAILURE                                     = 21,
    NETWORK_REJ_CAUSE_CONGESTION                                       = 22,
    NETWORK_REJ_CAUSE_UE_SECURITY_CAPABILITIES_MISMATCH                = 23,
    NETWORK_REJ_CAUSE_UE_SECURITY_MODE_REJECTED_UNSPECIFIED            = 24,
    NETWORK_REJ_CAUSE_NOT_AUTHORISED_FOR_THIS_CSG                      = 25,
    NETWORK_REJ_CAUSE_NON_EPS_AUTH_UNACCEPTABLE                        = 26,
    NETWORK_REJ_CAUSE_REQUESTED_SERVICE_NOT_AUTHORISED_IN_THIS_PLMN    = 35,
    NETWORK_REJ_CAUSE_CS_SERVICES_TEMPORARILY_NOT_AVAILABLE            = 39,
    NETWORK_REJ_CAUSE_NO_EPS_BEARER_CONTEXT_ACTIVATED                  = 40,
    NETWORK_REJ_CAUSE_SEVERE_NETWORK_FAILURE                           = 42,
    NETWORK_REJ_CAUSE_SEMANTICALLY_INCORRECT_MSG                       = 95,
    NETWORK_REJ_CAUSE_INVALID_MANDATORY_INFORMATION                    = 96,
    NETWORK_REJ_CAUSE_MSG_TYPE_NON_EXISTENT_OR_NOT_IMPLEMENTED         = 97,
    NETWORK_REJ_CAUSE_MSG_TYPE_NOT_COMPATIBLE_WITH_PROTOCOL_STATE      = 98,
    NETWORK_REJ_CAUSE_IE_TYPE_NON_EXISTENT_OR_NOT_IMPLEMENTED          = 99,
    NETWORK_REJ_CAUSE_CONDITIONAL_IE_ERROR                             = 100,
    NETWORK_REJ_CAUSE_MSG_NOT_COMPATIBLE_WITH_PROTOCOL_STATE           = 101,
    NETWORK_REJ_CAUSE_PROTOCOL_ERROR_UNSPECIFIED                       = 111,

    NETWORK_REJ_CAUSE_CP_DATA_BACKOFF                                  = 254,
    NETWORK_REJ_CAUSE_UNKNOWN                                          = 255,
} network_rej_cause;

typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */

    uint8_t            type;
    uint16_t           len;
    uint8_t            data[USIM_MAX_SIM_PAC_LEN_RE];
} usim_pac_ind_t;

typedef struct {
    stack_message_header_t     header; /*!< Header of the primitive */
    /*----------------------- USIM Info -------------------------*/
    bool                    card_present; /*!< If card is present */
    bool                    isim_real_flag;
    uint8_t                 admin_data[USIM_ADMIN_LEN]; /*!< EFAD Field in 31.102 */

    /*----------------------- Location, ID  Info ------------------*/
    usim_file_imsi            imsi;            /*!< EFIMSI */
    usim_eps_loci_t            eps_loci;        /*!< EFEPSLOCI */

    /*----------------------- EPS Security Keys  ------------------*/
    usim_eps_nas_security_ctx   eps_nas_security_context;   /*!< EFEPSNSC */

    /*----------------------- PLMN LIST Info --------------------*/
    usim_ehplmn_list_info      ehplmn_list;    /*!< EHPLMN list  */
    usim_fplmn_list_info       fplmn_list;     /*!< EFFPLMN */

    /*----------------------- ACCESS CLASS -------------------*/
    uint8_t                 access_class[USIM_ACC_LEN]; /*!< EFACC */

    /*--------------- Last RPLMN Selection Indication --------------*/
    /** Indicates whether UE can go for HPLMN if Rplmn is not available */
    uint8_t                  last_rplmn_selection_indication;

    uint8_t                  hpplmn_timer_value; /*!< EFHPPLMN  为USIM_HPPLMN_TIMER_INVAILD 表示 无效 */
    usim_oplmn_list_info           oplmn_list;  /*!< EFOPLMNwACT */
    usim_uplmn_list_info           uplmn_list;  /*!< EFPLMNwAcT */
    usim_hplmn_list_info           hplmn_list;  /*!< EFHPLMNwAcT */
    usim_nasconfig_params_info     nas_config;  /*!< EF NASCONFIG */
    usim_acl_info                  apn_control_list;  /*!< EFACL */
    usim_earfcn_list_info          earfcn_list;  /*!< EF EARFCNLIST */
    uint8_t                        impi[USIM_MAX_IMPI_LEN];        /* EF-IMPI */
    uint8_t                        impu[USIM_MAX_IMPU_LEN];        /* EF-IMPU */
    uint8_t                        domain[USIM_MAX_DOMAIN_LEN];    /* RF-DOMAIN */
#ifdef SUPPORT_VOLTE_IMSA
    imsa_usim_emergency_num_list   ecc_num_list;    /* 紧急呼号码列表 */
#endif
} usim_part1_data_cnf_t;

typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
} usim_part1_data_req_t;

typedef usim_part1_data_cnf_t usim_part1_data_update_ind_t;

typedef struct {
    uint8_t       default_cid; /*!< Default CID established */
    uint8_t       ebi;         /*!< EPS Bearer Id */
    nas_apn       *apn_info;   /*!< Pointer to APN Parameters */
    esm_pdn_addr    pdp_address; /*!< Dynamic IP Address, assigned */
    esm_eqos       eqos;        /*!< EQOS Parameters */
} smch_def_params;

/**
 * @description: USIM_EMM_NETWORK_REJECT_IND
 * @dir: EMM--->USIM
 */
typedef struct {
    stack_message_header_t      header; /*!< Header of the primitive */

    update_attach_type_en       proc_type;
    network_rej_cause          rej_cause;
    uint8_t                  tai[SIM_TAI_LEN];
    bool                     ext_rej_cause_true;
    uint8_t                  ext_rej_cause;
} usim_emm_network_reject_ind_t;

/**
 * @description: USIM_AUTNENTICATION_REQ
 * @dir: EMM--->USIM
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */

    usim_u8_auth_data_stru      rand; // 网络侧下发的随机码 TS 24.008 10.5.3.1.1
    usim_u8_auth_data_stru      autn; // 网络侧下发的鉴权令牌 TS 24.008 10.5.3.1.1
} usim_authentication_req_t;

/**
 * @description: USIM_AUTHENTICATION_CNF
 * @dir: USIM--->EMM
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */

    usim_auth_ret_enum       auth_ret;
    usim_auth_info_stru      autn_info;
    usim_u8_auth_data_stru   rand;  /* 用于和auth req消息对应 */
} usim_authentication_cnf_t;

/**
 * @description: USIM_CARD_STATUS_IND
 * @dir: USIM--->MMC
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */

    usim_card_status_enum    card_status;
} usim_card_status_ind_t;


/**
 * @description: USIM_RPM_INFO_IND_RE
 * @dir: USIM--->EMM
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    bool                uicc_changed;
    rpm_information          rpm_data;             /*!< RPM information */
} usim_rpm_info_ind_t;

/**
 * @description: USIM_ENTER_PSM_STATE_NTF 通知USIM进入PSM接口
 * @dir: EMM--->USIM
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    bool               active_timer_triger; // 是否因为定时器超时进入PSM true表示标准的psm进入
} usim_enter_psm_state_ntf_t;

/**
 * @description: USIM_EXIT_PSM_STATE_NTF 空消息 EMM通知USIM退出PSM
 * @dir: USIM--->EMM
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
} usim_exit_psm_state_ntf_t;

/**
 * @description: USIM_CHECK_PRESENCE_NTF 空消息 EMM通知USIM进入，退出连接态
 * @dir: USIM--->EMM
 */
typedef struct {
    stack_message_header_t   header;
    bool   is_connected;
} usim_check_presence_ntf_t;

/**
 * @description:  USIM_ACTIVE_CARD_REQ 空消息 初始化激活USIM
 * @dir: AT--->USIM
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
} usim_active_card_req_t;

/**
 * @description:  USIM_ACTIVE_CARD_CNF 空消息 初始化激活USIM结果回复
 * @dir: USIM--->AT
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */

    usim_active_result       act_ret;
} usim_active_card_cnf_t;

/**
 * @description:  USIM_DEACTIVE_CARD_REQ 空消息 去激活USIM
 * @dir: AT--->USIM
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
} usim_deactive_card_req_t;

/**
 * @description:  USIM_DEACTIVE_CARD_CNF 空消息 去激活USIM回复
 * @dir: AT--->USIM
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
} usim_deactive_card_cnf_t;

/**
 * @description:  USIM_CLEAR_FPLMN_IND 测试命令，清除fplmn列表
 * @dir: AT--->USIM
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
} usim_clear_fplmn_ind_t;

typedef struct {
    stack_message_header_t   header;

    uint8_t  exempt_home;
    uint8_t  exempt_roaming;
} usim_psdo_settings_ind_t;

/**
 * @description:  USIM_CPIN_CHECK_PRESENCE_REQ 空消息 执行CPIN查询卡在位情况
 * @dir: AT--->USIM
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
} usim_cpin_check_presence_req_t;

/**
 * @description:  USIM_CPIN_CHECK_PRESENCE_CNF 空消息 查询结束
 * @dir: USIM--->AT
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
} usim_cpin_check_presence_cnf_t;

/**
 * @description: USIM_STEERING_ROAMING_IND
 * @dir: USIM--->MMC
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */

    usim_oplmn_list_info     plmn_info;
} usim_steering_roaming_ind_t;

/**
 * @description: USIM_REGISTER_STATUS_NTF
 * @dir: ESM/EMM--->USIM
 */
typedef struct {
    stack_message_header_t    header; /*!< Header of the primitive */

    net_reg_status           reg_status;   /*!< Result of EMM Registration */
    data_conn_status         conn_status;  /*!< related PDN connection status */
} usim_register_status_ntf_t;

/**
 * @description: USIM_MSISDN_INFO_IND
 * @dir: ESM--->USIM
 */
typedef struct {
    stack_message_header_t    header; /*!< Header of the primitive */

    esm_msisdn_t              msisdn;
} usim_msisdn_info_ind_t;

/**
 * @description: USIM_EMM_AVAILABILITY_IND
 * @dir: EMM--->USIM
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */

    location_status       loc_status;
    bool                 conn_status_idle;
    bool                 plmn_ehplmn;
    uint8_t              loc_info[USIM_LOCATION_INFO_LEN];
} usim_emm_availability_ind_t;

/**
 * @description: USIM_STK_REFRESH_IND 空消息
 * @dir: USIM--->AT
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
} usim_stk_refresh_ind_t;

/**
 * @description: USIM_PIN_HANDLE_REQ
 * @dir: AT--->USIM
 */
typedef struct {
    // stack_message_header   header; /*!< Header of the primitive */
    stack_message_header_t   header;
    usim_pin_command         cmd_type;
    usim_pin_type            pin_type;
    uint8_t                  pin1_len;
    uint8_t                  pin1[MAX_PIN_LEN];

    uint8_t                  pin2_len;
    uint8_t                  pin2[MAX_PIN_LEN];
} usim_pin_handle_req_t;

/**
 * @description: USIM_PIN_VERIFY_IND
 * @dir: USIM--->AT
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    usim_pin_verify_cause    pin_verify_cause;
} usim_pin_verify_ind_t;

/**
 * @description: USIM_CHECK_STATUS_IND
 * @dir: USIM--->AT
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    bool            is_check_prensence;
    bool            power_on;
    bool            switch_card;
} usim_check_status_ind_t;

/**
 * @description: USIM_CARD_INSERT_IND
 * @dir: USIM--->NAS
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    bool card_present;
} usim_card_insert_ind_t;

/**
 * @description: USIM_PIN_HANDLE_CNF
 * @dir: USIM--->AT
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    usim_pin_type            pin_type;
    usim_pin_verify_status    pin_result;
    uint8_t                pin_remain_times;
    uint8_t                puk_remain_times;
    bool                   need_cfun_rpt;
} usim_pin_handle_cnf_t;

/**
 * @description: USIM_AT_CMD_SIM_STATE_IND
 * @dir: USIM--->AT
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    usim_nsimsrp_type        sim_state_type;
} usim_at_cmd_sim_state_ind_t;

/**
 * @description: USIM_UICC_STATUS_CONTROL_REQ
 * @dir: AT--->USIM
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    uint8_t                  status;
} usim_uicc_status_control_req_t;

/**
 * @description: USIM_UICC_STATUS_CONTROL_CNF
 * @dir: USIM--->AT
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */

    soc_ret                  ret;
} usim_uicc_status_control_cnf_t;

/**
 * @description: USIM_CLOSE_CHANEL_REQ
 * @dir: AT--->USIM
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    uint8_t                  channel_num;
} usim_close_chanel_req_t;

/**
 * @description: USIM_OPEN_CHANEL_REQ
 * @dir: AT--->USIM
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */
    uint16_t                 app_id_length;
    uint8_t                  *app_id;
} usim_open_chanel_req_t;

/**
 * @description: USIM_OPEN_CHANEL_CNF
 * @dir: USIM--->AT
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */

    uint8_t             channel_num;
    soc_ret             ret;
    uint16_t            rsp_len;
    uint8_t             rsp[USIM_APDU_SUPPORT_MAX_RSP_LEN + USIM_APDU_SW_LEN];
} usim_open_chanel_cnf_t;

/**
 * @description: USIM_CLOSE_CHANEL_CNF
 * @dir: USIM--->AT
 */
typedef struct {
    stack_message_header_t   header; /*!< Header of the primitive */

    soc_ret         ret;
} usim_close_chanel_cnf_t;

typedef struct {
    stack_message_header_t      header; /*!< Header of the primitive */
    usim_data_id_type_enum      usim_data_id; /* 更新的usim 卡文件id */
    usim_file_data              usim_file_info;
} usim_update_file_req_t;

/**
 * @description: USIM_EDRX_PSM_INFO_NTF EMM上报USIM eDrx和PSM配置参数
 * @dir: EMM--->USIM
 */
typedef struct {
    stack_message_header_t      header; /*!< Header of the primitive */
    bool                   edrx_enabled; /* UE eDRX 能力开关 */
    bool                   edrx_info_valid; /* eDRX配置有效标记 */
} usim_edrx_psm_info_ntf_t;

typedef union {
    stack_message_header_t               header;
    usim_emm_availability_ind_t          usim_emm_availability_ind_msg;
    usim_register_status_ntf_t           usim_register_status_ntf_msg;
} usim_rcv_msg_queue;

typedef enum {
    USIM_BASE_APDU = 0,
    USIM_BASE_APDU_CMD_API,
    USIM_BASE_APDU_COMMON,
    USIM_BASE_GLOBAL,
    USIM_FILE_PROC,
    USIM_LOGICAL_CHANNEL_PROC,
    USIM_MAIN_PROC,
    USIM_PIN_HANDLE,
    USIM_TASK_PROC,
    USIM_TIMER_PROC,
    USIM_STK_CMD_CODEC_COMM,
    USIM_STK_HANDLE,
    USIM_PRO_HANDLE,
} usim_debug_type;

typedef enum {
    USIM_TIMER_START = 0,
    USIM_TIMER_STOP,
} usim_dbg_action_enum;

typedef struct {
    stack_message_header_t      header;
    usim_dbg_action_enum        action;
    usim_message_ids            prim_id;
    secnds                      duration;
} usim_dbg_timer_t;

typedef struct {
    stack_message_header_t      header; /*!< Default message header, containing src, destination, length etc */
    usim_debug_type               type;
    uint32_t                      line_no;
    uint32_t                      info1;
    uint32_t                      info2;
    uint32_t                      info3;
    uint32_t                      info4;
} usim_log_dbg_t;

typedef enum {
    EFSMS_READ,
    EFSMS_WRITE,
    EFSMS_DELETE,
    EFSMS_MT_SAVE,
    EFSMS_UPD_STATUS,
    EFSMS_BUTT,
} efsms_request_type_enum;

/* save efsms req */
typedef struct {
    stack_message_header_t     header;
    efsms_request_type_enum    request_type;
    uint8_t                    sms_index;
    uint8_t                    efsms_status;
    uint16_t                   data_len;
    uint8_t                    data[USIM_SMS_PDU_MAX_LEN];
} usim_efsms_data_req_t;

/* save efsms cnf */
typedef struct {
    stack_message_header_t     header;
    efsms_request_type_enum    request_type;
    usim_sw_and_ret_check_enum ret;
    uint8_t                    sms_index;
    uint8_t                    efsms_status;
    uint16_t                   data_len;
    uint8_t                    data[USIM_SMS_PDU_MAX_LEN];
} usim_efsms_data_cnf_t;

typedef struct {
    stack_message_header_t     header;
    uint8_t                    begin_index;
    bool                       end_flag;
    void                       *callback;
} usim_inquire_sms_capacity_req_t;

typedef struct {
    stack_message_header_t     header;
    uint8_t                    begin_index;
    usim_sw_and_ret_check_enum ret;
} usim_inquire_sms_capacity_cnf_t;

typedef struct {
    stack_message_header_t      header; /*!< Header of the primitive */
    soc_sim_access_param *cmd;      /* 下发的命令 */
    soc_sim_access_param *response; /* 卡响应结果 */
} usim_recv_at_apdu_req_t;

typedef struct {
    stack_message_header_t      header; /*!< Header of the primitive */
    soc_sim_access_param *response;
    uint8_t                     channel_id;
} usim_recv_at_apdu_cnf_t;

typedef struct {
    stack_message_header_t      header; /*!< Header of the primitive */
    soc_crsm_command *cmd; /* 要发送的apdu消息 */
    soc_sim_access_param *response; /* 卡响应结果 */
} usim_recv_at_crsm_req_t;

typedef struct {
    stack_message_header_t      header; /*!< Header of the primitive */
    soc_sim_access_param *response; /* 卡响应结果 */
} usim_recv_at_crsm_cnf_t;

typedef struct {
    stack_message_header_t      header; /*!< Header of the primitive */
    uicc_return_code ret_val;
    usim_sw_and_ret_check_enum sim_ret_val;
    uint8_t *iccid; /* 返回的iccid信息 */
} usim_recv_at_iccid_cnf_t;

typedef struct {
    stack_message_header_t     header;
} usim_reset_update_file_ntf_t;

void usim_log_warning4_helper(usim_debug_type type, uint32_t line_no, uint32_t info1, uint32_t info2,
    uint32_t info3, uint32_t info4);
void usim_log_timer_info(usim_dbg_action_enum action, usim_message_ids prim_id, secnds timer_duration);

#ifdef NAS_DEBUG_LOG
#define usim_log_warning0(type)                             usim_log_warning4_helper((usim_debug_type)(type), \
    __LINE__, 0, 0, 0, 0)
#define usim_log_warning1(type, info1)                      usim_log_warning4_helper((usim_debug_type)(type), \
    __LINE__, (uint32_t)(info1), 0, 0, 0)
#define usim_log_warning2(type, info1, info2)               usim_log_warning4_helper((usim_debug_type)(type), \
    __LINE__, (uint32_t)(info1), (uint32_t)(info2), 0, 0)
#define usim_log_warning3(type, info1, info2, info3)        usim_log_warning4_helper((usim_debug_type)(type), \
    __LINE__, (uint32_t)(info1), (uint32_t)(info2), (uint32_t)(info3), 0)
#define usim_log_warning4(type, info1, info2, info3, info4) usim_log_warning4_helper((usim_debug_type)(type), \
    __LINE__, (uint32_t)(info1), (uint32_t)(info2), (uint32_t)(info3), (uint32_t)(info4))
#else
#define usim_log_warning0(type)                             unused(type)
#define usim_log_warning1(type, info1)                      do { \
        unused(type); \
        unused(info1); \
    } while (0)
#define usim_log_warning2(type, info1, info2)               do { \
        unused(type); \
        unused(info1); \
        unused(info2); \
    } while (0)
#define usim_log_warning3(type, info1, info2, info3)        do { \
        unused(type); \
        unused(info1); \
        unused(info2); \
        unused(info3); \
    } while (0)
#define usim_log_warning4(type, info1, info2, info3, info4) do { \
        unused(type); \
        unused(info1); \
        unused(info2); \
        unused(info3); \
        unused(info4); \
    } while (0)
#endif

#define usim_new_init_stack_msg(wrapper, name, type, id, source, destination) \
    stack_message_wrapper_t * (wrapper) = \
        new_init_stack_msg_helper(id, source, destination, sizeof(type) - sizeof(stack_message_header_t)); \
    type *(name) = (type *)&(wrapper)->msg; \
    unused(name)

#define usim_new_init_stack_msg_explicit_size(wrapper, name, type, id, source, destination, message_size) \
    stack_message_wrapper_t * (wrapper) = new_init_stack_msg_helper(id, source, destination, message_size); \
    type * (name) = (type*) &(wrapper)->msg; \
    unused(name)

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif