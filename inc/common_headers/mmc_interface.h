/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_MMC_INTERFACE_H
#define HI2131_L3_NAS_MMC_INTERFACE_H
/*****************************************************************************
  1 其他头文件包含
*****************************************************************************/
#include "app_nas_comm.h"

#include "common_types.h"
#include "nas_debug.h"
/*****************************************************************************
  2 宏定义
*****************************************************************************/
#define MMC_LMM_MAX_EQUPLMN_NUM         (8)
#define MMC_MAX_PLMN_NUM_IN_SELECTION_LIST    (20)    /* 搜网列表PLMN个数 */

#define MMC_PLMN_SELECTION_MODE_AUTO          0x00
#define MMC_PLMN_SELECTION_MODE_MANUAL        0x01
#define MMC_PLMN_SELECTION_MODE_MASK          0x0F
/*****************************************************************************
  3 枚举定义
*****************************************************************************/

/*****************************************************************************
 枚举名: mmc_lmm_result_id_enum
*****************************************************************************/
typedef enum {
    MMC_LMM_SUCC,
    MMC_LMM_FAIL,
    MMC_LMM_ERR_ID_BUTT
} mmc_lmm_result_id;

/*****************************************************************************
 枚举名    : mmc_lmm_mt_detach_type_enum
 枚举说明  : 网侧触发的DETACH TYPE
*****************************************************************************/
enum {
    MMC_LMM_MT_DET_NONE                             = 0,
    MMC_LMM_MT_DET_REATTACH_REQUIRED                = 1,
    MMC_LMM_MT_DET_REATTACH_NOT_REQUIRED            = 2,
    MMC_LMM_MT_DET_IMSI                             = 3,

    MMC_LMM_MT_DETACH_TYPE_BUTT
};
typedef uint32_t mmc_lmm_mt_detach_type;

/*****************************************************************************
 枚举名    : mmc_lmm_detach_rslt_enum
 枚举说明  : DETACH的结果类型
*****************************************************************************/
typedef enum {
    MMC_LMM_DETACH_RSLT_SUCCESS = 0,
    MMC_LMM_DETACH_RSLT_FAILURE,
    MMC_LMM_DETACH_RSLT_AUTH_REJ,
    MMC_LMM_DETACH_RSLT_ACCESS_BAR,

    MMC_LMM_DETACH_RSLT_BUTT
} mmc_lmm_detach_rslt;

/*****************************************************************************
 枚举名    : mmc_lmm_detach_type_enum
 枚举说明  : 网侧触发的DETACH或本地DETACH
*****************************************************************************/
typedef enum {
    MMC_LMM_DETACH_LOCAL                            = 1,
    MMC_LMM_DETACH_MT                               = 2,

    MMC_LMM_DETACH_TYPE_BUTT
} mmc_lmm_detach_type;

/*****************************************************************************
 枚举名    : mmc_lmm_l_local_detach_type_enum
 枚举说明  : 本地DETACH类型
*****************************************************************************/
typedef enum {
    MMC_LMM_L_LOCAL_DETACH_WITH_REATTACH        = 0,
    MMC_LMM_L_LOCAL_DETACH_DETACHED             = 1,
    MMC_LMM_L_LOCAL_DETACH_AUTH_REJ             = 2,

    MMC_LMM_L_LOCAL_DETACH_TYPE_BUTT
} mmc_lmm_l_local_detach_type;

/*****************************************************************************
 枚举名    : mmc_lmm_service_rslt_enum
 枚举说明  : SERVICE的结果类型
*****************************************************************************/
typedef enum {
    MMC_LMM_SERVICE_RSLT_SUCCESS,
    MMC_LMM_SERVICE_RSLT_FAILURE,             /* 除网侧拒绝外的失败 */
    MMC_LMM_SERVICE_RSLT_ACCESS_BARED,        /* 接入被bar */
    MMC_LMM_SERVICE_RSLT_CN_REJ,              /* 网侧拒绝 */
    MMC_LMM_SERVICE_RSLT_AUTH_REJ,            /* 鉴权拒绝 */
    MMC_LMM_SERVICE_RSLT_TIMER_EXP,           /* 定时器超时，PS和CSFB都填这个 */
    MMC_LMM_SERVICE_RSLT_BUTT
} mmc_lmm_service_rslt;

