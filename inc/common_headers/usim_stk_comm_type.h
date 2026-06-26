/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Author:
 * Create: 2023-3-1
 */

#ifndef USIM_STK_COMM_TYPE_H
#define USIM_STK_COMM_TYPE_H

#include <stdint.h>
#include <stdbool.h>
#include "usim_interface.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

#define USIM_STK_RCV_DATA_LEN_TWO 2
#define USIM_STK_RCV_DATA_LEN_THREE 3
#define USIM_STK_PROT_NUM_TWO 2
#define USIM_STK_CHANNEL_STATUS_LEN 2

typedef enum {
    USIM_STK_NOCMDDATA                        = 0x00,
    USIM_STK_REFRESH                          = 0x01,
    USIM_STK_MORETIME                         = 0x02,
    USIM_STK_SETUPEVENTLIST                   = 0x05,
    USIM_STK_SENDSMS                          = 0x13,
    USIM_STK_PROVIDELOCALINFO                 = 0x26,
    USIM_STK_TIMERMANAGEMENT                  = 0x27,
    USIM_STK_OPENCHANNEL                      = 0x40,
    USIM_STK_CLOSECHANNEL                     = 0x41,
    USIM_STK_RECEIVEDATA                      = 0x42,
    USIM_STK_SENDDATA                         = 0x43,
    USIM_STK_GETCHANNELSTATUS                 = 0x44,
    USIM_STK_CMD_BUTT
} usim_stk_cmd_type;
typedef usim_stk_cmd_type usim_stk_cmd_type_uint32;

