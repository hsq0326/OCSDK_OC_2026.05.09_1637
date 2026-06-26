/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_MMC_MESSAGES_H
#define HI2131_L3_NAS_MMC_MESSAGES_H

/*****************************************************************************
  1 其他头文件包含
*****************************************************************************/
#include "mmc_mml_ctx.h"
#include "nas.h"

/*****************************************************************************
  2 宏定义
*****************************************************************************/

/*****************************************************************************
  3 枚举定义
*****************************************************************************/
typedef enum {
    /* NORMAL */
    MMC_BASE = msg_base(MMC) | msg_verbosity(NORMAL),
    MMC_INIT_REQ,
    MMC_INIT_CNF,
    MMC_DEINIT_REQ,
    MMC_DEINIT_CNF,
    MMC_REGISTER_REQ,
    MMC_REGISTER_CNF,
    MMC_DEREGISTER_REQ,
    MMC_DEREGISTER_CNF,
    MMC_DEREGISTER_IND,
    MMC_PLMN_SEARCH_REQ,
    MMC_PLMN_SEARCH_CNF, // 11
    MMC_PLMN_SEARCH_IND,

    MMC_ATTACH_REQ,
    MMC_ATTACH_CNF,
    MMC_DETACH_REQ,
    MMC_DETACH_CNF,

    MMC_SERVICE_RECOVERY,
    MMC_CEREG_STATUS_IND,
    MMC_CON_STATUS_IND,
    MMC_PSM_STATUS_IND,

    MMC_PSM_MODE_SET_REQ,
    MMC_CFUN_ENABLE_TXRX_REQ,

    MMC_SET_CPLS_NTF,
    MMC_GET_CPLS_REQ,
    MMC_GET_CPLS_CNF,
    MMC_SET_CPOL_REQ,
    MMC_SET_CPOL_CNF,
    MMC_GET_CPOL_REQ,
    MMC_GET_CPOL_CNF,

    MMC_RESUME_REGISTRATION_NTF,
    /* Attention: MMC Timer start from  MMC_BASE + 0x50, and placed in prim_id.h for log */
} mmc_message_id_t;

typedef nb_iot_timer_expiry_ind ti_nas_mmc_available_timer_t;
typedef nb_iot_timer_expiry_ind ti_nas_mmc_wait_lmm_start_cnf_t;
typedef nb_iot_timer_expiry_ind ti_nas_mmc_wait_lmm_plmn_search_cnf_t;
typedef nb_iot_timer_expiry_ind ti_nas_mmc_wait_lmm_plmn_stop_cnf_t;
typedef nb_iot_timer_expiry_ind ti_nas_mmc_wait_lmm_suspend_cnf_t;
typedef nb_iot_timer_expiry_ind ti_nas_mmc_wait_lmm_sys_info_t;
typedef nb_iot_timer_expiry_ind ti_nas_mmc_wait_eps_reg_ind_t;
typedef nb_iot_timer_expiry_ind ti_nas_mmc_wait_eps_conn_rel_ind_t;
typedef nb_iot_timer_expiry_ind ti_nas_mmc_wait_usim_part1_cnf_t;
typedef nb_iot_timer_expiry_ind ti_nas_mmc_registration_monitor_timer_t;
typedef nb_iot_timer_expiry_ind ti_nas_mmc_plmn_search_timer_t;
typedef nb_iot_timer_expiry_ind ti_nas_mmc_stored_plmn_search_timer_t;
typedef nb_iot_timer_expiry_ind ti_nas_mmc_hpplmn_search_timer_t;
typedef nb_iot_timer_expiry_ind ti_nas_mmc_bg_plmn_search_timer_t;
typedef nb_iot_timer_expiry_ind ti_nas_mmc_update_reg_unknown_stat_timer_t;
#ifdef UE_TYPE_LTE
typedef nb_iot_timer_expiry_ind ti_nas_mmc_any_cell_select_timer_t;
typedef nb_iot_timer_expiry_ind ti_nas_mmc_emer_fast_plmn_sel_timer_t;
#endif
typedef nb_iot_timer_expiry_ind ti_nas_power_off_guard_timer_t;

typedef enum {
    MMC_COMM_SUCCESS,
    MMC_COMM_FAIL
} mmc_comm_result;

typedef enum {
    MMC_INIT_SUCCESS,
    MMC_INIT_FAIL_LOWER_LAYER,
    MMC_INIT_FAIL_SIM_NOK,
} mmc_init_result;

/*
 * auto or manual registration: sent to MMC, coming from AT+COPS
 */
typedef enum {
    COPS_MODE_AUTO = 0,
    COPS_MODE_MANUAL
} cops_operating_mode;

/*
 * search_cause in MMC_PLMN_SEARCH_REQ
 */
typedef enum {
    MMC_NO_SEARCH_CAUSE = 0,
    MMC_NORMAL_LIST_SEARCH_CAUSE,
    MMC_ABORT_PLMN_SEARCH_CAUSE
} mmc_search_cause;

/*
 * mmc_plmn_stat in MMC_PLMN_SEARCH_CNF
 */
typedef enum {
    PLMN_STAT_UNKNOWN = 0,
    PLMN_STAT_AVAILABLE,
    PLMN_STAT_CURRENT,
    PLMN_STAT_FORBIDDEN
} mmc_plmn_stat;

/**
 * @brief Manual PLMN search status
 */
typedef enum {
    PLMN_SEARCH_OK = 0,
    PLMN_SEARCH_FAILED,
    PLMN_SEARCH_ABORTED_BY_USER,
    PLMN_SEARCH_ABORTED_BY_INTERNAL,
    PLMN_SEARCH_STATE_ERROR
} plmn_search_status;