typedef enum {
    NAS_MML_REG_NOT_REGISTERED_NOT_SEARCH,       /* 未注册未搜索 */
    NAS_MML_REG_REGISTERED_HOME_NETWORK,         /* 注册，注册在 HOME PLMN */
    NAS_MML_REG_NOT_REGISTERED_SEARCHING,        /* 未注册，正在搜索PLMN或者正在附着过程 */
    NAS_MML_REG_REGISTERED_DENIED,               /* 注册被拒绝，当前用户不可以启动注册，启动服务被禁止 */
    NAS_MML_REG_UNKNOWN,                         /* 其余情况 */
    NAS_MML_REG_REGISTERED_ROAM,                 /* 注册，注册在非 HOME PLMN */
    NAS_MML_REG_REGISTERED_EMER = 8,             /* 注册，attached for emergency bearer services only */
    NAS_MML_REG_NOT_INIT,                        /* 开机默认状态 */
} mmc_mml_reg_status;

typedef enum {
    FORBID_PLMN,
    FORBID_GPRS_PLMN,
    FORBID_PLMN_AND_GPRS_PLMN,
    EHPLMN,
    OPLMN,
    EPLMN,
    SEVERE_NETWORK_FAILURE_PLMN,
    FORBID_NBIOT_PLMN,
    FORBID_SMS_PLMN,
    TOP_PRIO_PLMN,
    SEC_PRIO_PLMN
} plmn_list_type;

typedef enum {
    MMC_CELL_STAT_NULL,                            /* 其余情况 */
    MMC_CELL_STAT_NOT_CAMPED_SEARCHING,            /* UE 正在搜网，但尚未发现合适的4G小区 */
    MMC_CELL_STAT_CAMPED_NOT_REGISTERED,           /* UE 驻留在小区中，但尚未在网络上注册 */
    MMC_CELL_STAT_REGISTERED_IDLE,                 /* UE 驻留在小区中并已在网络上注册，并且处于空闲模式 */
    MMC_CELL_STAT_REGISTERED_CONN,                 /* UE 驻留在小区中并已在网络上注册，并且已建立连接 */
} mmc_cell_sel_state;
/**
 * @brief Cell power  (RSRP) sent by RRC
 */
typedef int16_t signal_strength;

/* Max number of PLMNs AS can send to EMM (trade-off between real functionality and memory usage)
 * - Note RRC data type will need to be updated if this ever exceeds 32  */
#define AS_PLMN_LIST_SIZE           20

#define FORBIDDEN_PLMN_LIST_SIZE    10

/**
 * PLMN type codes.
 */
typedef enum {
    EMM_PLMN_TYPE_NONE = 0,  /*!< Indicates any other plmn.  */
    EMM_PLMN_TYPE_IS_EHPLMN, /*!< Indicates plmn is EHPLMN. */
    EMM_PLMN_TYPE_IS_OPLMN   /*!< Indicates plmn is OPLMN. */
} emm_plmn_type;

