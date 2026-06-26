/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Author:
 * Create: 2023-3-1
 */

#ifndef USIM_STK_CMD_CODEC_COMM_H
#define USIM_STK_CMD_CODEC_COMM_H

#include <stdint.h>
#include <stdbool.h>
#include "usim_interface.h"
#include "usim_stk_comm_type.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

#define DATA_TIME_ZONE_LEN 7

#define USIM_STK_DATA_MAX_LEN 256
#define USIM_STK_PROCMD_TAG 0xD0
#define USIM_STK_CMDDETAIL_TAG 0x81

/* BIP 协议定义 Channel Data最大长度 */
#define BIP_MAX_CHANNEL_DATA_LENGTH 255

#define STK_DEVICE_ID_TERMINAL  0x82
#define STK_DEVICE_ID_NETWORK   0x83

#define USIM_STK_TAGNOTFOUND (0xFFFFFFFF)

#define STK_LOCA_INFO_LEN 9

#define STK_NBIOT_ACCESS_TECHNOLOGY 0x08

#define USIM_FIND_TAG_IN_SMPTLV_RETVAL 2
#define USIM_FIND_TAG_IN_SMPTLV_VAL 3
#define DATA_BUF_SUBSCRIPT 2
#define USIM_FIND_TAG_IN_SMPTLV_I 2

#define USIM_STK_FIND_TAG_RETVAL 2
#define USIM_STK_FIND_TAG_DATA_SUBSCRIPT 2
#define USIM_STK_FIND_TAG_I 2

#define PUC_CMDDATA_SUBSCRUPT 2

#define SI_STKSETBIT32_VALUE 31

#define USIM_CMD_SUBSCRIPT_TWO 2
#define USIM_CMD_SUBSCRIPT_THREE 3
#define USIM_CMD_SUBSCRIPT_FOUR 4
#define USIM_CMD_SUBSCRIPT_FIVE 5
#define USIM_CMD_SUBSCRIPT_SIX 6
#define USIM_CMD_SUBSCRIPT_SEVEN 7
#define USIM_CMD_SUBSCRIPT_EIGHT 8
#define USIM_CMD_SUBSCRIPT_NINE 9
#define USIM_CMD_SUBSCRIPT_TEN 10
#define USIM_CMD_SUBSCRIPT_ELEVEN 11

#define USIM_FIND_TAG_PARAMETERS 2

#define AUCTEMP_COPY_NUM 2
#define AUCTEMP_ADD_VALUE 2
#define AUCTEMP_ADD_VALUE_A 3

#define ULLEN 253
#define UCLEN 252
#define UCLENTH 255

#define PUCLV_OBJECT_VAL 2

#define DEC_TO_PACKED_RETVAL 16
#define DEC_TO_PACKED_RETVALUE 10

#define ULDATALEN_ADD_VAL 2
#define ULDATALEN_ADD_VALUE 3

#define SIZE_LEN 12
#define CODE_BUFFER_LEN 255
#define TR_MIN_BUFFER 55

#define STK_IE_ADDR_LEN 12

/*****************************************************************************
STK主动命令回复结构体
*****************************************************************************/
typedef struct {
    uint32_t                         op_channel_status : 1;
    uint32_t                         op_bearer_desp : 1;
    uint32_t                         op_buffer_size : 1;
    uint32_t                         op_other_addr : 1;
    uint32_t                         op_reserved : 28;
    usim_stk_channel_status             channel_status;
    usim_stk_bearer_description         bearer_desp;
    usim_stk_buffer_size                buffer_size;
    usim_stk_adderss                   other_addr;
} usim_stk_open_channel_rsp;

typedef struct {
    uint32_t                op_channel_status : 1;
    uint32_t                op_reserved : 31;
    usim_stk_channel_status    channel_status;
} usim_stk_get_channel_status_rsp;

typedef struct {
    uint32_t              channel_len;
    uint8_t              *channel_data;
} usim_stk_channel_data;

typedef struct {
    uint8_t               channel_len;
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_THREE];
} usim_stk_channel_data_length;

typedef struct {
    uint32_t                      op_channle_data_len : 1;
    uint32_t                      op_reserved : 31;  /* reserved */
    usim_stk_channel_data_length      channle_data_len;
} usim_stk_send_data_rsp;

typedef struct {
    uint32_t                      op_channle_data : 1;
    uint32_t                      op_channle_data_len : 1;
    uint32_t                      op_reserved : 30; /* reserved */
    usim_stk_channel_data            channel_data;
    usim_stk_channel_data_length      channle_data_len;
} usim_stk_receive_data_rsp;

