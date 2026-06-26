/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef HI2131_L3_NAS_DEBUG_H
#define HI2131_L3_NAS_DEBUG_H

#include "eutra_time.h"
#include "common_types.h"

typedef enum {
    EMMSM_DBG_CELL_SELECT_CNF_RXD = 0,
    EMMSM_DBG_T3411_3402_TIMER_RUNNING,
    EMMSM_DBG_BACKOFF_TIMER_RUNNING,
    EMMSM_DBG_PLMN_FORBIDDEN,
    EMMSM_DBG_TAI_FORBIDDEN,
    EMMSM_DBG_SUITABLE_PLMN_NOT_FOUND,
    EMMSM_DBG_ALREADY_ESTABLISHING,
    EMMSM_DBG_ACCESS_BARRED,
    EMMSM_DBG_LTE_DISABLED,
    EMMSM_DBG_USIM_INVALID,
    EMMSM_DBG_CHANGE_STATE,
    EMMSM_INTEGRITY_CHECK_FAILED,
    EMMSM_DLNAS_COUNT_OVERFLOW_INCREMENTED,
    EMMSM_IGNORED_DUE_TO_SECURITY,
    EMMSM_INVALID_MSG_LEN,
    EMMSM_UNKNOWN_PD,
    EMMSM_UL_USER_DATA_NOT_FOUND,
    EMMSM_MALLOC_TX_BUFF_FAIL,
    EMMSM_MALLOC_DECODE_BUFF_FAIL,
    EMMSM_MALLOC_IN_PREV_PROC_FAIL,
    EMMSM_SIM_READ_WRONG_STATE,
    EMMSM_DECODER_IEI_NOT_SUPPORT,
    PDH_UL_DATA_DISCARD_NO_FREE_MEM,
    PDH_DL_DATA_DISCARD_NO_FREE_MEM,
    PDH_DL_DATA_DISCARD_RX_QUEUE_FULL,
    ESM_DL_DATA_DISCARD_NO_FREE_MEM,
    USIM_UNHANDLED_PROACT_COMMAND,
#if defined (ENABLE_UICC_SUSPEND_DEBUG)
    USIM_UMPC_UICC_SUSP_SUPPORT_BIT,
    USIM_UICC_SUSPEND_FAILED,
    USIM_UICC_RESUME_FAILED,
    USIM_INFO_SUSPENDED,
#endif
    PDH_MESSAGE_QUEUE_SHORTAGE,
    EMMSM_MESSAGE_QUEUE_SHORTAGE,
    RRC_MESSAGE_QUEUE_SHORTAGE,
    NAS_DBG_MSG_TYPE,
    MMC_MALLOC_FAIL,
} nas_dbg_type;

typedef enum {
    NAS_TIMER_START = 0,
    NAS_TIMER_STOP,
    UL_PDU,
    DL_PDU,
    OPLMN_LIST,
    UPLMN_LIST,
    FPLMN_LIST,
    FORBID_GPRS_PLMN_LIST,
    EHPLMN_LIST,
    EPLMN_LIST,
    USER_SPEC_LIST,
    SMS_FORBID_LIST,
    TOP_PRIO_PLMN_LIST,
    SEC_PRIO_PLMN_LIST,
    TEMP_FPLMN_LIST
} nas_dbg;

typedef enum {
    SYS_INFO_NTF,
    CON_SWITCH_TO_IDLE,
    START_ENTER_PSM,
    IN_PSM,
    START_EXIT_PSM,
} psm_log_id_t;

void nas_log_timer_info(nas_dbg start, stack_msg_id prim_id, secnds timer_duration);
void nas_log_warning(nas_dbg_type event, uint16_t info);
void nas_log_warning2(nas_dbg_type event, uint16_t info1, uint16_t info2);

void nas_log_psm(psm_log_id_t id);
void nas_log_mmc_fsm(uint32_t fsm, uint32_t src_sta, uint32_t dst_sta, uint32_t event);

#if defined ENABLE_IP_DEBUG
    void nas_log_ip_packet(nas_dbg dir, uint16_t len, const uint8_t *ptr);
#endif

void emmsm_log_nas_msg(nas_msg_type msg_type, nas_dbg dir, emm_sec_hdr_type security_type, const nas_data_pdu *msg);
void nas_log_event(nas_dbg_type event);
#if defined (ENABLE_SECURITY_INFO_DBG)
void emmsm_log_integrity_info(uint8_t algorithm, uint32_t count, uint16_t direction, const uint8_t *mac);
void emmsm_log_encryption_time(uint8_t algorithm, uint16_t data_len, uint16_t direction, uint32_t encryption_time_us);
void nas_log_timer_info(nas_dbg start, stack_msg_id prim_id, secnds timer_duration);

#endif
#endif
