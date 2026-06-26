/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_MMC_MML_CTX_H
#define HI2131_L3_NAS_MMC_MML_CTX_H

/*****************************************************************************
  1 其他头文件包含
*****************************************************************************/

#include "nas_messages.h"
#include "app_nas_comm.h"
#include "mmc_interface.h"
#include "usim_messages.h"
#include "nas_config.h"

/*****************************************************************************
  2 宏定义
*****************************************************************************/
#define RRC_NAS_SYS_SUBMODE_BUTT (9)
/* 消息ID的无效值 */
#define NAS_MML_INVALID_INTERNAL_MSG_ID                 (0xFFFF)

#define NAS_MML_MAX_IMSI_LEN                            (8)                     /* 最大的IMSI的长度 */

/* EPLMN的最大个数 */
#define NAS_MML_MAX_EQUPLMN_NUM                         (8)                     /* 等效的PLMN的最大个数 */
#define NAS_MML_PS_UE_LTE_DEFAULT_DRX_LEN               (0)                     /* 默认初始值 */
/* 内存优化为512，原来为1600 */
#define NAS_MML_MAX_INTERNAL_MSG_LEN                    (512) // (700)
/* 内存优化为8，原来为36 */
#define NAS_MML_MAX_MSG_QUEUE_SIZE                      (4)   // (36)

#define NAS_MML_MAX_RAT_NUM                             (1)                     /* 当前支持的接入技术个数 */

#define NAS_MMC_MAX_STACK_DEPTH                         (2)                     /* 状态机栈的深度 */

#define NAS_MMC_MAX_MSG_QUEUE_NUM                       (2)                     /* 最大缓存的个数 */

#define NAS_MML_INVALID_MCC                             (0xffffffff)            /* MCC的无效值 */
#define NAS_MML_INVALID_MNC                             (0xffffffff)            /* MNC的无效值 */
#define NAS_MML_MAX_PS_BEARER_NUM                       (11)                    /* 最大PS承载个数 */
#define NAS_MML_MAX_EHPLMN_NUM                          (16)                    /* EHPLMN最大的个数 */

#define NAS_MML_SIM_FORMAT_PLMN_LEN                     (3)                     /* Sim卡格式的Plmn长度 */

#define NAS_MML_OCTET_LOW_FOUR_BITS                     (0x0f)                  /* 获取一个字节中的低4位 */
#define NAS_MML_OCTET_HIGH_FOUR_BITS                    (0xf0)                  /* 获取一个字节中的高4位 */
#define NAS_MML_OCTET_MOVE_TWO_BITS                     (0x02)                  /* 将一个字节移动2位 */
#define NAS_MML_OCTET_MOVE_FOUR_BITS                    (0x04)                  /* 将一个字节移动4位 */
#define NAS_MML_OCTET_MOVE_EIGHT_BITS                   (0x08)                  /* 将一个字节移动8位 */
#define NAS_MML_OCTET_MOVE_TWELVE_BITS                  (0x0C)                  /* 将一个字节移动8位 */
#define NAS_MML_OCTET_MOVE_SIXTEEN_BITS                 (0x10)                  /* 将一个字节移动16位 */
#define NAS_MAX_IMSI_LENGTH                              (9)

#define NAS_MML_UTRA_RSCP_UNVALID                       (-140)                  /* RSCP的无效值 */


#define NAS_MML_PLMN_INVALID                             (0xFF)                  /* 消息中无效的PLMN ID的值 */
#define NAS_MML_TAC_LOW_BYTE_INVALID                    (0xFF)
#define NAS_MML_TAC_HIGH_BYTE_INVALID                   (0xFE)
#define NAS_MML_IMSI_INVALID                            (0xFF)                  /* IMSI的无效值的宏定义 */
#define NAS_MML_MAX_PTMSI_SIGNATURE_LEN                 (3)                     /* 最大的PTMSI Signature的长度 */

#define NAS_MML_MAX_PS_REG_FAIL_CNT                     (5)                     /* PS连续注册失败的协议最大次数 */

#define NAS_MML_MAX_UE_NETWORK_CAPABILITY_LEN           (13)                    /* ue network capability的最大长度 */
#define NAS_MML_MAX_NETWORK_CAPABILITY_LEN              (9)                     /* network capability的最大长度 */

#define USIM_ADMIN_DATA_MNC_INDEX        3

#define NUM_MNC_DIGITS_2   2
#define NUM_MNC_DIGITS_3   3

#define SIM_IMSI_INDEX_0   0
#define SIM_IMSI_INDEX_1   1
#define SIM_IMSI_INDEX_2   2
#define SIM_IMSI_INDEX_3   3

#define MCC_NORTH_AMERICA_MIN     0x310
#define MCC_NORTH_AMERICA_MAX     0x316
#define MCC_INDIA_MIN             0x404
#define MCC_INDIA_MAX             0x406

#define GUTI_LEN                    11
#define USIM_EPS_LOCI_GUTI_INDEX    2
#define USIM_TAI_TAC_INDEX          3
#define TAC_DELETED_0   0xff
#define TAC_DELETED_1   0xfe