typedef enum {
    CPOL_PLMN_OPER_RESULT_SUCCESS         = 0,
    CPOL_PLMN_OPER_RESULT_FAIL            = 1,
    CPOL_PLMN_OPER_RESULT_USIM_ABSENT     = 2,
    CPOL_PLMN_OPER_RESULT_CHECK_PARA_ERR  = 3,
    CPOL_PLMN_OPER_RESULT_INDEX_NOT_EXIST = 4,
    CPOL_PLMN_OPER_RESULT_ALREADY_EXIST   = 5,
    CPOL_PLMN_OPER_RESULT_OUT_OF_RANGE    = 6
} cpol_cause;

typedef struct {
    stack_message_header_t header;
} mmc_init_req_t;

typedef struct {
    stack_message_header_t header;
    mmc_init_result result;
} mmc_internal_switch_on_rslt_t;

typedef struct {
    stack_message_header_t header;
} mmc_internal_power_off_rslt_t;

typedef struct {
    stack_message_header_t header;
} mmc_internal_power_off_req_t;

typedef struct {
    stack_message_header_t header;
    mmc_init_result result;
} mmc_init_cnf_t;

typedef stack_empty_message_t mmc_deinit_req_t;

typedef stack_empty_message_t mmc_deinit_cnf_t;

/*
 * start network registration: AT+COPS=0/1 AT+CGATT=1 AT+CFUN=5
 */
#define REG_MAX_NUM_PLMNS          16
typedef struct {
    stack_message_header_t   header;
    cops_operating_mode op_mode;    /* 0: auto mode; 1: manual mode */
    uint8_t      num_of_plmns;
    osal_plmn_id plmn_list[REG_MAX_NUM_PLMNS];              /* used in manual mode */
} mmc_register_req_t;

typedef struct {
    stack_message_header_t header;
    mmc_comm_result result;
} mmc_register_cnf_t;

typedef struct {
    stack_message_header_t header;
} mmc_deregister_req_t;

typedef struct {
    stack_message_header_t header;
} mmc_deregister_cnf_t;

typedef struct {
    stack_message_header_t header;
} mmc_deregister_ind_t;

typedef struct {
    stack_message_header_t  header;
    plmn_type_enum          plmn_list_type;
} mmc_set_cpls_ntf_t;

typedef stack_empty_message_t mmc_get_cpol_req_t;
typedef stack_empty_message_t mmc_get_cpls_req_t;
typedef mmc_set_cpls_ntf_t mmc_get_cpls_cnf_t;

typedef stack_empty_message_t mmc_resume_registration_ntf_t;

typedef enum {
    PARA_ADD,
    PARA_DELETE,
    PARA_MODIFY
} mmc_config_type;

typedef struct {
    stack_message_header_t  header;
    mmc_config_type         config_type;
    uint8_t                 index;
    osal_plmn_id            plmn_id;
} mmc_set_cpol_req_t;

typedef struct {
    stack_message_header_t   header;
    cpol_cause cause;
} mmc_set_cpol_cnf_t;

typedef struct {
    uint16_t                index;
    uint8_t                 lte_supported;
    usim_plmn_id            plmn_id;
} mmc_cpol_info_t;

#define MAX_NUM_PLMNS       50
typedef struct {
    stack_message_header_t  header;
    uint16_t                num_plmns;
    mmc_cpol_info_t         *plmn_info_list;
} mmc_get_cpol_cnf_t;
/*
 * PLMN info included in MMC_PLMN_SEARCH_CNF
 */
typedef struct {
    osal_plmn_id plmn_id;
    mmc_plmn_stat status; /* plmn status: UNKNOWN/AVAILABLE/CURRENT/FORBIDDEN */
} mmc_plmn_info;

/*
 * get the PLMNs visible to UE: AT+COPS=?
 */
typedef struct {
    stack_message_header_t   header;
    mmc_search_cause         search_cause;
    bool                     ncell_only;
} mmc_plmn_search_req_t;

/*
 * MMC returns available PLMN to AT
 */
typedef struct {
    stack_message_header_t header;
    plmn_search_status status;                    /* If search completed OK */
    uint8_t num_plmns;                            /* number of PLMNs found */
    mmc_plmn_info plmn_list[AS_PLMN_LIST_SIZE];   /* list of PLMNs with status */
} mmc_plmn_search_cnf_t;

typedef mmc_plmn_search_cnf_t mmc_plmn_search_ind_t;

typedef struct {
    stack_message_header_t header;
} mmc_service_recovery_t;

typedef struct {
    stack_message_header_t header;
    mmc_mml_reg_status cereg_status;
    bool               cell_change;
} mmc_cereg_status_ind_t;

typedef struct {
    stack_message_header_t header;
    con_state_t con_state;
} mmc_con_status_ind_t;

typedef struct {
    stack_message_header_t header;
    psm_status_t psm_status;
} mmc_psm_status_ind_t;

typedef struct {
    stack_message_header_t header;
    psm_mode_t             psm_mode;
} mmc_psm_mode_set_req_t;

typedef struct {
    stack_message_header_t header;
    bool                   emergency;
} mmc_attach_req_t;

typedef stack_empty_message_t mmc_detach_req_t;
typedef stack_empty_message_t mmc_cfun_disable_txrx_req_t;
typedef stack_empty_message_t mmc_cfun_enable_txrx_req_t;

typedef struct {
    stack_message_header_t header;
    uint32_t               result;
} mmc_attach_cnf_t;

typedef mmc_attach_cnf_t mmc_detach_cnf_t;

/*****************************************************************************
  10 函数声明
*****************************************************************************/

#endif

