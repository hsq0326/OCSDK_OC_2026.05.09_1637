/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_EMM_STATE_H
#define HI2131_L3_NAS_EMM_STATE_H
#include "nas_fsm.h"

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

/*****************************************************************************
  3 Massage Declare
*****************************************************************************/

/*****************************************************************************
  4 Enum
*****************************************************************************/
/*****************************************************************************
 结构名    : emm_main_state_enum
 结构说明  : MM层所有并行状态机的主状态的枚举定义
*****************************************************************************/
typedef enum emm_parallel_fsm_enum {
    NAS_LMM_PARALLEL_FSM_EMM = 0x0000,
    /* NAS_LMM_PARALLEL_FSM_MMC, */
    NAS_LMM_PARALLEL_FSM_SECU,
    NAS_LMM_PARALLEL_FSM_BUTT
} emm_parallel_fsm;

typedef enum {
    EMM_FSM_ID_PUBLIC = NAS_FSM_ID_PUBLIC,
    EMM_FSM_ID_EMM,
    EMM_FSM_ID_BUTT
} emm_fsm_id_emm;

typedef enum {
    SECU_FSM_ID_PUBLIC = NAS_FSM_ID_PUBLIC,
    SECU_FSM_ID_SECU,
    SECU_FSM_ID_BUTT
} emm_fsm_id_secu;

typedef enum emm_main_state_enum {
    /*=================== EMM的主状态 ===================*/
    EMM_MS_NULL                         = 0x00,
    EMM_MS_DEREG                        = 0x01,
    EMM_MS_REG_INIT                     = 0x02,           /* ATTACH过程中状态 */
    EMM_MS_REG                          = 0x03,
    EMM_MS_TAU_INIT                     = 0x04,           /* TAU过程中状态 */
    EMM_MS_SER_INIT                     = 0x05,           /* SERVICE过程中状态 */
    EMM_MS_DEREG_INIT                   = 0x06,           /* DETACH过程中状态 */

    /*=================== SECU 的CUR 状态 ===================*/
    EMM_CUR_SECU_NOT_EXIST              = 0x07,
    EMM_CUR_SECU_EXIST_NOT_ACTIVE       = 0x08,
    EMM_CUR_SECU_EXIST_ACTIVE           = 0x09,

    EMM_MS_BUTT
} emm_main_state;

/*****************************************************************************
 结构名    : emm_sub_state_enum
 结构说明  : MM层所有并行状态机的子状态的枚举定义
*****************************************************************************/
typedef enum emm_sub_state_enum {
    /*=================== EMM的子状态 ===================*/

    /*========== NULL下的子状态 ===============*/
    EMM_SS_NULL_WAIT_APP_START_REQ = 0x00, /* 此状态下只处理APP_START_REQ消息 */
    EMM_SS_NULL_WAIT_RRC_START_CNF,
    EMM_SS_NULL_WAIT_RRC_STOP_CNF,

    /*========== DEREG下的子状态 ==============*/
    EMM_SS_DEREG_NORMAL_SERVICE,
    EMM_SS_DEREG_LIMITED_SERVICE,
    EMM_SS_DEREG_ATTEMPTING_TO_ATTACH,
    EMM_SS_DEREG_PLMN_SEARCH,
    EMM_SS_DEREG_NO_IMSI,
    EMM_SS_DEREG_ATTACH_NEEDED,
    EMM_SS_DEREG_NO_CELL_AVAILABLE,

    /*========== ATTACH_INIT的子状态 ==========*/
    EMM_SS_ATTACH_WAIT_CN_ATTACH_CNF,

    /*========== REG下的子状态 ================*/
    EMM_SS_REG_NORMAL_SERVICE,
    EMM_SS_REG_ATTEMPTING_TO_UPDATE,
    EMM_SS_REG_LIMITED_SERVICE,
    EMM_SS_REG_PLMN_SEARCH,
    EMM_SS_REG_NO_CELL_AVAILABLE,
    EMM_SS_REG_UPDATE_NEEDED,

    /*========== TAU_INIT的子状态  ============*/
    EMM_SS_TAU_WAIT_CN_TAU_CNF,

    /*========== SER_INIT的子状态 =============*/
    EMM_SS_SER_WAIT_CN_SER_CNF,

    /*========== DETACH_INIT的子状态 ==========*/
    EMM_SS_DETACH_WAIT_CN_DETACH_CNF,

    /*========== GUTI     过程暂无子状态  =====*/
    /*========== IDEN     过程暂无子状态  =====*/
    /*========== SECURITY 过程暂无子状态  =====*/

    /*=================== SECU的NEW状态 ===================*/
    EMM_NEW_SECU_NOT_EXIST,
    EMM_NEW_SECU_EXIST,
    EMM_SS_BUTT
} emm_sub_state;


typedef enum {
    NAS_EMM_CONN_IDLE                   = 0x00,  // 空闲态，非挂起
    NAS_EMM_CONN_ESTING                 = 0x01,  // 正在建立RRC连接
    NAS_EMM_CONN_DATA                   = 0x02,  // 连接态
    NAS_EMM_CONN_SUSPENDED              = 0x03,  // RRC连接挂起跟空闲态对等
    NAS_EMM_CONN_EST_ABORTING           = 0x04,  // 终止建立连接
    NAS_EMM_CONN_REESTABLISHING         = 0x05,  // 正在重建RRC连接
    NAS_EMM_CONN_RELEASING              = 0x06,  /* 释放过程中，LMM内部使用的RRC连接状态，对于MMC来说等同IDLE */
    NAS_EMM_CONN_BUTT
} emm_rrc_conn_state;

/*****************************************************************************
 5. STRUCT
*****************************************************************************/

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

#endif /* end of HI2131_L3_NAS_EMM_STATE_H */