#define MMC_NB_DEFAULT_HPPLMN_SEARCH_PERIOD   72  /* in units of hours -> 72 Hours -22.011 or 23.122 */
#define MMC_MAX_HPPLMN_2_HOUR_PERIOD       40  /* up to this value the time is n x 2 hours -> 80 hours */
#define MMC_MAX_HPPLMN_SEARCH_PERIOD       80  /* For NB: then increments in steps of 4 hours,
                                                          max value from SIM -> 240 hours(10 days);
                                                  FOR LTE: increments in steps of 6 minutes,
                                                          max value from SIM -> 8 hours */
#define MMC_LTE_DEFAULT_HPPLMN_SEARCH_PERIOD   1  /* a default value of 60 minutes is used 23.122 */

#define MMC_HPPLMN_SEARCH_TIMER_DEFAULT_UNIT 60000
#define MMC_T3245_T3247_TIMER_DEFAULT_UNIT   60000
#define MMC_T3245_REMAINDER_MIN              30
/* 指定PLMN上报的共享PLMN最大数 */
#define MMC_LMM_MAX_SRCH_PLMN_NUM       (6)
#define USIM_ADMIN_DATA_OP_MODE_INDEX    0

#define MMC_CERATE_PLMN_LIST_LEN_10      10
#define INCREMENT_STEPS_4_HOURS          4    /* For NB: range from 84 hours to 240 hours with step of 4 hours */
#define INCREMENT_STEPS_6_MINUTES        6

#define MMC_SEVERE_NETWORK_FAILURE_PLMN_LIST_SIZE    8
#define MMC_FORBIDDEN_NBIOT_PLMN_LIST_SIZE           4
#define MMC_FORBIDDEN_SMS_PLMN_LIST_SIZE             5

#define INVALID_INDEX                    (0xFF)
/*****************************************************************************
  3 枚举定义
*****************************************************************************/
/*****************************************************************************
 枚举名    : nas_mml_sim_type
 枚举说明  : 当前SIM卡的类型,SIM卡或USIM卡
 1.日    期   : 2011年5月28日
   作    者   : CompanyName
   修改内容   : 新建
*****************************************************************************/
typedef enum {
    NAS_MML_SIM_TYPE_SIM,           /* SIM卡 */
    NAS_MML_SIM_TYPE_USIM,          /* USIM卡 */
    NAS_MML_SIM_TYPE_BUTT
} nas_mml_sim_type;

typedef enum {
    USIM_OP_MODE_NORMAL                 = 0x00,
    USIM_OP_MODE_NORMAL_SPECIFIC        = 0x01,
    USIM_OP_MODE_MAINTENANCE            = 0x02,
    USIM_OP_MODE_CELL_TEST              = 0x04,
    USIM_OP_MODE_TYPE_APPROVAL          = 0x80,
    USIM_OP_MODE_TYPE_APPROVAL_SPECIFIC = 0x81,
} usim_op_mode;

/*****************************************************************************
 枚举名    : mml_reg_fail_cause
 结构说明  : 注册原因值定义
*****************************************************************************/
enum mml_reg_fail_cause_enum {
    /* UE跟网侧交互，协议明确给出交互结果的原因值，扩展范围为[0,255], */
    NAS_MML_REG_FAIL_CAUSE_NULL                                     = 0,    /* NULL（无原因） */
    NAS_MML_REG_FAIL_CAUSE_IMSI_UNKNOWN_IN_HLR                      = 2,    /* IMSI unknown in HLR */
    NAS_MML_REG_FAIL_CAUSE_ILLEGAL_MS                               = 3,    /* Illegal MS */
    NAS_MML_REG_FAIL_CAUSE_IMSI_UNKNOWN_IN_VLR                      = 4,    /* IMSI unknown in VLR */
    NAS_MML_REG_FAIL_CAUSE_IMSI_NOT_ACCEPTED                        = 5,    /* IMSI not accepted */
    NAS_MML_REG_FAIL_CAUSE_ILLEGAL_ME                               = 6,    /* Illegal ME */
    NAS_MML_REG_FAIL_CAUSE_GPRS_SERV_NOT_ALLOW                      = 7,    /* GPRS services not allowed */
    NAS_MML_REG_FAIL_CAUSE_GPRS_SERV_AND_NON_GPRS_SERV_NOT_ALLOW    = 8,    /* GPRS services and non-GPRS */
                                                                            /* services not allowed */
    NAS_MML_REG_FAIL_CAUSE_MS_ID_NOT_DERIVED                        = 9,    /* MS identity cannot be derived */
                                                                            /* by the network */
    NAS_MML_REG_FAIL_CAUSE_IMPLICIT_DETACHED                        = 10,   /* Implicitly detached */
    NAS_MML_REG_FAIL_CAUSE_PLMN_NOT_ALLOW                           = 11,   /* PLMN not allowed */
    NAS_MML_REG_FAIL_CAUSE_LA_NOT_ALLOW                             = 12,   /* Location area not allowed */
    NAS_MML_REG_FAIL_CAUSE_ROAM_NOT_ALLOW                           = 13,   /* Roaming not allowed in */
                                                                            /* this location area */
    NAS_MML_REG_FAIL_CAUSE_GPRS_SERV_NOT_ALLOW_IN_PLMN              = 14,   /* GPRS services not allowed
                                                                                in this PLMN */
    NAS_MML_REG_FAIL_CAUSE_NO_SUITABL_CELL                          = 15,   /* No Suitable Cells In Location Area */
    NAS_MML_REG_FAIL_CAUSE_MSC_UNREACHABLE                          = 16,   /* MSC temporarily not reachable */
    NAS_MML_REG_FAIL_CAUSE_NETWORK_FAILURE                          = 17,   /* Network failure */