typedef enum {
    MMC_PLMN_TYPE_NULL,                      /* 重选场景下追加到搜网列表末尾的 rplmn */
    MMC_PLMN_TYPE_RPLMN,                     /* 该网络为RPLMN */
    MMC_PLMN_TYPE_OLD_SELECTED_PLMN,         /* 该网络为上一次选择的PLMN */
    MMC_PLMN_TYPE_USER_SPEC_PLMN,            /* 该网络为用户指定网络 */
    MMC_PLMN_TYPE_HPLMN,                     /* 该网络为Home或者EHome PLMN */
    MMC_PLMN_TYPE_UPLMN,                     /* 该网络为User Controlled PLMN */
    MMC_PLMN_TYPE_OPLMN,                     /* 该网络为Operator Controlled PLMN */
    MMC_PLMN_TYPE_EPLMN,                     /* 该网络为等效网络 */
    MMC_PLMN_TYPE_AVAIL_PLMN,                /* 该网络为其它可用网络 */
    MMC_PLMN_TYPE_FPLMN,                     /* 该网络为forbidden 网络 */
    MMC_PLMN_TYPE_TOP_PRIO_PLMN,             /* 该网络为用户配置的最高优先级网络 */
    MMC_PLMN_TYPE_SEC_PRIO_PLMN,             /* 该网络为用户配置的次高优先级网络 */
    MMC_PLMN_TYPE_BUTT
} mmc_plmn_type;

/*****************************************************************************
 枚举名    : NAS_MMC_NET_STATUS_ENUM
 枚举说明  : PLMNID状态取值定义
 1.日    期   : 2011年7月04日
   作    者   : CompanyName
   修改内容   : 新增
*****************************************************************************/
typedef enum {
    MMC_NET_STATUS_NOT_SEARCHED,           /* 未搜索，当前环境中是否存在该网络还不确定 */
    MMC_NET_STATUS_FAST_SEARCH,            /* 自动选择模式下开机首次搜网，可以进行两次搜索：快搜和深搜, 该状态为第一次快搜 */
#ifdef UE_TYPE_NB_IOT
    MMC_NET_STATUS_DEEP_SEARCH,            /* 自动选择模式下开机首次搜网，可以进行两次搜索：快搜和深搜, 该状态为第二次深搜 */
#endif
    MMC_NET_STATUS_SEARCHED_NOT_EXIST,     /* 已搜索，当前环境中不存在对应接入技术的网络 */
    MMC_NET_STATUS_SEARCHED_EXIST,         /* 已搜索，当前环境中存在对应接入技术的网络，但还未尝试驻留 */
    MMC_NET_STATUS_SEARCHED_REGISTERED,    /* 已搜索，对应接入技术的网络存在，并且已经尝试过注册 */
    MMC_NET_STATUS_BUTT
} mmc_net_status;

/*****************************************************************************
 枚举名    : mmc_net_quality
 枚举说明  : PLMNID质量取值定义
 1.日    期   : 2011年7月04日
   作    者   : CompanyName
   修改内容   : 新增
*****************************************************************************/
typedef enum {
    NAS_MMC_NET_QUALITY_UNKNOWN,                     /* 网络信号未知 */
    NAS_MMC_NET_HIGH_QUALITY,                        /* 网络信号为高质量 */
    NAS_MMC_NET_LOW_QUALITY,                         /* 网络信号为低质量 */
    NAS_MMC_NET_QUALITY_BUTT
} mmc_net_quality;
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
/* PLMN List Item */
typedef struct {
    uint16_t   list_size;        /* size of list */
    uint16_t   list_count;       /* current number of entries */
    osal_plmn_id *list;
} mmc_plmn_list;

/**
 * Extended PLMN Id info. including indication of the PLMN type.
 */
typedef struct {
    osal_plmn_id       plmn_id;       /*!< Array containing PLMN id. */
    emm_plmn_type o_h_plmn_type; /*!< whether specified PLMN is OPLMN or (E)HPLMN */
} extended_plmn_id;

/**
 * @brief  Shared Network Plmn List  eg. sent in SIB1
 */
#define MAX_SHARED_NETWORK_PLMN_LIST_LEN 6