enum usim_stk_data_tag {
    COMMAND_DETAILS_TAG             = 0x01,
    DEVICE_IDENTITY_TAG             = 0x02,
    RESULT_TAG                      = 0x03,
    DURATION_TAG                    = 0x04,
    ALPHA_IDENTIFIER_TAG            = 0x05,
    ADDRESS_TAG                     = 0x06,
    CAP_CFG_PARA_TAG                = 0x07,
    SUBADDRESS_TAG                  = 0x08,
    SS_STRING_TAG                   = 0x09,
    USSD_STRING_TAG                 = 0x0A,
    SMS_TPDU_TAG                    = 0x0B,
    CELL_BROADCAST_PAGE_TAG         = 0x0C,
    TEXT_STRING_TAG                 = 0x0D,
    TONE_TAG                        = 0x0E,
    ITEM_TAG                        = 0x0F,
    ITEM_IDENTIFIER_TAG             = 0x10,
    RESPONSE_LENGTH_TAG             = 0x11,
    FILE_LIST_TAG                   = 0x12,
    LOCATION_INFORMATION_TAG        = 0x13,
    IMEI_TAG                        = 0x14,
    HELP_REQUEST_TAG                = 0x15,
    NET_MEASUREMENT_RESULTS_TAG     = 0x16,
    DEFAULT_TEXT_TAG                = 0x17,
    MS_NEXTACTION_INDICATOR_TAG     = 0x18,
    EVENT_LIST_TAG                  = 0x19,
    CAUSE_TAG                       = 0x1A,
    LOCATION_STATUS_TAG             = 0x1B,
    TRANSACTION_IDENTIFIER_TAG      = 0x1C,
    BCCH_CHANNEL_LIST_TAG           = 0x1D,
    ICON_IDENTIFIER_TAG             = 0x1E,
    ITEM_ICONID_LIST_TAG            = 0x1F,
    CARD_READER_STATUS_TAG          = 0x20,
    CARD_ATR_TAG                    = 0x21,
    C_APDU_TAG                      = 0x22,
    R_APDU_TAG                      = 0x23,
    TIMER_IDENTIFIER_TAG            = 0x24,
    TIMER_VALUE_TAG                 = 0x25,
    DATETIME_AND_TIMEZONE_TAG       = 0x26,
    CALL_CONTROL_REQACTION_TAG      = 0x27,
    AT_COMMAND_TAG                  = 0x28,
    AT_RESPONSE_TAG                 = 0x29,
    BC_REPEAT_INDICATOR_TAG         = 0x2A,
    IMMEDIATE_RESPONSE_TAG          = 0x2B,
    DTMF_STRING_TAG                 = 0x2C,
    LANGUAGE_TAG                    = 0x2D,
    TIMING_ADVANCE_TAG              = 0x2E,
    AID_TAG                         = 0x2F,
    BROWSER_IDENTITY_TAG            = 0x30,
    URL_TAG                         = 0x31,
    BEARER_TAG                      = 0x32,
    PROVISIONING_REFFILE_TAG        = 0x33,
    BROWSER_TERMINATION_CAUSE_TAG   = 0x34,
    BEARER_DESCRIPTION_TAG          = 0x35,
    CHANNEL_DATA_TAG                = 0x36,
    CHANNEL_DATA_LENGTH_TAG         = 0x37,
    CHANNEL_STATUS_TAG              = 0x38,
    BUFFER_SIZE_TAG                 = 0x39,
    CARD_READER_IDENTIFIER_TAG      = 0x3A,
    RFU_3B                          = 0x3B,
    UICC_TERMINAL_TRAN_LEVEL_TAG    = 0x3C,
    RFU_3D                          = 0x3D,
    OTHER_ADDR_TAG                  = 0x3E,
    ACCESS_TECHNOLOGY_TAG           = 0x3F,
    DISPLAY_PARAMETERS_TAG          = 0x40,
    SERVICE_RECORD_TAG              = 0x41,
    DEVICE_FILTER_TAG               = 0x42,
    SERVICE_SEARCH_TAG              = 0x43,
    ATTRIBUTE_INFORMATION_TAG       = 0x44,
    SERVICE_AVAILABILITY_TAG        = 0x45,
    ESN_TAG                         = 0x46,
    NETWORK_ACCESS_NAME_TAG         = 0x47,
    CDMA_SMS_TPDU                   = 0x48,
    REMOTE_ENTITY_ADDRESS_TAG       = 0x49,
    I_WLAN_ID_TAG                   = 0x4A,
    I_WLAN_ACCESS_STATUS_TAG        = 0x4B,
    RFU_4C                          = 0x4C,
    RFU_4D                          = 0x4D,
    RFU_4E                          = 0x4E,
    RFU_4F                          = 0x4F,
    TEXT_ATTRIBUTE_TAG              = 0x50,
    ITEM_TEXT_ATTRIBUTE_LIST_TAG    = 0x51,
    PDP_CONTEXT_ACTIVATION_PAR_TAG  = 0x52,
    RFU_53                          = 0x53,
    RFU_54                          = 0x54,
    CSG_CELL_SELEC_STATUS_TAG       = 0x55,
    CSG_ID_TAG                      = 0x56,
    HNB_NAME_TAG                    = 0x57,
    RFU_58                          = 0x58,
    RFU_59                          = 0x59,
    RFU_5A                          = 0x5A,
    RFU_5B                          = 0x5B,
    RFU_5C                          = 0x5C,
    RFU_5D                          = 0x5D,
    RFU_5E                          = 0x5E,
    RFU_5F                          = 0x5F,
    RFU_60                          = 0x60,
    RFU_61                          = 0x61,
    IMEISV_TAG                      = 0x62,
    BATTERY_STATE_TAG               = 0x63,
    BROWSING_STATUS_TAG             = 0x64,
    NETWORK_SEARCH_MODE_TAG         = 0x65,
    FRAME_LAYOUT_TAG                = 0x66,
    FRAMES_INFORMATION_TAG          = 0x67,
    FRAME_IDENTIFIER_TAG            = 0x68,
    UTRAN_MEASUREMENT_TAG           = 0x69,
    MMS_REFERENCE_TAG               = 0x6A,
    MMS_IDENTIFIER_TAG              = 0x6B,
    MMS_TRANSFER_STATUS_TAG         = 0x6C,
    MEID_TAG                        = 0x6D,
    MMS_CONTENT_ID_TAG              = 0x6E,
    MMS_NOTIFICATION_TAG            = 0x6F,
    LAST_ENVELOPE_TAG               = 0x70,
    RFU_62                          = 0x71,
    PLMNWACT_LIST_TAG               = 0x72,
    ROUTING_AREA_INFO_TAG           = 0x73,
    ATTACH_TYPE_TAG                 = 0x74,
    REJETION_CAUSE_CODE_TAG         = 0x75,
    GEOGRAPH_LOCAL_PARA_TAG         = 0x76,
    GAD_SHAPES_TAG                  = 0x77,
    NMEA_SENTENCE_TAG               = 0x78,
    PLMN_LIST_TAG                   = 0x79,
    RFU_7A                          = 0x7A,
    RFU_7B                          = 0x7B,
    EPSPDN_ACTIVE_PARA_TAG          = 0x7C,
    TRACKING_AREA_ID_TAG            = 0x7D,
    CSG_ID_LIST_TAG                 = 0x7E,
    SI_STK_TAG_BUTT
};

