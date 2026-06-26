/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_EMM_ESM_TYPES_H
#define HI2131_L3_NAS_EMM_ESM_TYPES_H
#include "app_nas_comm.h"
#include "esm_public.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif


/*****************************************************************************
  1 Include Headfile
*****************************************************************************/

/*****************************************************************************
  2 macro
*****************************************************************************/
#define EMM_ESM_MAX_EPS_BEARER_NUM       11
#define EMM_ESM_MIN_EPS_BEARER_ID        5

/*****************************************************************************
  3 Massage Declare
*****************************************************************************/

/*****************************************************************************
  4 Enum
*****************************************************************************/

/*****************************************************************************
 枚举名    : EMM_ESM_ATTACH_STATUS_ENUM
 枚举说明  : SM注册状态的类型
*****************************************************************************/
typedef enum EMM_ESM_ATTACH_STATUS_ENUM {
    EMM_ESM_ATTACH_STATUS_DETACHED       = 0,
    EMM_ESM_ATTACH_STATUS_ATTACHED,
    EMM_ESM_ATTACH_STATUS_BUTT
} esm_attach_status;

typedef enum EMM_ESM_DETACH_CAUSE_ENUM {
    EMM_ESM_DETACH_CAUSE_NONE            = 0,
    EMM_ESM_DETACH_CAUSE_REATTACH,
    EMM_ESM_DETACH_CAUSE_NOT_REATTACH,
    EMM_ESM_DETACH_CAUSE_PAGING_WITH_IMSI,
    EMM_ESM_DETACH_CAUSE_ATTACH_FAILURE,
    EMM_ESM_DETACH_CAUSE_ACCESS_BAR,
    EMM_ESM_DETACH_CAUSE_SWITCH_OFF,
    EMM_ESM_DETACH_CAUSE_AUTH_FAILURE,
    EMM_ESM_DETACH_CAUSE_NET_DETACH,
    EMM_ESM_DETACH_CAUSE_USER_DETACH,
    EMM_ESM_DETACH_CAUSE_REATTACH_AFTER_USIM_RMV,
    EMM_ESM_DETACH_CAUSE_REATTACH_WHEN_USIM_INSERT,
    EMM_ESM_DETACH_CAUSE_REATTACH_FOR_EMERGENCY,
    EMM_ESM_DETACH_CAUSE_BUTT
} esm_detach_cause;

/*****************************************************************************
 枚举名    : emm_esm_bearer_mode
 枚举说明  : ESM修改承载上下文的方式
*****************************************************************************/
typedef enum emm_esm_bearer_mode_enum {
    EMM_ESM_BEARER_MODE_MUTUAL         = 0x00, /* 成功与网侧交互，修改承载上下文 */
    EMM_ESM_BEARER_MODE_LOCAL          = 0x01, /* ESM本地修改承载上下文 */
    EMM_ESM_BEARER_MODE_NONE           = 0x02, /* ESM承载未发生变化 */
    EMM_ESM_BEARER_MODE_BUTT
} emm_esm_bearer_mode;

/*****************************************************************************
 5. STRUCT
*****************************************************************************/

/*****************************************************************************
 结构名    : emm_bearer_status_ntf_t
 结构说明  : emm_bearer_status_ntf_t数据结构
*****************************************************************************/
typedef struct {
    stack_message_header_t            header;
    emm_esm_bearer_mode               mode;          /* 是否本地修改了承载上下文 */
    bool                         normal_prio;   /* 其中一个承载为normal prio时为TRUE */
    uint8_t                           eps_num;       /* 当前已激活的EPSID个数 */
    uint8_t                           esm_eps_id[EMM_ESM_MAX_EPS_BEARER_NUM];     /* 存储已激活的EPS BID */
} emm_bearer_status_ntf_t;

/*****************************************************************************
 结构名    : emm_bearer_status_ind_t
 结构说明  : EMM_BEARER_STATUS_IND_STRU数据结构
*****************************************************************************/
typedef struct {
    stack_message_header_t header;
    uint8_t    eps_num;                                   /* 当前已激活的EPSID个数 */
    uint8_t    esm_eps_id[EMM_ESM_MAX_EPS_BEARER_NUM];    /* 存储已激活的EPS BID */
#ifdef NAS_FEATURE_ROHC
    bool  rohc_present;
    bool  continue_rohc[EMM_ESM_MAX_EPS_BEARER_NUM]; /* 对于已激活的EPS承载，是否继续使用RoHC, 和esm_eps_id的顺序保持一致 */
#endif
} emm_bearer_status_ind_t;