    NAS_MML_REG_FAIL_CAUSE_CS_DOMAIN_NOT_AVAILABLE                  = 18,   /* CS domain not available */
    NAS_MML_REG_FAIL_CAUSE_ESM_FAILURE                              = 19,   /* ESM failure */

    NAS_MML_REG_FAIL_CAUSE_MAC_FAILURE                              = 20,   /* MAC failure */
    NAS_MML_REG_FAIL_CAUSE_SYNCH_FAILURE                            = 21,   /* Synch failure */
    NAS_MML_REG_FAIL_CAUSE_PROCEDURE_CONGESTION                     = 22,   /* Congestion */
    NAS_MML_REG_FAIL_CAUSE_GSM_AUT_UNACCEPTABLE                     = 23,   /* GSM authentication unacceptable */
    NAS_MML_REG_FAIL_CAUSE_NOT_AUTHORIZED_FOR_THIS_CSG              = 25,   /* Not authorized for this CSG */
    NAS_MML_REG_FAIL_CAUSE_SERV_OPT_NOT_SUPPORT                     = 32,   /* Service option not supported */
    NAS_MML_REG_FAIL_CAUSE_REQ_SERV_OPT_NOT_SUBSCRIBE               = 33,   /* Requested service option
                                                                                not subscribed */
    NAS_MML_REG_FAIL_CAUSE_SERV_OPT_OUT_OF_ORDER                    = 34,   /* Service option temporarily
                                                                                 out of order */
    NAS_MML_REG_FAIL_CAUSE_REQ_SERV_OPT_NOT_AUTHORIZED_IN_PLMN      = 35,   /* Requested service option
                                                                                not authorized in this PLMN */
    NAS_MML_REG_FAIL_CAUSE_CALL_CANNOT_IDENTIFY                     = 38,   /* Call cannot be identified */
    NAS_MML_REG_FAIL_CAUSE_CS_DOMAIN_TEMP_NOT_AVAILABLE     = 39,   /* NAS_EMM_CAUSE_CS_DOMAIN_TEMP_NOT_AVAILABLE */
    NAS_MML_REG_FAIL_CAUSE_NO_PDP_CONTEXT_ACT                       = 40,   /* No PDP context activated */

    NAS_MML_REG_FAIL_CAUSE_SEVERE_NETWORK_FAILURE                   = 42,   /* severe network failure */

    NAS_MML_REG_FAIL_CAUSE_RETRY_UPON_ENTRY_CELL_MIN                = 48,   /* retry upon entry
                                                                                into a new cell (min) */
    NAS_MML_REG_FAIL_CAUSE_RETRY_UPON_ENTRY_CELL                    = 60,   /* retry upon entry
                                                                                into a new cell */
    NAS_MML_REG_FAIL_CAUSE_RETRY_UPON_ENTRY_CELL_MAX                = 63,   /* retry upon entry
                                                                                into a new cell (max) */
    NAS_MML_REG_FAIL_CAUSE_SEMANTICALLY_INCORRECT_MSG               = 95,   /* Semantically incorrect message */
    NAS_MML_REG_FAIL_CAUSE_INVALID_MANDATORY_INF                    = 96,   /* Invalid mandatory information */
    NAS_MML_REG_FAIL_CAUSE_MSG_NONEXIST_NOTIMPLEMENTE               = 97,   /* Message type non-existent or */
                                                                            /* not implemented */

    NAS_MML_REG_FAIL_CAUSE_MSG_TYPE_NOT_COMPATIBLE                  = 98,   /* Message type not compatible with the */
                                                                            /* protocol state */

    NAS_MML_REG_FAIL_CAUSE_IE_NONEXIST_NOTIMPLEMENTED               = 99,   /* Information element non-existent or */
                                                                            /* not implemented */
    NAS_MML_REG_FAIL_CAUSE_CONDITIONAL_IE_ERROR                     = 100,  /* Conditional IE error */
    NAS_MML_REG_FAIL_CAUSE_MSG_NOT_COMPATIBLE                       = 101,  /* Message not compatible with */
                                                                            /* protocol state */
    NAS_MML_REG_FAIL_CAUSE_PROTOCOL_ERROR                           = 111,  /* Protocol error, unspecified */

    NAS_MML_REG_FAIL_CAUSE_EXT_CAUSE_NOT_ALLOWED                    = 254,  /* NB-IoT/EUTRAN not allowed: R15 extended
                                                                             * cause sent with #15 Cause exists,
                                                                             * value is made-up
                                                                             */

    /* 网侧给出交互结果的原因值，扩展范围为[256,300], */
    NAS_MML_REG_FAIL_CAUSE_AUTH_REJ                                 = 256,  /* 鉴权被拒 */
    NAS_MML_REG_FAIL_CAUSE_COMB_REG_CS_FAIL_OTHER_CAUSE             = 258,  /* other cause expcept #2 #16,17 and #22 */