enum usim_stk_pdn_conn_staus_chg_tag {
    PDN_TYPE_TAG                       = 0x0B,
    PDN_LOCATION_INFORMATION_TAG       = 0x13,
    PDN_LOCATION_STATUS_TAG            = 0x1B,
    PDN_DATA_CONN_STATUS_TAG           = 0x1D,
    PDN_TRANSACTION_IDENTIFIER_TAG     = 0x1C,
    PDN_DATETIME_AND_TIMEZONE_TAG      = 0x26,
    PDN_DATA_CONN_TYPE_TAG             = 0x2A,
    PDN_SM_CAUSE_TAG                   = 0x2E,
    PDN_ACCESS_TECHNOLOGY_TAG          = 0x3F,
    PDN_NETWORK_ACCESS_NAME_TAG        = 0x47,
    USIM_STK_PDN_CONN_STATUS_CHG_TAG_BUTT = 0x7E
};

typedef enum {
    USIM_INITIAL_FULL_FILE_CHANGE_NOTIFY = 0,
    USIM_FILE_CHANGE_NOTIFY              = 1,
    USIM_INITIAL_FILE_CHANGE_NOTIFY      = 2,
    USIM_INITIALIZATION                  = 3,
    USIM_RESET                           = 4,
    USIM_APPLICATION_RESET_3G_ONLY       = 5,
    USIM_SESSION_RESET_3G_ONLY           = 6,
    USIM_STEERING_OF_ROAMING             = 7,
    USIM_REFRESH_BUTT
} usim_refresh_type;
typedef usim_refresh_type usim_refresh_type_uint32;

