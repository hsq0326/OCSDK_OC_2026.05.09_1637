/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Author:
 * Create: 2023-3-1
 */

/************************************************************************
  File name   : usim_proact_handle.h
  Author      : CompanyName
************************************************************************/

#ifndef USIM_PROACT_HANDLE_H
#define USIM_PROACT_HANDLE_H

#include <stdint.h>
#include <stdbool.h>
#include "usim_messages.h"
#include "usim_stk_handle.h"
#include "identity_etypes.h"
#include "soc_utils.h"
#include "usim_stk_comm_type.h"
#include "lte_timer.h"
#include "sms_messages.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

#define STK_DURATION_MIN                        (0x00)
#define STK_DURATION_SEC                        (0x01)
#define STK_DURATION_TENTH_SEC                  (0x02)

#define STK_IMEI_LEN                            (10)

#define USIM_IMEI_DATA_LEN                      8
#define USIM_DATA_END_BYTES                     2

#define USIM_IMEISV_DATA_LEN                    9
#define USIM_TIME_DATA_LEN                      7


#define STK_SUSPEND_SCALE_NUM       5

#define STK_MS_IN_10_DAYS           864000000
#define STK_MS_IN_1_DAY             86400000
#define STK_MS_IN_1_HOUR            3600000
#define STK_MS_IN_1_MIN             60000
#define STK_MS_IN_1_SEC             1000
#define STK_MS_IN_1_TENTH_SEC       100

#define STK_SUSPEND_DEFAULT_LEN     30000

#define STK_SUSPEND_MIN_TIME_SCALE_IDX 0
#define STK_SUSPEND_MIN_TIME_LEN_IDX   1
#define STK_SUSPEND_MAX_TIME_SCALE_IDX 2
#define STK_SUSPEND_MAX_TIME_LEN_IDX   3
#define STK_SUSPEND_CMD_LEN            4

#define STK_1_SEC_MIN_HOUT_TIMER_LEN 255
#define STK_1_DAY_TIMER_LEN          49
#define STK_10_DAY_TIMER_LEN         1

typedef struct {
    uint32_t        time_scale;
    uint8_t         time_len;
} usim_suspend_len;

#define STK_SECS_IN_ONE_MIN                     60
#define STK_MINS_IN_ONE_HOUR                    60
#define STK_SECS_IN_ONE_HOUR                    3600

#define USAT_MIN_LEN_TIMER_MAN_CMD              12
#define USAT_TIMER_VALUE_LEN                    3

/* 接入技术 */
#define USAT_NB_IOT_ACCESS_TECHNOLOGY           0x08

#define STK_PROVIDE_LOCAL_INFO_NAA              (0x00)
#define STK_PROVIDE_LOCAL_INFO_IMEI             (0x01)
#define STK_PROVIDE_LOCAL_INFO_NMR              (0x02)
#define STK_PROVIDE_LOCAL_INFO_TIME             (0x03)
#define STK_PROVIDE_LOCAL_INFO_LANGUAGE         (0x04)
#define STK_PROVIDE_LOCAL_INFO_RES_GSM          (0x05)
#define STK_PROVIDE_LOCAL_INFO_ACCESS_TECH      (0x06)
#define STK_PROVIDE_LOCAL_INFO_ESN              (0x07)
#define STK_PROVIDE_LOCAL_INFO_IMEISV           (0x08)
#define STK_PROVIDE_LOCAL_INFO_SEARCH_MODE      (0x09)
#define STK_PROVIDE_LOCAL_INFO_BATTERY_STATE    (0x0A)
#define STK_PROVIDE_LOCAL_INFO_MEID             (0x0B)
#define STK_PROVIDE_LOCAL_INFO_RES_3GPP         (0x0C)

/* 卡在位检测的时间间隔为30秒，定义成29.5秒是为了防止任务delay */
#define USIM_STATUS_DETECT_PERIOD_MS       29500
#define USIM_PROACT_NUM_TIMERS          8
#define USIM_TLV_MIN_TL_SIZE            2

#define USIM_USAT_SMS_TPDU_MTI_SUBMIT    0x01
#define USIM_USAT_SMS_TPDU_FO_MTI        0x03
#define USIM_USAT_SMS_TPDU_FO_VPF        0x18
#define USIM_USAT_SMS_TPDU_FO_UDHI       0x40
#define USIM_USAT_SMS_TPDU_FO_VP_ENH     0x08
#define USIM_USAT_SMS_TPDU_FO_VP_REL     0x10
#define USIM_USAT_SMS_TPDU_FO_VP_ABS     0x18
#define USIM_USAT_SMS_TPDU_VP_ENH_LEN       7
#define USIM_USAT_SMS_TPDU_VP_REL_LEN       1
#define USIM_USAT_SMS_TPDU_VP_ABS_LEN       USIM_USAT_SMS_TPDU_VP_ENH_LEN
#define USIM_USAT_SMS_TPDU_DA_OFFSET        2
#define USIM_USAT_SMS_TPDU_DA_MIN_LEN       2
#define USIM_USAT_SMS_TPDU_DA_MAX_LEN      12
#define USIM_USAT_SMS_TPDU_PID_LEN          1
#define USIM_USAT_SMS_TPDU_DCS_LEN          1
#define USIM_USAT_SMS_TPDU_UDL_LEN          1
#define USIM_USAT_SMS_MAX_NUM_CHARS_TO_PACK 160