    /* UE尝试跟网侧进行交互失败的拒绝原因值，扩展范围为[301,400] */
    NAS_MML_REG_FAIL_CAUSE_TIMER_TIMEOUT                            = 301,  /* Timer timeout */
    NAS_MML_REG_FAIL_CAUSE_RR_CONN_EST_FAIL                         = 302,  /* RR connection establish failure */
    NAS_MML_REG_FAIL_CAUSE_RR_CONN_FAIL                             = 303,  /* RR connection failure */
    NAS_MML_REG_FAIL_CAUSE_RR_CONN_ABORT                            = 304,  /* RR connection abort */

    NAS_MML_REG_FAIL_CAUSE_RR_CONN_EST_FAIL_RANDOM_ACCESS_REJECT    = 305,  /* 建立失败原因值细化为随机接入失败 */

    /* UE未跟网侧进行交互失败的拒绝原因值，扩展范围为[401,500] */
    NAS_MML_REG_FAIL_CAUSE_OTHER_CAUSE                              = 401,  /* Other cause */
    NAS_MML_REG_FAIL_CAUSE_MS_CFG_DOMAIN_NOT_SUPPORT                = 402,  /* UE设置为当前域不支持 */
    NAS_MML_REG_FAIL_CAUSE_FORBIDDEN_PLMN                           = 403,  /* 以及当前域在Forbidden信息中 */
    NAS_MML_REG_FAIL_CAUSE_FORBIDDEN_LA_FOR_REG_PRVS_SVS            = 404,  /* 因被 #12 注册被拒 */
    NAS_MML_REG_FAIL_CAUSE_FORBIDDEN_LA_FOR_ROAM                    = 405,  /* 因被 #13，#15注册被拒 */
    NAS_MML_REG_FAIL_CAUSE_FORBIDDEN_PLMN_FOR_GPRS                  = 406,  /* 因被 #14 注册被拒 */
    NAS_MML_REG_FAIL_CAUSE_SEVERE_NETWORK_FAILURE_PLMN              = 407,  /* 因被 #42 注册被拒 */
    NAS_MML_REG_FAIL_CAUSE_FORBIDDEN_NBIOT_PLMN                     = 408,  /* 因被 #15 且携带extended cause注册被拒 */

    NAS_MML_REG_FAIL_CAUSE_SERVING_CELL_DOMAIN_NOT_SUPPORT          = 409,  /* 因网侧信息目前不支持该域 */
    NAS_MML_REG_FAIL_CAUSE_OTHER_CAUSE_REG_MAX_TIMES                = 410,

    NAS_MML_REG_FAIL_CAUSE_PS_ATTACH_NOT_ALLOW                      = 411,  /* ps注册标记不允许注册 */
    NAS_MML_REG_FAIL_CAUSE_MO_DETACH_FAILURE                        = 413,  /* 注册过程中用户发起detach，注册失败 */
    NAS_MML_REG_FAIL_CAUSE_MT_DETACH_FAILURE                        = 414,  /* 注册过程中收到网侧detach消息，注册失败 */

    NAS_MML_REG_FAIL_CAUSE_DELAY_CS_IN_TRANS_LAU                    = 416,  /* CS通信过程中延迟进行LAU */

    NAS_MML_REG_FAIL_CAUSE_ECALL_INACTIVE                           = 417,  /* 当前MM处于ecall inactive状态 */

    NAS_MML_REG_FAIL_CAUSE_T3212_RUNNING                            = 418,  /* 注册失败原因T3212定时器在运行 */

    NAS_MML_REG_FAIL_CAUSE_INTER_RAT_CHANGE_SUCC                    = 419,  /* 紧急呼CSFB到GU DELAY LAU时带的原因值 */

    NAS_MML_REG_FAIL_CAUSE_HO_WAIT_SYSINFO_TIMEOUT                  = 421,  /* HO流程接入层未上报系统消息 */

    /* UE未跟网侧进行交互成功的原因值 */
    NAS_MML_REG_FAIL_CAUSE_LOCAL_NULL                               = 500,  /* SUCC（无原因） */

    NAS_MML_REG_FAIL_CAUSE_BUTT
};
typedef uint16_t mml_reg_fail_cause;

/*****************************************************************************
 枚举名    : mml_init_ctx_type_enum
 结构说明  : 初始化MML CTX信息类型
 1.日    期   : 2011年7月14日
   作    者   : CompanyName
   修改内容   : 新增
*****************************************************************************/
typedef enum {
    NAS_MML_INIT_CTX_STARTUP                    = 0,
    NAS_MML_INIT_CTX_POWEROFF                   = 1,
    NAS_MML_INIT_CTX_BUTT
} mml_init_ctx_type;

typedef enum {
    MMC_NO_CON_REL_CAUSE = 0,
    MMC_PLMN_SELECTION_CON_REL_CAUSE,
    MMC_MANUAL_PLMN_SELECTION_CON_REL_CAUSE,
    MMC_FIND_ANOTHER_CELL_IN_SAME_PLMN_CON_REL_CAUSE,
    MMC_SEND_DEACTIVATE_REQ_CON_REL_ACTION,
#ifdef UE_TYPE_LTE
    MMC_ANYCELL_CON_REL_CAUSE,
#endif
    MMC_CON_REL_CAUSE_BUTT,
} mmc_con_rel_cause;