/* ETSI 102 223 Table 6.2 for TERMINAL RESPONSE Result TLV-DO Values */
typedef enum {
    USAT_TERMRSP_CMD_SUCCESSFUL              = 0x00,
    USAT_TERMRSP_CMD_PERF_PARTIAL_COMP       = 0x01,
    USAT_TERMRSP_CMD_PERF_MISSING_INFO       = 0x02,
    USAT_TERMRSP_REFRESH_ADDIT_EFS_READ      = 0x03,
    USAT_TERMRSP_CMD_PERF_NO_ICON            = 0x04,
    USAT_TERMRSP_CMD_PERF_MOD_CALL_CONTROL   = 0x05,
    USAT_TERMRSP_CMD_PERF_LIMITED_SERV       = 0x06,
    USAT_TERMRSP_CMD_PERF_WITH_MODIFICATION  = 0x07,
    USAT_TERMRSP_CMD_PERF_NAA_NOT_ACTIVE     = 0x08,
    USAT_TERMRSP_CMD_PERF_NO_TONE            = 0x09,
    USAT_TERMRSP_UICC_SESSION_TERM_USER      = 0x10,
    USAT_TERMRSP_UICC_SESSION_BACK_USER      = 0x11,
    USAT_TERMRSP_NO_RSP_FROM_USER            = 0x12,
    USAT_TERMRSP_HELP_REQD_BY_USER           = 0x13,
    USAT_TERMRSP_USSD_SS_TERMINATED_BY_USER  = 0x14,
    USAT_TERMRSP_TERM_UNABLE_TO_PROC_CMD     = 0x20,
    USAT_TERMRSP_NW_UNABLE_TO_PROC_CMD       = 0x21,
    USAT_TERMRSP_USER_DID_NOT_ACCEPT_CMD     = 0x22,
    USAT_TERMRSP_USER_CLEARED_CALL           = 0x23,
    USAT_TERMRSP_INCORRECT_TIMER_STATE       = 0x24,
    USAT_TERMRSP_CALL_CONTROL_INTERACT_PROB  = 0x25,
    USAT_TERMRSP_LAUNCH_BROWSER_ERROR        = 0x26,
    USAT_TERMRSP_MMS_TEMP_PROBLEM            = 0x27,
    USAT_TERMRSP_CMD_BEYOND_TERM_CAPABILITY  = 0x30,
    USAT_TERMRSP_CMD_TYPE_NOT_UNDERST_BY_TE  = 0x31,
    USAT_TERMRSP_CMD_DATA_NOT_UNDERST_BY_TE  = 0x32,
    USAT_TERMRSP_CMD_NUMBER_UNKNOWN          = 0x33,
    USAT_TERMRSP_SS_RETURN_ERROR             = 0x34,
    USAT_TERMRSP_SMS_RP_ERROR                = 0x35,
    USAT_TERMRSP_ERROR_REQD_VAL_MISSING      = 0x36,
    USAT_TERMRSP_USSD_RETURN_ERROR           = 0x37,
    USAT_TERMRSP_MULTIPLE_CARDS_CMD_ERROR    = 0x38,
    USAT_TERMRSP_MO_SMS_PERMANENT_PROBLEM    = 0x39,
    USAT_TERMRSP_BIP_ERROR                   = 0x3A,
    USAT_TERMRSP_ACC_TECH_UNABLE_TO_PROC_CMD = 0x3B,
    USAT_TERMRSP_FRAMES_ERROR                = 0x3C,
    USAT_TERMRSP_MMS_ERROR                   = 0x3D,
    USAT_TERMRSP_DELAYED                     = 0xFF
} usat_term_rsp_result;


typedef enum {
    SI_TAG_TYPE_NULL                = 0,   /* 数据结构不确定 */
    SI_TAG_TYPE_LV                  = 1,   /* LV 数据结构 */
    SI_TAG_TYPE_TLV                 = 2,   /* TLV数据结构 */
    SI_TAG_TYPE_V                   = 3,   /* V 数据结构 */
    SI_TAG_BUTT
} usim_stk_tag;
typedef usim_stk_tag usim_stk_tag_uint8;

typedef enum {
    SI_STK_OK                 = USAT_TERMRSP_CMD_SUCCESSFUL,
    SI_STK_CMDEND             = USAT_TERMRSP_UICC_SESSION_TERM_USER,
    SI_STK_HANDLEERROR        = USAT_TERMRSP_TERM_UNABLE_TO_PROC_CMD,
    SI_STK_NOTSUPPORT         = USAT_TERMRSP_CMD_BEYOND_TERM_CAPABILITY,
    SI_STK_TYPE_ERROR         = USAT_TERMRSP_CMD_TYPE_NOT_UNDERST_BY_TE,
    SI_STK_DATA_ERROR         = USAT_TERMRSP_CMD_DATA_NOT_UNDERST_BY_TE,
    SI_STK_PARA_MISS          = USAT_TERMRSP_ERROR_REQD_VAL_MISSING,
    SI_STK_TIMER_STATE_ERR    = USAT_TERMRSP_INCORRECT_TIMER_STATE,
    SI_STK_OK_WAITRP          = 0x40,
    SI_STK_NORP               = 0x41,
    SI_DECODE_RESULT_BUTT
} si_decode_result;