#define TERMINAL_RSP_ADDR_LEN 4
#define TERMINAL_RSP_DATA_LEN 56

typedef struct {
    uint8_t                       *ie_addr[TERMINAL_RSP_ADDR_LEN];
    uint8_t                        cmd_type;
    usim_stk_commad_details           cmd_detail;
    usim_stk_device_identity          device_id;
    usim_stk_result                  result;
    uint8_t                        data[TERMINAL_RSP_DATA_LEN];
} usim_stk_terminal_rsp;

typedef struct {
    uint32_t                          op_channel_status : 1;
    uint32_t                          op_cd_len : 1;
    uint32_t                          op_reserved : 30;
    usim_stk_channel_status              channel_status;
    usim_stk_channel_data_length          cd_len;
} usim_stk_data_available_event;

typedef struct {
    uint32_t                          op_channel_status : 1;
    uint32_t                          op_bearer_desp : 1;
    uint32_t                          op_other_addr : 1;
    uint32_t                          op_reserved : 29;
    usim_stk_channel_status              channel_status;
    usim_stk_bearer_description          bearer_desp;
    usim_stk_adderss                    other_addr;
} usim_stk_channel_status_event;


typedef struct {
    uint8_t               data_con_status;
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_THREE];
} usim_stk_data_conn_status;

typedef struct {
    uint8_t               data_con_type;
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_THREE];
} usim_stk_data_conn_type;

typedef struct {
    uint8_t               l3_cause;
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_THREE];
} usim_stk_esm_cause;

typedef struct {
    uint32_t              len;
    uint8_t              *atsli;
} usim_stk_location_info;

typedef struct {
    uint32_t              len;
    uint8_t              *transid;
} usim_stk_transaction_identifier;

typedef struct {
    uint8_t               data_time[DATA_TIME_ZONE_LEN];
    uint8_t               rsv;
} usim_stk_date_time_zone;

typedef struct {
    uint8_t               loc_status;
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_THREE];
} usim_stk_location_status;

typedef struct {
    uint8_t               tech;
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_THREE];
} usim_stk_access_technology;

typedef struct {
    uint8_t               type;
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_THREE];
} usim_stk_pdp_pdn_pdu_type;

typedef struct {
    uint32_t                        op_con_status : 1;
    uint32_t                        op_con_type : 1;
    uint32_t                        op_cause : 1;
    uint32_t                        op_trans_idtifier : 1;
    uint32_t                        op_data_time_zone : 1;
    uint32_t                        op_loc_info : 1;
    uint32_t                        op_access_tech : 1;
    uint32_t                        op_loc_status : 1;
    uint32_t                        op_net_acc_name : 1;
    uint32_t                        op_net_type : 1;
    uint32_t                        op_reserved : 22;
    usim_stk_data_conn_status           con_status;
    usim_stk_data_conn_type             con_type;
    usim_stk_esm_cause                 cause;
    usim_stk_transaction_identifier    trans_idtifier;
    usim_stk_date_time_zone             data_time_zone;
    usim_stk_location_info             loc_info;
    usim_stk_access_technology         access_tech;
    usim_stk_location_status           loc_status;
    stk_network_access_name            net_acc_name;
    usim_stk_pdp_pdn_pdu_type            net_type;
} usim_stk_data_conn_status_chg_event;

typedef struct {
    uint32_t                       op_loc_status : 1;
    uint32_t                       op_loc_info : 1;
    uint32_t                       op_reserved : 30;
    usim_stk_location_status          loc_status;
    usim_stk_location_info            loc_info;
} usim_stk_location_status_event;

/* 31.111 8.91 Routing Area Identification */
typedef struct {
    uint32_t                  len;
    uint8_t                  *rau_info;
} usim_stk_rau_info;

/* 31.111 8.99 Tracking Area Identification */
typedef struct {
    uint32_t                  len;
    uint8_t                  *tau_info;
} usim_stk_tau_info;

/* 31.111 8.92 Update/Attach Type */
typedef struct {
    uint8_t                   tpye;
    uint8_t                   rsv[USIM_STK_RCV_DATA_LEN_THREE];
} usim_stk_update_attach_type;

/* 31.111 8.93 Rejection Cause Code */
typedef struct {
    uint8_t                   cause;
    uint8_t                   rsv[USIM_STK_RCV_DATA_LEN_THREE];
} usim_stk_rej_cause_code;