typedef enum {
    MMC_SELECTED_PLMN_ONLY,
    MMC_APPEND_HIGHEST_PRIORITY_EHPLMN,
    MMC_APPEND_HIGH_PRIO_PLMNS
} mmc_cell_sele_list_type;
/*****************************************************************************
  4 全局变量声明
*****************************************************************************/


/*****************************************************************************
  5 消息头定义
*****************************************************************************/


/*****************************************************************************
  6 消息定义
*****************************************************************************/


/*****************************************************************************
  7 STRUCT定义
*****************************************************************************/
/*****************************************************************************
 结构名    : nas_mml_sim_status_stru
 结构说明  : 保存SIM卡当前的卡状态
*****************************************************************************/
#ifdef UE_TYPE_LTE
typedef enum {
    USIM_DATA_NONE,
    USIM_DATA_PENDING,
    USIM_DATA_READING,
}usim_proc_state;
#endif

typedef struct {
    uint8_t                         sim_present_status;  /* SIM卡在位信息,EXT_TRUE:SIM卡在位,EXT_FALSE:SIM卡不在位 */
    uint8_t                         sim_ps_reg_status;    /* SIM卡PS域的注册结果导致的卡是否有效EXT_TRUE:PS域的卡有效,EXT_FALSE:PS域的卡无效 */
#ifdef UE_TYPE_LTE
    usim_proc_state                           sim_data_proc_state; /* 卡已经插入，等待读取数据 */
#endif
} nas_mml_sim_status_stru;

/*****************************************************************************
 结构名    : nas_mml_sim_ms_identity_stru
 结构说明  : 保存SIM中MS标识符，如IMSI,TMSI,Ptmsi等内容
  1.日    期   : 2011年6月27日
    作    者   : CompanyName
    修改内容   : 新建
*****************************************************************************/
typedef struct {
    uint8_t                         imsi[NAS_MML_MAX_IMSI_LEN];          /* imsi的内容 */
    uint16_t                        len;
} nas_mml_sim_ms_identity_stru;

/*****************************************************************************
 结构名    : nas_mml_camp_plmn_info_stru
 结构说明  : MMC当前驻留PLMN的信息
*****************************************************************************/
typedef struct {
    osal_plmn_id plmn_id;
    osal_plmn_id old_plmn_id;
    tracking_area_code tac;
    tracking_area_code old_tac;
    uint32_t cell_id;
    bool att_w_o_pdn_conn;
    bool ims_emergency_support;
    bool cell_change;
#ifdef FEATURE_SUPPORT_EDT
    bool cp_edt_supported;
    bool up_edt_supported;
#endif
} nas_mml_camp_plmn_info_stru;

/*****************************************************************************
 结构名    : nas_mml_conn_status_info_stru
 结构说明  : MML当前链接状态
*****************************************************************************/
typedef struct {
    bool                         eps_sig_conn_status;              /* EPS域信令连接是否存在,EXT_FALSE:不存在,EXT_TRUE:存在 */
    bool                         eps_service_conn_status;          /* EPS域业务连接是否存在,EXT_FALSE:不存在,EXT_TRUE:存在 */
    bool                         eps_reg_status;
    bool                         releasing_flag;
    mmc_con_rel_cause                 con_rel_cause;
} nas_mml_conn_status_info_stru;

/*****************************************************************************
 结构名    : nas_mml_ps_domain_info_stru
 结构说明  : MML当前PS域信息
 1.日    期   : 2011年6月28日
   作    者   : CompanyName
   修改内容   : 新建
*****************************************************************************/
typedef struct {
    mmc_mml_reg_status       ps_reg_status;                          /* PS域的注册结果 */
} nas_mml_ps_domain_info_stru;

typedef struct {
    /* 当前小区系统消息中包含的共享plmn id的个数 */
    uint8_t                     suit_plmn_num;
    uint8_t                     rsvd[3];

    /* 小区系统消息中包含的共享plmn id */
    osal_plmn_id                suit_plmn_list[MMC_LMM_MAX_SRCH_PLMN_NUM];
} mmc_mml_suit_plmn_list_info;

/*****************************************************************************
 结构名    : nas_mml_network_info_stru
 结构说明  : MML当前驻留网络信息
*****************************************************************************/
typedef struct {
    nas_mml_camp_plmn_info_stru         camp_plmn_info;                         /* 当前驻留PLMN信息 */
    nas_mml_conn_status_info_stru       conn_status;                           /* 当前连接存在状态 */
    nas_mml_ps_domain_info_stru         ps_domain_info;                         /* 当前PS域信息 */
    mmc_mml_suit_plmn_list_info         suit_plmn_list_info;                    /* 当前小区系统消息中包含的共享 plmn id信息 */
} nas_mml_network_info_stru;

typedef struct {
    plmn_search_kv_config      full_search_config;
    plmn_search_kv_config      stored_search_config;
    bool                  ue_support_reg_w_o_pdn;
    ms                    update_reg_stat_timer_len;
} mmc_mml_kv_cfg_info;