typedef enum {
    USIM_STK_EVENT_LOCATION_STATUS            = 0x03,
    USIM_STK_EVENT_DATA_AVAILABLE             = 0x09,
    USIM_STK_EVENT_CHANNEL_STATUS             = 0x0A,
    USIM_STK_EVENT_NETWORK_REJECTION          = 0x12,
    USIM_STK_EVENT_DATA_CONN_STATUS_CHANGE    = 0x1D,
    USIM_STK_EVENT_BUTT
} usim_stk_event_type;

typedef enum {
    USIM_STK_DEV_KEYPAD                       = 0x01,
    USIM_STK_DEV_DISPALY                      = 0x02,
    USIM_STK_DEV_EARPRIICE                    = 0x03,
    USIM_STK_DEV_UICC                         = 0x81,
    USIM_STK_DEV_TERMINAL                     = 0x82,
    USIM_STK_DEV_NETWORK                      = 0x83,
    USIM_STK_DEV_BUTT
} usim_stk_device_enum;

typedef enum {
    SI_CODE_TR_DATA           = 0x00,
    SI_CODE_EVENT_DATA        = 0x01,
    SI_CODE_ENVELOPE_DATA     = 0x02,
    SI_CODE_DATA_BUTT
} stk_codedata_type;
typedef stk_codedata_type stk_codedata_type_uint32;

typedef enum {
    USIM_STK_PROCMD                           = 0xD0,
    USIM_STK_ENVELOPE_PPDOWN                  = 0xD1,
    USIM_STK_ENVELOPE_CBDOWN                  = 0xD2,
    USIM_STK_ENVELOPE_MENUSEL                 = 0xD3,
    USIM_STK_ENVELOPE_CALLCRTL                = 0xD4,
    USIM_STK_ENVELOPE_SMSCRTL                 = 0xD5,
    USIM_STK_ENVELOPE_EVENTDOWN               = 0xD6,
    USIM_STK_ENVELOPE_TIMEEXP                 = 0xD7,
    USIM_STK_ENVELOPE_RFU                     = 0xD8,
    USIM_STK_ENVELOPE_USSDDOWN                = 0xD9,
    USIM_STK_ENVELOPE_MMSTRANSTATUS           = 0xDA,
    USIM_STK_ENVELOPE_MMSNOTIFY               = 0xDB
} usim_stk_envelope_type;
typedef usim_stk_envelope_type usim_stk_envelope_type_uint32;

typedef struct {
    uint32_t  data_len;
    uint8_t  *data;
} evt_context;

typedef struct {
    uint32_t              len;
    uint8_t              *event_list;
} stk_event_list;

typedef struct {
    uint32_t    data_len;
    uint8_t    *data;
} stk_u8_lvdata_stru;

typedef struct {
    uint8_t               stk_timer_id;
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_THREE];
} stk_timer_identifier;

typedef struct {
    uint8_t               hour;
    uint8_t               minute;
    uint8_t               second;
    uint8_t               rsv;
} stk_timer_value;

typedef struct {
    uint8_t               bearer_type;
    uint8_t               len;
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_TWO];
    uint8_t              *bearer;
} stk_bearer_description;

typedef struct {
    uint8_t               buffer_size[USIM_STK_RCV_DATA_LEN_TWO];
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_TWO];
} stk_buffer_size;

typedef struct {
    uint32_t               len;
    uint8_t               *net_acc_name;
} stk_network_access_name;

typedef struct {
    uint8_t               dcs;
    uint8_t               len;
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_TWO];
    uint8_t              *text;
} stk_text_string;