typedef struct {
    uint32_t                      op_tau_info : 1;
    uint32_t                      op_acc_tech : 1;
    uint32_t                      op_update_attach_type : 1;
    uint32_t                      op_rej_cause_code : 1;
    uint32_t                      op_reserved : 28;
    usim_stk_tau_info                st_tau_info;
    usim_stk_access_technology       st_acc_tech;
    usim_stk_update_attach_type       st_update_attach_type;
    usim_stk_rej_cause_code           st_rej_cause_code;
} usim_stk_network_rej_event;

#define EVENT_IE_ADDR_LEN 10
#define EVENT_DATA_LEN    56

typedef struct {
    union {
        usim_stk_location_status_event             loc_satus_event;
        usim_stk_data_available_event              data_event;
        usim_stk_channel_status_event              channel_status_event;
        usim_stk_network_rej_event                 net_rej_event;
        usim_stk_data_conn_status_chg_event          data_con_event;
    }event;

    uint8_t                   *evt_ie_addr[EVENT_IE_ADDR_LEN];
    usim_stk_event_type           event_down_tag;
    usim_stk_device_identity      device_id;
    uint8_t                    data[EVENT_DATA_LEN];
} usim_stk_eventdown;

typedef struct {
    uint32_t              len;
    uint8_t              *tpdu;
} usim_stk_sms_tpdu;

typedef struct {
    uint32_t              len;
    uint8_t               *cdma_sms;
} usim_stk_cdma_sms;

typedef struct {
    uint32_t                   op_addr : 1;
    uint32_t                   op_tpdu : 1;
    uint32_t                   op_xtpdu : 1;
    uint32_t                   op_reserved : 29;
    usim_stk_adderss             addr;
    usim_stk_sms_tpdu             tpdu;
    usim_stk_cdma_sms             xtpdu;
} usim_stk_sms_pp_download;

typedef struct {
    union {
        usim_stk_sms_pp_download       pp_down;
    }envelope;

    usim_stk_envelope_type_uint32      envelope_type;
    usim_stk_device_identity          device_id;
    uint8_t                        data[USIM_STK_DATA_MAX_LEN];
} usim_stk_enevlope;

typedef struct {
    uint32_t                op_alpha_id : 1;
    uint32_t                op_addr : 1;
    uint32_t                op_wgtpdu : 1;
    uint32_t                op_reserved : 29;
    stk_alpha_identifier      alpha_id;
    stk_address              addr;
    stk_sms_tpdu              wgtpdu;
} stk_send_short_message;

typedef struct {
    uint32_t              op_file_list : 1;
    uint32_t              op_aid : 1;
    uint32_t              op_alpha : 1;
    uint32_t              op_icon_id : 1;
    uint32_t              op_text_attr : 1;
    uint32_t              op_frame_id : 1;
    uint32_t              op_plmn_list : 1;
    uint32_t              op_reserved : 25;

    stk_file_list           file_list;
    stk_aid                aid;
    stk_alpha_identifier    alpha;
    stk_icon_identifier     icon_id;
    stk_text_attribute      text_attr;
    uint32_t              frame_id;
    stk_plmnwact_list       plmnwact_list;
} stk_refresh;

typedef struct {
    uint32_t              op_list : 1;
    uint32_t              op_reserved : 31;

    stk_event_list          event_list;
} stk_set_up_event_list;

typedef struct {
    uint32_t               op_timer_id : 1;
    uint32_t               op_timer_value : 1;
    uint32_t               op_reserved : 30;

    stk_timer_identifier     timer_id;
    stk_timer_value          timer_value;
} stk_timer_manage;

typedef struct {
    uint32_t                          op_alpha_id : 1;
    uint32_t                          op_icon_id : 1;
    uint32_t                          op_bearer_desp : 1;
    uint32_t                          op_buf_size : 1;
    uint32_t                          op_network_acc_name : 1;
    uint32_t                          op_textstr1 : 1;
    uint32_t                          op_utit_level : 1;
    uint32_t                          op_text_attr : 1;
    uint32_t                          op_frame_id : 1;
    uint32_t                          op_textstr2 : 1;
    uint32_t                          op_other_addr1 : 1;
    uint32_t                          op_other_addr2 : 1;
    uint32_t                          op_reserved : 20;

    stk_alpha_identifier        alpha_id;
    stk_icon_identifier         icon_id;
    stk_bearer_description      bearer_desp;
    stk_buffer_size             buf_size;
    stk_network_access_name      network_acc_name;
    stk_text_string             text_str1;
    stk_uicc_terminal_tranlevel  utit_level;
    stk_text_attribute          text_attr;
    uint32_t                  frame_id;
    stk_text_string             text_str2;
    stk_address                other_addr1;
    stk_address                other_addr2;
} stk_open_channel;