typedef enum {
    USIM_UPLMN_LIST_FILE                   = 0,
    USIM_OPLMN_LIST_FILE                   = 1,
    USIM_HPPLMN_LIST_FILE                  = 2,
} plmn_type_enum;

#define MAX_NUM_PLMNS_FROM_USIM_CARD      64
typedef struct {
    util_sll_item sll_item;
    uint8_t       index;
    bool          lte_supported;
    osal_plmn_id  plmn_id;
    uint8_t       acc_tech[USIM_ACC_TECH_LEN];
} mmc_sim_plmn_wact;

typedef struct {
    uint16_t      index;
    bool          lte_supported;
    osal_plmn_id  plmn_id;
    uint8_t       acc_tech[USIM_ACC_TECH_LEN];
} mmc_sim_plmn;

typedef struct {
    uint16_t       num;
    mmc_sim_plmn   *sim_plmn;
} mmc_sim_plmn_ext_t;

/*****************************************************************************
 枚举名    : nas_mml_sim_info_stru
 结构说明  : SIM卡信息,包括SIM卡状态,MS Identity,CS和PS域的安全参数以及SIM卡的PLMN信息
*****************************************************************************/
typedef struct {
    nas_mml_sim_status_stru             sim_status;                            /* SIM卡状态 */
    nas_mml_sim_ms_identity_stru        ms_identity;                           /* MS Identity信息 */
    uint8_t                             admin_data[SIM_ADMIN_LEN];
    uint16_t                            access_class;
    mm_ta_stru                          sim_tai;
    eps_update_status                   location_update_status;
    usim_eps_loci_t                     eps_loci;
    nas_kv_usim_eps_nsc_t               eps_nas_security_context;   /*!< EFEPSNSC */

    usim_earfcn_list_info               earfcn_list;  /*!< EF EARFCNLIST */

    usim_nas_config                     nas_config;
    usim_acl_info                       apn_control_list;  /*!< EFACL */

    osal_plmn_id                        imsi_hplmn;

    uint8_t                             last_rplmn_selection_indication;
#ifdef UE_TYPE_LTE
    plmn_type_enum                 selected_plmn_list_type;  /* AT+CPLS */
    util_sll                            usim_uplmn_list_wact;
    uint16_t                            max_uplmnwact_num;
#endif
    mmc_plmn_list                       user_top_prio_plmn_list;
    mmc_plmn_list                       user_sec_prio_plmn_list;
    mmc_plmn_list                       eplmn_list;
    mmc_plmn_list                       ehplmn_list;
    mmc_plmn_list                       uplmn_list;
    mmc_plmn_list                       oplmn_list;
    mmc_plmn_list                       fplmn_list;
    mmc_plmn_list                       temp_fplmn_list;
    mmc_plmn_list                       forbid_gprs_plmn_list;
    mmc_plmn_list                       severe_network_failure_plmn_list;
    mmc_plmn_list                       forbid_nbiot_plmn_list;
    mmc_plmn_list                       forbid_sms_plmn_list;
    uint8_t                             max_fplmn_num;
    ms                                  hpplmn_timer_length; /*!< EFHPPLMN */

    bool                           default_dcn_id_available;
    uint16_t                            default_dcn_id;
    mmc_sim_plmn_ext_t                  usim_oplmn;
}nas_mml_sim_info_stru;

typedef struct {
    psm_status_t       psm_status;
    enter_psm_cause_t  psm_enter_action;
    exit_psm_cause_t   psm_exit_action;
    bool          as_deactivating_pover_save;
    bool          psm_enhance;
} mmc_psm_mng_t;

/*****************************************************************************
 结构名    : NAS_MML_CTX_INFO_STRU
 结构说明  : MML_CTX信息
 1.日    期   : 2011年6月28日
   作    者   : CompanyName
   修改内容   : 新建
*****************************************************************************/
typedef struct {
    nas_mml_sim_info_stru               sim_info;                              /* SIM信息 */
    nas_mml_network_info_stru           network_info;                          /* 当前驻留的网络信息 */
    mmc_psm_mng_t                       psm_mng_info;
    uint8_t                             reject_cause;
    bool                           force_apply_protocol_proc;              /* 仅搜网优化下使用，是否rej直接按协议处理 */
    bool                           user_reselection_in_progress;           /* user request to attach again,
                                                                                    try to resel if not in hplmn */
    bool                           switch_off_pending;
    bool                           force_power_off;      /* If guard off timer expired and need to
                                                                  switch off immediately */
    mmc_mml_kv_cfg_info                 kv_cfg_info;
} mmc_mml_context;

/*****************************************************************************
  8 UNION定义
*****************************************************************************/


/*****************************************************************************
  9 OTHERS定义
*****************************************************************************/
extern nas_mml_sim_info_stru *mmc_mml_get_sim_info(void);