typedef struct {
    uint8_t               trans_type;
    uint8_t               port_num[USIM_STK_PROT_NUM_TWO];
    uint8_t               rsv;
} stk_uicc_terminal_tranlevel;

typedef struct {
    uint8_t               unit;
    uint8_t               internal;
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_TWO];
} stk_duration;

typedef struct {
    uint32_t              op_duration : 1;
    uint32_t              op_reserved : 31;
    stk_duration           duration;
} stk_poll_interval;

typedef struct {
    uint8_t               qualifier;
    uint8_t               id;
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_TWO];
} stk_icon_identifier;

typedef struct {
    uint32_t              len;
    uint8_t              *alphabet;
} stk_alpha_identifier;

typedef struct {
    uint8_t               num_type;
    uint8_t               len;
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_TWO];
    uint8_t              *addr;
} stk_address;

typedef struct {
    uint32_t              len;
    uint8_t              *tpdu;
} stk_sms_tpdu;

typedef struct {
    uint32_t              len;
    uint8_t              *text;
} stk_text_attribute;


typedef struct {
    uint8_t               buffer_size[USIM_STK_RCV_DATA_LEN_TWO];
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_TWO];
} usim_stk_buffer_size;

typedef struct {
    uint8_t             data_tag;  /* 用于存放Tag的值 */
    usim_stk_tag_uint8     tag_type;  /* 用于指示Tag的编解码类型 */
    uint8_t             stru_len;  /* 用于表明数据结构的大小 */
    uint8_t             value_len; /* 用于指明当前V型数据实际大小 */
} usim_stk_datadecode;

typedef struct {
    uint8_t               result;
    uint8_t               len;
    uint8_t               rsv1[USIM_STK_RCV_DATA_LEN_TWO];
    uint8_t               err_cause;
    uint8_t               rsv2[USIM_STK_RCV_DATA_LEN_THREE];
} usim_stk_result;

typedef struct {
    uint8_t                        len;
    uint8_t                       *value;
} si_sat_lv_stru;

typedef struct {
    uint8_t                       tag;
    uint8_t                       len;
    uint8_t                       rsv[USIM_STK_RCV_DATA_LEN_TWO];
    uint8_t                      *value;
} si_sat_tlv_stru;

typedef struct {
    uint32_t              len;
    uint8_t               *aid;
} stk_aid;

typedef struct {
    uint8_t               file_num;
    uint8_t               len;
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_TWO];
    uint8_t              *files;
} stk_file_list;

typedef struct {
    uint32_t           cmd_type;   /* 存放STK命令的类型 */
    uint32_t           tag_len;    /* 存放编解码的列表长度 */
    const uint8_t     *tag_list; /* 存放编解码列表地址 */
} stk_taglist;

typedef struct {
    uint32_t              len;
    uint8_t               *oplmn_list;
} stk_plmnwact_list;

typedef struct {
    uint8_t               nmr;
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_THREE];
} stk_utran_nwr;

typedef struct {
    uint8_t               sd_id;
    uint8_t               dd_id;
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_TWO];
} usim_stk_device_identity;

typedef struct {
    uint8_t               command_num;
    uint8_t               command_type;
    uint8_t               command_qua;
    uint8_t               rsv;
} usim_stk_commad_details;

typedef struct {
    uint8_t               channel_status[USIM_STK_CHANNEL_STATUS_LEN];
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_TWO];
} usim_stk_channel_status;

typedef struct {
    uint8_t               num_type;
    uint8_t               len;
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_TWO];
    uint8_t              *addr;
} usim_stk_adderss;

typedef struct {
    uint8_t               bearer_type;
    uint8_t               len;
    uint8_t               rsv[USIM_STK_RCV_DATA_LEN_TWO];
    uint8_t              *bearer;
} usim_stk_bearer_description;

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif


#endif