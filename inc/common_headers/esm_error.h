/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_ESM_ERROR_H
#define HI2131_L3_NAS_ESM_ERROR_H

/*****************************************************************************
  1 Include HeadFile
*****************************************************************************/

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif
/*****************************************************************************
  2 macro
*****************************************************************************/


/*****************************************************************************
  3 Enum
*****************************************************************************/
typedef enum {
    ESM_SUCCESS = 0,
    ESM_FAIL,
    ESM_MSG_UNHANDLED,
    ESM_NOT_POWER_ON,
    ESM_FUN_NOT_REGISTERED,

    ESM_DECODE_ERROR_BASE = 0x100,
    ESM_DECODE_BUF_MALLOC_FAIL,
    ESM_DECODE_FAIL,

    ESM_ENCODE_ERROR_BASE = 0x200,
    ESM_ENCODE_BUF_MALLOC_FAIL,
    ESM_ENCODE_PDN_NOT_EXIST,
    ESM_ENCODE_USER_DATA_ERROR,

    ESM_EMM_ERROR_BASE = 0X300,
    ESM_EMM_STATUS_ERROR,

    ESM_PDN_ERROR_BASE = 0x400,
    ESM_PDN_MALLOC_FAIL,
    ESM_PDN_NOT_EXIST,
    ESM_PDN_EPS_MALLOC_FAIL,
    ESM_PDN_PT_MALLOC_FAIL,
    ESM_PDN_TYPE_INVALID,
    ESM_PDN_CID_INVALID,
    ESM_PDN_EBI_INVALID,
    ESM_PDN_EBI_ACTIVE,
    ESM_PDN_EBI_INACTIVE,
    ESM_PDN_PTI_INVALID,
    ESM_PDN_PTI_INSUFFICIENT,
    ESM_PDN_CON_IND_STATUS_ERROR,
    ESM_PDN_SETUP_NOT_ATTACHED,
    ESM_PDN_CONFIG_TYPE_FAIL,
    ESM_PDN_CONFIG_TFT_FAIL,
    ESM_PDN_CONFIG_TFT_PF_MAX,

    ESM_APN_ERROR_BASE = 0x500,
    ESM_APN_MALLOC_FAIL,
    ESM_APN_NOT_EXIST,
    ESM_APN_COUNT_LIMITED,

    ESM_DATA_ERROR_BASE = 0x600,
    ESM_DATA_REQ_MALLOC_ERROR,
    ESM_DATA_REQ_LIMITED,
    ESM_DATA_IND_BUFFER_ERROR,
    ESM_DATA_IND_STATUS_ERROR,
    ESM_DATA_IND_PDU_ERROR,
    ESM_DATA_IND_EBI_ERROR,
    ESM_DATA_CNF_TYPE_ERROR,
    ESM_DATA_CNF_SEQ_ERROR,
    ESM_DATA_CNF_MSG_FAIL,
    ESM_DATA_CNF_PTI_INVALID,
    ESM_DATA_CNF_DATA_FAIL,
    ESM_DATA_FSM_FUNC_ERROR,
    ESM_DATA_FSM_MSG_ERROR,
    ESM_DATA_EPS_ERROR,

    ESM_NW_ERROR_BASE = 0x700,
    ESM_NW_MSG_TYPE_UNKOWN,
    ESM_NW_MSG_EPS_EXIST,
    ESM_NW_MSG_EPS_NOT_EXIST,
    ESM_NW_MSG_EPS_UNASSIGNED,
    ESM_NW_MSG_LAST_EPS,
    ESM_NW_MSG_PTI_NOT_EXIST,
    ESM_NW_MSG_PTI_UNASSIGNED,
    ESM_NW_MSG_PDN_NOT_EXIST,
    ESM_NW_MSG_PROC_ERROR,

    ESM_TIMER_ERROR_BASE = 0x800,
    ESM_TIMER_PTI_NOT_FOUND,
    ESM_TIMER_EXPIRY,
    ESM_TIMER_RETRANS_MSG_NOT_FOUND,
    ESM_TIMER_RETRANS_MSG_COPY_ERROR,
    ESM_ERROR_BUTT
} esm_error;

/*****************************************************************************
  4 STRUCT
*****************************************************************************/


/*****************************************************************************
  5 Extern Global Variable
*****************************************************************************/


/*****************************************************************************
  6 Fuction Extern
*****************************************************************************/

#ifdef __cplusplus
#if __cplusplus
            }
#endif
#endif
        
        
#endif