#define USIM_TERMINAL_RSP_LEN               12  /* 返回的TR数据长度，按照结果只有一个字节计算 */

#define STK_IMEI_TYPE                       0x0A
#define STK_IMEISV_TYPE                     0x03

#define USAT_NB_IOT_ACCESS_TECHNOLOGY       0x08

#define STK_TIME_MANAGEMENT_START           0x00
#define STK_TIME_MANAGEMENT_DEACTIVE        0x01
#define STK_TIME_MANAGEMENT_GET_VALUE       0x02

#define STK_TIMER_SECOND_VALUE_MAX          60
#define STK_TIMER_MINUTE_VALUE_MAX          60
#define STK_TIMER_HOUR_VALUE_MAX            17

#define STK_FILE_LIST_MIN_LEN               5


#define USAT_EVENT_LOCATION_STATUS_BIT    0x0001
#define USAT_EVENT_NETWORK_REJECTION_BIT  0x0002

#define USIM_TERMINAL_RSP_CMD_NUM_BYTE      2
#define USIM_TERMINAL_RSP_CMD_TYPE_BYTE     3
#define USIM_TERMINAL_RSP_CMD_QUA_BYTE      4

typedef enum {
    TERMINAL_ERR_NO_SPEC_CAUSE      = 0x0,
    TERMINAL_ERR_SCREEN_BUSY        = 0x1,  /* for result #39 this means Action not allowed */
    TERMINAL_ERR_BUSY_ON_CALL       = 0x2,  /* for result #39 this means The type of request has changed */
    TERMINAL_ERR_BUSY_SS            = 0x03,
    TERMINAL_ERR_NO_SERVICE         = 0x04,
    TERMINAL_ERR_ACCESS_BARRED      = 0x05,
    TERMINAL_ERR_NO_RADIO_RESOURCE  = 0x06,
    TERMINAL_ERR_NOT_IN_SPEECH_CALL = 0x07,
    TERMINAL_ERR_BUSY_USSD          = 0x08,
    TERMINAL_ERR_BUSY_DTMF          = 0x09,
    TERMINAL_ERR_NO_APP_ACTIVE      = 0x0A,
} terminal_err_code;

typedef uint32_t  (*pf_refresh_cmd_handle_func)(const stk_data_info *cmd_data);

typedef struct {
    uint8_t                     cmd_qua;

    pf_refresh_cmd_handle_func      handle_func;
} usim_proact_refresh_cmd_entry;

typedef struct {
    nb_iot_timer   timer;
    ms             duration;
    ms             rtc_start_time;
} usim_proact_timer;

typedef struct {
    uint16_t                 event_list;
    uint8_t                  loc_status_pending;

    uint8_t                  delayed_cmd_present;
    usim_stk_commad_details     cmd_detail;
    usim_stk_device_identity    cmd_device;
} usim_proact_para;

typedef struct {
    uint8_t         file_num;
    uint8_t         reserved[USIM_STK_RCV_DATA_LEN_THREE];
    uint16_t       *file_list;
} usim_refresh_file_list;

uint32_t usim_proact_handle_refresh_cmd(stk_data_info *cmd_data);

uint32_t usim_proact_haldle_more_time_cmd(stk_data_info *cmd_data);

uint32_t usim_proact_handle_provide_loc_info_cmd(stk_data_info *cmd_data);

uint32_t usim_proact_handle_timer_manage_proc(stk_data_info *cmd_data);

uint32_t usim_proact_handle_send_sms_cmd(stk_data_info *cmd_data);

void usim_proact_clear_event_list(void);

void usim_proact_set_event_list(uint16_t event_list_bit);

bool usim_proact_get_event_list_bit(uint16_t event_list_bit);

void usim_proact_send_event_location_status(void);

void usim_proact_send_sms_response(const usim_sms_send_data_rsp_t *rsp);

void usim_proact_handle_avail_ind(const usim_emm_availability_ind_t *msg);

void usim_proact_network_reject_event(const usim_emm_network_reject_ind_t *msg);

void usim_proact_send_sms_response(const usim_sms_send_data_rsp_t *rsp);

void usim_proact_check_and_send_tr_after_restart(void);

bool usim_proact_is_cmd_in_handle(void);

void usim_proact_init_handle(void);

void usim_proact_deinit_handle(void);

void usim_proact_handle_timer_expiry(const nb_iot_timer_expiry_ind *timer_msg);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif


#endif