typedef struct {
    uint16_t  num_plmns;     /*!<  How many PLMNs */
    osal_plmn_id plmn_list[MAX_SHARED_NETWORK_PLMN_LIST_LEN];        /*!< Max of PLMNs in shared network list */
    bool  att_w_o_pdn_conn[MAX_SHARED_NETWORK_PLMN_LIST_LEN];        /*!< Per PLMN Support for Attach Without PDN
                                                                          Connectivity. */
    bool  up_ciot_eps_opt_support[MAX_SHARED_NETWORK_PLMN_LIST_LEN]; /*!< Per PLMN Support for User Plane C-IoT EPS
                                                                          Optimisation.  */
} shared_network_plmn_list;

/**
 * @brief  Equivalent PLMN List Type
 *
 */
typedef struct {
    bool                high_prio_plmn_in_list;  /*!< True if any high priority plmn is installed in equiv_plmn_list */
    uint16_t            num_plmns;                           /*!< How many PLMNs */
    extended_plmn_id    plmn_list[EMM_EQUIV_PLMN_LIST_SIZE]; /*!< Max 16 */
} equivalent_plmn_list;

typedef struct {
    uint8_t         list_count;
    osal_plmn_id    list[FORBIDDEN_PLMN_LIST_SIZE];
} fplmn_list_t;

/**
 * @brief  PLMN ID with received power
 */
typedef struct {
    osal_plmn_id          plmn_id;
    signal_strength       sig_strength;
    bool             att_w_o_pdn_conn;
    bool             forbidden_tai;
} nas_plmn_id_with_info;

/**
 * @brief  List of PLMN returned by AS in several messages from RRC -> EMM
 */
typedef struct {
    uint16_t                        num_plmns;
    nas_plmn_id_with_info           plmn_list[AS_PLMN_LIST_SIZE];
} nas_plmn_list_with_info;

/*****************************************************************************
 结构名    : NAS_MMC_NET_QUALITY_STRU
 结构说明  : 记录网络支持对应接入技术标志、存在状态和信号质量
 1.日    期   : 2011年7月04日
   作    者   : CompanyName
   修改内容   : 新增
*****************************************************************************/
typedef struct {
    mmc_net_status net_status;                 /* 网络的存在状态 */
    mmc_net_quality quality;                   /* 网络的信号质量 */
    signal_strength lrscp;                     /* RSCP测量值 */
    uint8_t status_flags;
} mmc_plmn_rat_info;

/*****************************************************************************
 结构名    : NAS_MMC_SEARCH_PLMN_INFO_STRU
 结构说明  : 保存搜网列表结构体
 1.日    期   : 2011年7月04日
   作    者   : CompanyName
   修改内容   : 新增
*****************************************************************************/
typedef struct {
    mmc_plmn_type plmn_type;                /* 网络类型 */
    osal_plmn_id plmn_id;
    mmc_plmn_rat_info plmn_rat_info;        /* 此网络各接入技术的信息 */
} mmc_plmn_selection_plmn_info;
/*****************************************************************************
 结构名    : mmc_plmn_selection_list_info
 结构说明  : 保存选网状态机中选网列表信息
 1.日    期   : 2011年7月19日
   作    者   : CompanyName
   修改内容   : 新增
*****************************************************************************/
typedef struct {
    uint16_t search_plmn_num;                     /* 列表中保存的PLMN个数 */
    uint8_t  rsvd[2];
    mmc_plmn_selection_plmn_info plmn_selection_list[MMC_MAX_PLMN_NUM_IN_SELECTION_LIST]; /* 搜网列表 */
} mmc_plmn_selection_list_info;

typedef struct {
    osal_plmn_id    plmn_id;
    signal_strength sig_strength;
    uint8_t         status_flags;
    bool       processed;
} plmn_info_with_status;

typedef struct {
    uint16_t                        high_plmn_num;
    plmn_info_with_status           high_plmn_list[AS_PLMN_LIST_SIZE];
    uint16_t                        low_plmn_num;
    plmn_info_with_status           low_plmn_list[AS_PLMN_LIST_SIZE];
} mmc_intra_plmn_with_info;