typedef struct {
    uint32_t                      op_alpha_id : 1;
    uint32_t                      op_icon_id : 1;
    uint32_t                      op_text_attr : 1;
    uint32_t                      op_frame_id : 1;
    uint32_t                      op_reserved : 28;

    stk_alpha_identifier       alpha_id;
    stk_icon_identifier        icon_id;
    stk_text_attribute         text_attr;
    uint32_t                 frame_id;
} stk_close_channel;

typedef struct {
    uint8_t               channel_len;
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_THREE];
} stk_channel_data_length;

typedef struct {
    uint32_t              len;
    uint8_t              *channel_data;
} stk_channel_data;

typedef struct {
    uint32_t                      op_alpha_id : 1;
    uint32_t                      op_icon_id : 1;
    uint32_t                      op_text_attr : 1;
    uint32_t                      op_channle_data_len : 1;
    uint32_t                      op_frame_id : 1;
    uint32_t                      op_reserved : 27;

    stk_alpha_identifier     alpha_id;
    stk_icon_identifier      icon_id;
    stk_text_attribute       text_attr;
    stk_channel_data_length   channle_data_len;
    uint32_t               frame_id;
} stk_receive_data;

typedef struct {
    uint32_t                      op_alpha_id : 1;
    uint32_t                      op_icon_id : 1;
    uint32_t                      op_channel_data : 1;
    uint32_t                      op_text_attr : 1;
    uint32_t                      op_frame_id : 1;
    uint32_t                      op_reserved : 27;
    stk_alpha_identifier    alpha_id;
    stk_icon_identifier     icon_id;
    stk_channel_data        channel_data;
    stk_text_attribute      text_attr;
    uint32_t              frame_id;
} stk_send_data;

typedef struct {
    union {
        stk_poll_interval                  poll_interval;
        stk_send_short_message              send_sms;
        stk_refresh                       refresh;
        stk_set_up_event_list                set_event_list;
        stk_timer_manage                   timer_manage;
    }cmd_stru;

    uint8_t                 *ie_addr[STK_IE_ADDR_LEN];
    usim_stk_commad_details     cmd_detail;
    usim_stk_device_identity    cmd_device;
    usim_stk_cmd_type           sat_type;
} stk_data_info;

typedef struct {
    location_status                loc_status;
    uint8_t                       loc_info[STK_LOCA_INFO_LEN];
} stk_proact_location_info;


uint32_t usim_find_tag_in_smptlv(const uint8_t *data_buf, uint8_t tag, uint32_t data_len);
uint32_t usim_stk_comm_decode(stk_u8_lvdata_stru *cmd_data, usim_stk_cmd_type cmd_type, stk_data_info *result);
uint32_t uism_stk_noneed_decode(stk_u8_lvdata_stru *cmd_data, usim_stk_cmd_type cmd_type, stk_data_info *result);
void usim_stk_comm_data_free(usim_stk_cmd_type cmd_type, stk_data_info *data);
uint32_t usim_stk_open_channel_decode(stk_u8_lvdata_stru *st_data, usim_stk_cmd_type cmd_type, stk_data_info *result);
uint32_t usim_stk_comm_code_data(const stk_u8_lvdata_stru *cmd_data, stk_codedata_type_uint32 data_type,
    uint32_t stk_cmd_type, void *src);
usim_stk_terminal_rsp *usim_get_tr_rsp(void);
void usim_stk_init_tresponse(uint8_t *data, uint8_t bufer_len, const usim_stk_commad_details *cmd_info,
    const usim_stk_result *result);
void usat_send_only_result_tr_rs(usat_term_rsp_result result, uint8_t err_code);
void usim_stk_delayed_send_terminal_rsp(usat_term_rsp_result result, uint8_t err_code,
    const usim_stk_commad_details *cmd_detail, const usim_stk_device_identity *cmd_device);
uint32_t usim_stk_build_terminal_response(usim_stk_terminal_rsp *usim_tr, const stk_u8_lvdata_stru *st_data);
uint32_t usim_stk_build_eventdownload(usim_stk_event_type event_down_tag, uint32_t sdid, evt_context *rsp);
stk_data_info *usim_get_proacvie_cmd_info(void);
stk_proact_location_info *usim_get_proactive_loaction_info(void);
location_status usim_get_cur_location_status(void);
uint8_t decimal_to_packed_bcd(uint8_t input_byte);
usim_stk_eventdown *usim_get_stk_evtdown_info(void);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif


#endif