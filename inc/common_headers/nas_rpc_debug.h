/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_RPC_DEBUG_H
#define HI2131_L3_NAS_RPC_DEBUG_H


typedef enum {
    PROTOCOL_TO_APPLICATION_ATTACH_STATUS_SET_RESULT_IND,
    PROTOCOL_TO_APPLICATION_CFUN_RESULT_IND,
    PROTOCOL_TO_APPLICATION_CRING_IND,
    PROTOCOL_TO_APPLICATION_CURRENT_TIME_IND,
    PROTOCOL_TO_APPLICATION_DOWNLINK_PACKET,
    PROTOCOL_TO_APPLICATION_EMM_ESM_ERROR_CODE_IND,
    PROTOCOL_TO_APPLICATION_GET_PLMN_RESULTS_IND,
    PROTOCOL_TO_APPLICATION_IP_INFO,
    PROTOCOL_TO_APPLICATION_NON_IP_DATA_SENT,
    PROTOCOL_TO_APPLICATION_NONIP_RECVFROM,
    PROTOCOL_TO_APPLICATION_PDP_ACT_OR_DEACT_RESULT_IND,
    PROTOCOL_TO_APPLICATION_PDP_MODIFY_RESULT,
    PROTOCOL_TO_APPLICATION_PIN_RESULT_IND,
    PROTOCOL_TO_APPLICATION_PIN_STATUS_IND,
    PROTOCOL_TO_APPLICATION_PLMN_SELECT_RESULT_IND,
    PROTOCOL_TO_APPLICATION_PSM_STATUS_IND,
    PROTOCOL_TO_APPLICATION_RADIO_COMMAND_ABORT_IND,
    PROTOCOL_TO_APPLICATION_REGISTRATION_STATUS_IND,
    PROTOCOL_TO_APPLICATION_SERVICE_RECOVERY,
    PROTOCOL_TO_APPLICATION_SMS_CMD_RESULT_IND,
    PROTOCOL_TO_APPLICATION_SMS_CMT_PDU_IND,
    PROTOCOL_TO_APPLICATION_SMS_MGS_RESULT_IND,
    PROTOCOL_TO_APPLICATION_SOCKET_DATA_SENT,
    PROTOCOL_TO_APPLICATION_UL_DATA_RESUME_IND,
    PROTOCOL_TO_APPLICATION_UL_DATA_SUSPEND_IND,
    PROTOCOL_TO_APPLICATION_MAX_COMMANDS
} PROTOCOL_TO_APPLICATION_COMMANDS;

typedef struct {
    uint64_t current_time;
    int8_t   time_zone;
    uint8_t  daylight_saving_time;
    uint8_t  updated_time_fields;
} rpc_current_time_ind;

typedef struct {
    uint8_t pin_result;
    uint8_t pin_retries_remaining;
    uint8_t puk_retries_remaining;
} rpc_pin_result_ind;

typedef struct {
    uint8_t  result;
    uint16_t available_plmn_length;
} rpc_get_plmn_results_ind;

typedef struct {
    uint8_t  alpha;
    uint16_t pdu_length;
} rpc_sms_cmt_pdu_ind;

typedef struct {
    uint8_t sms_mgs_result;
    uint8_t mr;
    uint16_t ackpdu_length;
} rpc_sms_mgs_result_ind;

typedef struct {
    uint8_t sms_cmd_result;
    uint8_t mr;
    uint16_t ackpdu_length;
} rpc_sms_cmd_result_ind;

typedef struct {
    uint8_t cid;
    uint8_t state;
    uint8_t result;
} rpc_pdp_act_or_deact_result_ind;

typedef struct {
    uint8_t cid;
    uint8_t current_ip_type;
    uint8_t requested_ip_type;
    uint8_t failure_cause;
} rpc_ip_info;

#define RPC_MAX_DATA_LEN  100
typedef struct {
    uint8_t cid;
    uint8_t app_data_len;
    uint8_t app_data[RPC_MAX_DATA_LEN];
    bool    cplane_pdu;
} rpc_nonip_recvfrom;

typedef struct {
    uint8_t cid;
    uint8_t app_data_len;
    uint8_t app_data[RPC_MAX_DATA_LEN];
} rpc_downlink_packet;

typedef struct {
    uint8_t result;
    uint8_t cid;
    uint8_t tft_opcode;
} rpc_pdp_modify_result;

typedef struct {
    uint8_t cid;
    uint8_t flow_control_cause;
    uint8_t exception_data;
} rpc_suspend_resume;

typedef struct {
    uint8_t sent;
    uint8_t seq_num;
} rpc_socket_data_sent;

typedef union {
    uint8_t                             attach_status_set_result;
    uint8_t                             cfun_result;
    uint8_t                             cring_ind;
    rpc_current_time_ind                current_time_ind;
    rpc_downlink_packet                 downlink_packet;
    uint8_t                             emm_error_code;
    uint8_t                             esm_error_code;
    rpc_get_plmn_results_ind            get_plmn_results_ind;
    rpc_ip_info                         ip_info;
    uint8_t                             non_ip_data_sent;
    rpc_nonip_recvfrom                  nonip_recvfrom;
    rpc_pdp_act_or_deact_result_ind     pdp_act_deact_result;
    rpc_pdp_modify_result               pdp_modify_result;
    rpc_pin_result_ind                  pin_result_ind;
    uint8_t                             pin_status;
    uint8_t                             plmn_select_result;
    uint8_t                             psm_status;
    uint8_t                             abort_result;
    uint8_t                             cereg_status;
    uint8_t                             service_recovery;
    rpc_sms_cmd_result_ind              sms_cmd_result_ind;
    rpc_sms_cmt_pdu_ind                 sms_cmt_pdu_ind;
    rpc_sms_mgs_result_ind              sms_mgs_result_ind;
    rpc_socket_data_sent                socket_data_sent;
    rpc_suspend_resume                  ul_data_resume;
    rpc_suspend_resume                  ul_data_suspend;
} rpc_data;

void nas_dbg_rpc_log(PROTOCOL_TO_APPLICATION_COMMANDS command, rpc_data *data);

#endif