typedef struct {
    stack_message_header_t      header;
    uint32_t                    log_code;
    uint32_t                    info1;
    uint32_t                    info2;
    uint32_t                    info3;
    uint32_t                    info4;
} mmc_log_dbg_t;

typedef struct {
    stack_message_header_t      header; /*!< Default message header, containing src, destination, length etc */

    mmc_plmn_selection_list_info plmn_select_list;
} nas_dbg_plmn_select_list_t;

typedef struct {
    uint8_t             psm_status;
    uint8_t             psm_enter_action;
    uint8_t             psm_exit_action;
    bool           as_deactivating_pover_save;
    bool           psm_enhance;
} mmc_psm_mng_t_report;

typedef struct {
    uint8_t                 sim_present_status;
    uint8_t                 ps_reg_status;
    mmc_psm_mng_t_report    psm_mng_info;
    bool               user_reselection_in_progress;
    bool               switch_off_pending;
    bool               force_power_off;
} mmc_mml_context_report;

typedef struct {
    uint8_t                    as_cell_camp_on;
    uint8_t                    selection_mode;
    bool                  is_first_search;
    bool                  is_stored_search;
    bool                  is_need_deep_search;
    bool                  out_of_service;
    bool                  is_need_abort_rsp;
    uint8_t                    select_plmn[PLMN_ID_LEN];
    uint8_t                    user_spec_plmn_id[PLMN_ID_LEN];
    uint8_t                    user_reselect_plmn_id[PLMN_ID_LEN];
    uint16_t                   plmn_search_time_out_count;
    uint16_t                   stored_search_max_count;
    uint16_t                   stored_search_count;
    uint8_t                    search_cause;
    uint16_t                   abort_cause;
    uint8_t                    coverage_state;
    mmc_intra_plmn_with_info     intra_plmn_list;               /* 保存搜网结果 */
    mmc_plmn_selection_list_info plmn_selection_list;           /* 保存选网列表 */
} mmc_plmn_search_report;

typedef struct {
    osal_plmn_id  plmn_id;
    bool          lte_supported;
    uint8_t       acc_tech[USIM_ACC_TECH_LEN];
} mmc_plmn_wact_info;

typedef struct {
    mmc_plmn_search_report  plmn_search_ctrl;
    uint8_t                 attach_pending;
    bool               attach_locked;
    uint8_t                 detach_pending;
    bool               plmn_search_in_progress;
    bool               bg_search_in_progress;
    bool               only_forbidden_plmns_found;
    bool               cell_available;
    uint32_t                search_period;
    bool               user_plmn_search_req_pending;
    bool               plmn_search_may_be_resumed;
} mmc_context_ctrl_info_report;

#ifdef NAS_DEBUG_LOG
extern void mmc_log_dbg_info(uint32_t log_code, uint32_t info1, uint32_t info2, uint32_t info3, uint32_t info4);
#define mmc_log_dbg1(log_code, info1) mmc_log_dbg_info(log_code, (uint32_t)(info1), 0, 0, 0)
#define mmc_log_dbg2(log_code, info1, info2) mmc_log_dbg_info(log_code, \
                    (uint32_t)(info1), (uint32_t)(info2), 0, 0)
#define mmc_log_dbg3(log_code, info1, info2, info3) mmc_log_dbg_info(log_code, \
                    (uint32_t)(info1), (uint32_t)(info2), (uint32_t)(info3), 0)
#define mmc_log_dbg4(log_code, info1, info2, info3, info4) mmc_log_dbg_info(log_code, \
                    (uint32_t)(info1), (uint32_t)(info2), (uint32_t)(info3), (uint32_t)(info4))