/*****************************************************************************
 结构名    : emm_esm_data_req_t
 结构说明  : EMM_ESM_DATA_REQ_STRU数据结构
*****************************************************************************/
typedef struct {
    stack_message_header_t  header;                                          /* _H2ASN_Skip */
    uint16_t                data_seq;
    nas_msg_type            data_req_type;      /* 是否是ESM DATA TRANSPORT */
#ifdef UE_TYPE_NB_IOT
    bool                    exception_data;
    uint8_t                 rai_flag;
#endif
    bool                    emergency;
    nas_data_pdu            nas_data;           /* SM MSG :SM模块向SAE携带参数消息 */
} emm_esm_data_req_t;
/*****************************************************************************
 结构名   : emm_esm_data_cnf_t
 结构说明 : EMM_ESM_DATA_CNF_STRU数据结构
*****************************************************************************/
typedef struct {
    stack_message_header_t          header;                                                  /* _H2ASN_Skip */
    nas_ul_pdu_status               result;
    nas_msg_type                    data_req_type;
    uint16_t                        data_seq;
} emm_esm_data_cnf_t;

/*****************************************************************************
 结构名    : emm_esm_data_ind_t
 结构说明  : EMM_ESM_DATA_IND_STRU数据结构
*****************************************************************************/
typedef struct {
    stack_message_header_t  header;
    bool                    integery_protected;
    nas_msg_type            emm_type;
    emm_cause               emm_cause_value;
    nas_data_pdu            nas_data;           /* SM MSG :SM模块向SAE携带参数消息 */
}emm_esm_data_ind_t;


/*****************************************************************************
 结构名    : emm_esm_pdn_con_succ_req_t
 结构说明  : EMM_PDN_CON_SUCC_REQ_STRU数据结构
*****************************************************************************/
typedef struct {
    stack_message_header_t header;
    uint32_t     result;
    bool         emergency;
    nas_data_pdu nas_data;            /* SM MSG :SM模块向SAE携带参数消息 */
}emm_esm_pdn_con_ntf_t;

/*****************************************************************************
 结构名    : emm_esm_pdn_con_ind_t
 结构说明  : EMM_ESM_PDN_CON_IND_STRU数据结构
*****************************************************************************/
typedef struct {
    stack_message_header_t header;
    bool              without_pdn;
    bool              emergency;
    bool              is_user_attach;
    bool              last_apn_no_response;
} emm_esm_pdn_con_ind_t;

/*****************************************************************************
 结构名    : emm_esm_pdn_con_rsp_t
 结构说明  : EMM_ESM_PDN_CON_RSP_STRU数据结构
*****************************************************************************/
typedef struct {
    stack_message_header_t header;
    uint32_t    result;
    bool   emergency;
    bool   pdn_type_non_ip;
    nas_data_pdu nas_data;
} emm_esm_pdn_con_rsp_t;

/*****************************************************************************
 结构名    : emm_esm_pdn_rej_ntf_t
 结构说明  : EMM_ESM_PDN_REJ_NTF_STRU数据结构
*****************************************************************************/
typedef struct {
    stack_message_header_t header;
    bool                   reattach;
    esm_cause              cause;
    emm_cause              emm_cause_value;
} emm_esm_pdn_rej_ntf_t;

/*****************************************************************************
 结构说明  : EMM_ESM_STATUS_IND_STRU数据结构
 结构名    : emm_esm_status_ind_t
*****************************************************************************/
typedef struct {
    stack_message_header_t  header;
    esm_attach_status       status;               /* 当前EMM注册状态 */
    esm_detach_cause        cause;                /* emm_status为EMM_ESM_ATTACH_STATUS_DETACHED时有效 */
} emm_esm_status_ind_t;

typedef struct {
    stack_message_header_t  header;                                          /* _H2ASN_Skip */
    bool               without_pdn_support;
    bool               h_comp_ciot_support;
    bool               ciot_e_pco_support;
    bool               cplane_ciot_opt_support;
} emm_esm_cfg_ind_t;

typedef struct {
    stack_message_header_t  header;                   /* _H2ASN_Skip */
    osal_plmn_id            plmn_id;
    bool               ac_11_to_15;
    bool               roaming;
    bool               is_eplmn;
} emm_esm_plmn_ind_t;

typedef struct {
    stack_message_header_t  header;
    bool               non_emergency_only;
} emm_esm_release_bearer_ind_t;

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

#endif /* end of HI2131_L3_NAS_EMM_ESM_TYPES_H */