/* MMC SIM INFO */
#define mmc_get_user_top_prio_plmn_list()             (&((mmc_mml_get_sim_info())->user_top_prio_plmn_list))
#define mmc_get_user_sec_prio_plmn_list()             (&((mmc_mml_get_sim_info())->user_sec_prio_plmn_list))
#define mmc_get_eplmn_list()                          (&((mmc_mml_get_sim_info())->eplmn_list))
#define mmc_get_ehplmn_list()                         (&((mmc_mml_get_sim_info())->ehplmn_list))
#define mmc_get_uplmn_list()                          (&((mmc_mml_get_sim_info())->uplmn_list))
#define mmc_get_oplmn_list()                          (&((mmc_mml_get_sim_info())->oplmn_list))
#define mmc_get_fplmn_list()                          (&((mmc_mml_get_sim_info())->fplmn_list))
#define mmc_get_temp_fplmn_list()                     (&((mmc_mml_get_sim_info())->temp_fplmn_list))
#define mmc_get_forbid_gprs_plmn_list()               (&((mmc_mml_get_sim_info())->forbid_gprs_plmn_list))
#define mmc_get_severe_network_failure_plmn_list()    (&((mmc_mml_get_sim_info())->severe_network_failure_plmn_list))
#define mmc_get_forbid_nbiot_plmn_list()              (&((mmc_mml_get_sim_info())->forbid_nbiot_plmn_list))
#define mmc_get_forbid_sms_plmn_list()                (&((mmc_mml_get_sim_info())->forbid_sms_plmn_list))
#define mmc_get_fplmn_list_max_num()                  ((mmc_mml_get_sim_info())->max_fplmn_num)
#define mmc_set_fplmn_list_max_num(num)               ((mmc_mml_get_sim_info())->max_fplmn_num = (num))
#ifdef UE_TYPE_LTE
#define mmc_get_usim_uplmn_list()                     (&((mmc_mml_get_sim_info())->usim_uplmn_list_wact))
#define mmc_get_usim_uplmn_list_max_num()             ((mmc_mml_get_sim_info())->max_uplmnwact_num)
#define mmc_set_usim_uplmn_list_max_num(num)          ((mmc_mml_get_sim_info())->max_uplmnwact_num = (num))
#define mmc_get_usim_oplmn()                          (&((mmc_mml_get_sim_info())->usim_oplmn))
#endif
/*****************************************************************************
  10 函数声明
*****************************************************************************/
void mmc_init_all_plmn_info(void);
void mmc_save_t3245_remainders(void);
void mmc_get_plmn_search_config_from_kv(void);
void mmc_get_ue_capability_from_kv(void);
void mmc_get_update_reg_unknown_stat_timer_len_from_kv(void);
plmn_search_kv_config *mmc_get_full_search_config(void);
plmn_search_kv_config *mmc_get_stored_search_config(void);
/**-------------- PSM related API --------------*/
mmc_psm_mng_t *mmc_mml_get_psm_mng_info(void);
psm_status_t mmc_get_psm_status(void);
bool mmc_get_as_deactivating_power_save(void);
void mmc_set_psm_status(psm_status_t psm_status);
void mmc_set_as_deactivating_power_save(bool deactivating);
bool mmc_get_psm_active(void);
exit_psm_cause_t mmc_get_exit_psm_cause(void);
void mmc_set_exit_psm_cause(exit_psm_cause_t exit_cause);
void mmc_set_enter_psm_cause(enter_psm_cause_t enter_cause);
bool mmc_get_psm_enhance_config(void);
void mmc_set_psm_enhance_config(bool psm_enhance);
bool mmc_get_switch_off_pending(void);
void mmc_set_switch_off_pending(bool pend);
bool mmc_get_force_power_off(void);
void mmc_set_force_power_off(bool force_power_off);
uint8_t mmc_get_reject_cause(void);
void mmc_set_reject_cause(uint8_t cause);
bool mmc_get_apply_prot_proc(void);
void mmc_set_apply_prot_proc(bool force_apply_protocol_proc);
bool mmc_get_t3245_config(void);
bool mmc_get_reg_w_o_pdn_ue_support(void);

nas_mml_camp_plmn_info_stru* mmc_get_curr_camp_plmn_info(void);

mmc_mml_suit_plmn_list_info* mmc_mml_get_suit_plmn_list(void);

bool mmc_get_cell_change(void);
void mmc_set_cell_change(bool is_change);

void mmc_update_suit_plmn_list(const shared_network_plmn_list *list);

mmc_mml_context *mmc_get_mml_ctx_addr(void);

void nas_mml_init_ctx(
    mml_init_ctx_type     init_type,
    mmc_mml_context                    *pst_mml_ctx
);

void nas_mml_init_camp_rai(
    nas_mml_camp_plmn_info_stru         *camp_plmn_info
);
nas_mml_conn_status_info_stru *nas_mml_get_conn_status(void);

void nas_mml_set_sim_present_status(uint8_t sim_present_status);

void mmc_check_timers_when_recv_part1_data_cnf(void);
bool mmc_get_user_resel_in_progress(void);
void mmc_set_user_resel_in_progress(bool user_resel);

uint8_t mmc_get_last_rplmn_selection_indication(void);

void nas_mmc_set_sim_imsi(const uint8_t *pucPtmsi, uint16_t len);
uint16_t nas_mmc_get_sim_imsi_len(void);
uint8_t *mmc_get_sim_imsi(void);
void mmc_get_sim_hplmn(osal_plmn_id plmn_id);
void mmc_set_sim_hplmn(const osal_plmn_id plmn_id);
void mmc_derive_hplmn_from_imsi(const uint8_t *imsi, const uint8_t imsi_len, const uint8_t *admin_data,
    osal_plmn_id imsi_hplmn);