#else
#define mmc_log_dbg1(log_code, info1) do { \
    ext_unused((log_code)); \
    ext_unused((info1));   \
} while (0)
#define mmc_log_dbg2(log_code, info1, info2) do { \
    ext_unused((log_code)); \
    ext_unused((info1));   \
    ext_unused((info2));   \
} while (0)
#define mmc_log_dbg3(log_code, info1, info2, info3) do { \
    ext_unused((log_code)); \
    ext_unused((info1));   \
    ext_unused((info2));   \
    ext_unused((info3));   \
} while (0)
#define mmc_log_dbg4(log_code, info1, info2, info3, info4) do { \
    ext_unused((log_code)); \
    ext_unused((info1));   \
    ext_unused((info2));   \
    ext_unused((info3));   \
    ext_unused((info4));   \
} while (0)
#endif

void mmc_log_plmn_info(nas_dbg plmn_type, const osal_plmn_id plmn_id);
void mmc_log_plmnwact_info(nas_dbg plmn_type, const mmc_plmn_wact_info *plmn_id);
void mmc_log_plmn_list(const mmc_plmn_selection_list_info *plmn_select_list);

/*****************************************************************************
  8 UNION定义
*****************************************************************************/


/*****************************************************************************
  9 OTHERS定义
*****************************************************************************/


/*****************************************************************************
  10 函数声明
*****************************************************************************/
void mmc_init(void);
mmc_mml_reg_status mmc_get_ps_reg_status(void);
con_state_t mmc_get_con_state(void);
bool mmc_camped_plmn_is_roaming(void);
uint8_t mmc_get_plmn_selection_mode(void);
uint8_t mmc_get_plmn_selection_mode_flag(void);
void mmc_get_camped_on_plmn(osal_plmn_id camped_plmn);
bool mmc_convert_camped_on_plmn_to_str(char *str_buffer, uint32_t buffer_size);
uint16_t mmc_get_camped_on_tac(void);
uint32_t mmc_get_camped_on_cell_id(void);
mmc_cell_sel_state mmc_get_cell_select_state(void);
bool mmc_has_multi_manual_plmn_sel_candites(void);

uint16_t mmc_get_access_class(void);
usim_eps_loci_t* mmc_get_eps_loci(void);
nas_kv_usim_eps_nsc_t* mmc_get_eps_nas_sec_ctx(void);
usim_nas_config* mmc_get_nas_usim_config(void);
usim_acl_info* mmc_get_apn_control_list(void);
usim_earfcn_list_info* mmc_get_earfcn_list_info(void);
mmc_plmn_list* mmc_get_ehplmn_list_info(void);
emm_plmn_type mmc_get_o_h_plmn_type(const osal_plmn_id plmn_id);
bool mmc_is_selected_plmn_a_hplmn(void);
bool mmc_check_is_plmn_a_fplmn(const osal_plmn_id plmn);

bool mmc_find_in_equiv_plmn_list(const osal_plmn_id plmn_id);
bool mmc_find_plmn_in_spec_plmn_list(const osal_plmn_id plmn_id, plmn_list_type type);
extern bool mmc_get_switch_off_pending(void);
bool mmc_is_plmn_search_abort_needed(void);
bool mmc_get_plmn_selection_search_in_progress(void);
bool mmc_get_bg_h_plmn_search_in_progress(void);
bool mmc_get_plmn_search_in_progress(void);
bool mmc_plmn_search_needed(void);
bool mmc_is_cell_activity_in_progress(void);
bool mmc_get_t3245_update_needed(uint32_t *t3245_remainder);
bool mmc_get_nas_expt_data_config(void);
bool mmc_check_is_detached(void);
bool mmc_check_detach_requested(void);
uint8_t mmc_get_detach_pending(void);
#if (defined(ROBOT_TEST) && !defined(ROBOT_SINGLE)) || defined(IT_TEST)
void mmc_process_msg(stack_message_wrapper_t *wrapper);
#endif

#ifdef USE_DIAG
void get_mmc_report_stat(mmc_context_ctrl_info_report *mmc_context_report,
    mmc_mml_context_report *mmc_mml_ctx_report);
#endif

#endif /* end of HI2131_L3_NAS_MMC_INTERFACE_H */