void mmc_set_tai_using_sim_input(uint8_t *tai_data);
void mmc_set_location_update_status(eps_update_status status);
void mmc_set_plmn_lists_from_part1_info(const usim_part1_data_cnf_t *part_1_data, bool is_cnf);
void mmc_set_nas_config_from_part1_info(const usim_nasconfig_params_info *part1_nas_config,
    usim_nas_config *nas_config, bool fast_first_hpplmn_configured_override);
void mmc_set_hpplmn_search_timer_length(uint8_t sim_length, uint8_t length_override,
    bool min_search_time_config, minuts min_search_time);
void mmc_set_dcn_from_part1_info(bool dcn_id_present, uint16_t dcn_id);

uint8_t nas_mml_get_sim_present_status(void);

uint8_t nas_mml_get_sim_ps_reg_status(void);

void mmc_create_eplmn_list(uint16_t list_count, const osal_plmn_id *list);
void mmc_clear_eplmn_list(void);
void mmc_remove_camped_on_plmn_from_forbid_plmn(void);
void mmc_remove_camped_on_plmn_from_forbid_gprs_plmn(void);
void mmc_write_eplmn_to_kv(void);

bool mmc_get_eps_sig_conn_status_flg(void);
void mmc_set_eps_sig_conn_status_flg(bool eps_sig_conn_status);

void mmc_set_con_state(bool eps_service_conn_status);

void nas_mml_set_sim_ps_reg_status(
    uint8_t                           sim_ps_reg_status
);

void nas_mml_set_ps_reg_status(mmc_mml_reg_status ps_reg_status);
mmc_mml_reg_status mmc_mml_get_ps_reg_status(void);

bool mmc_get_eps_reg_status(void);
void mmc_set_eps_reg_status(bool status);

bool mmc_get_releasing_flag(void);
void mmc_set_releasing_flag(bool releasing_flag);

mmc_con_rel_cause mmc_get_connect_release(void);
void mmc_set_connect_release(mmc_con_rel_cause cause);
uint16_t mmc_filter_invalid_plmn(uint16_t num_plmns, usim_plmn_wact_t *plmn_list, mmc_sim_plmn_ext_t *ext_plmn_list);
#ifdef UE_TYPE_LTE
uint8_t mmc_filter_invalid_plmn_in_wact_list(uint16_t plmn_num, usim_plmn_wact_t *plmn_list, util_sll *list);
#else
uint8_t mmc_filter_invalid_plmn_in_wact_list(uint16_t plmn_num, usim_plmn_wact_t *plmn_list);
#endif
void mmc_clear_plmn_list(mmc_plmn_list *plmn_list);
uint8_t mmc_create_plmn_list(mmc_plmn_list *plmn_list, uint16_t max_plmn_num);
void mmc_create_user_high_prio_plmn_list(void);
void mmc_clear_camped_on_plmn(void);

void mmc_add_to_forbidden_plmn_list(const osal_plmn_id plmn_id, bool is_update_usim);
void mmc_add_to_temp_plmn_list(const osal_plmn_id plmn_id);
void mmc_add_to_forbidden_gprs_plmn_list(const osal_plmn_id plmn_id);
void mmc_add_severe_network_failure_plmn_list(const osal_plmn_id plmn_id);
void mmc_add_forbidden_nbiot_plmn_list(const osal_plmn_id plmn_id);
void mmc_add_forbidden_sms_plmn_list(const osal_plmn_id plmn_id);
void mmc_clear_fplmn_list(bool nty_flag);
void mmc_clear_temp_fplmn_list(bool nty_flag);
void mmc_clear_forbid_gprs_plmn_list(void);
void mmc_clear_severe_network_failure_plmn_list(void);
void mmc_clear_forbid_nbiot_plmn_list(void);
void mmc_clear_usim_plmn_list_ext(mmc_sim_plmn_ext_t *ext_plmn_list);
#ifdef UE_TYPE_LTE
void mmc_clear_usim_plmn_list_wact(util_sll *plmn_list);
bool mmc_remove_plmn_in_plmn_list_wact(util_sll *plmn_list, uint8_t index, osal_plmn_id removed_plmn_id);
bool mmc_add_plmn_to_plmn_list_wact(util_sll *plmn_list, uint8_t index, mmc_sim_plmn_wact *plmn_wac,
    osal_plmn_id removed_plmn_id);
mmc_sim_plmn_wact *mmc_find_plmn_in_plmn_list_wact(util_sll *plmn_list, osal_plmn_id plmn_id);
void mmc_update_uplmn_list(void);
void mmc_remove_uplmn_list(osal_plmn_id plmn_id);
void mmc_replace_plmn_in_uplmn_list(osal_plmn_id old_plmn_id, osal_plmn_id new_plmn_id);
void mmc_plmn_wact_fill_cpol_cnf_msg(util_sll *plmn_list, uint8_t *msg);
usim_proc_state mmc_get_usim_data_proc_state(void);
void mmc_set_usim_data_proc_state(usim_proc_state state);
bool mmc_check_pending_usim_data_proc(void);
uint8_t mmc_get_free_index(util_sll *plmn_list);
#endif
#endif /* end of NasMmlCtx.h */
