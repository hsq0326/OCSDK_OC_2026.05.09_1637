/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef LIB_SOC_RADIO_TYPES_H
#define LIB_SOC_RADIO_TYPES_H

#include "soc_utils.h"
#include "soc_types.h"
#include "soc_ret.h"

/** @addtogroup libSOC_RADIO
 * @{
 **/
/*
 * APN: <Network Identifier>[.<Operator Identifier>]
 * <Network Identifier>: upto 63 octets
 * <Operator Identifier> = mnc<MNC>.mcc<MCC>.gprs
 * <MNC> = 3 digits
 * <MCC> = 3 digits
 */
#define EXT_MAX_APN_SIZE                  101
#define EXT_CGAUTH_MAX_USERNAME_LEN       61
#define EXT_CGAUTH_MAX_PASSWORD_LEN       61
#define EXT_MAX_EARFCN_NUM_PER_PLMN       10
#define EXT_MAX_PLMN_NUM                  10
#define EXT_PLMN_ID_LEN                   3
#define EXT_MAX_CID                       10
#define EXT_NSLPI_UNDEFINED               255
#define EXT_MAX_PLMN_LIST_NUM             7
#define EXT_CIPCA_WITHOUT_PDN_VALUE       0xFF
#define EXT_DATA_SENT_DATA_SEQ_INVALID    0
#define EXT_NQSOS_SEQ_NUM                 32
#define EXT_MAX_SOCKET_NUM                7
#define EXT_MIN_SOCKET_SEQ                0
#define EXT_MAX_DNS_SERVER_ADDR_NUM       6
#define EXT_CPSMS_UNUSED_TIME_VALUE       0xFFFF
#define EXT_EDRX_AND_PTW_INVALID_FLAG     0xFF
#define EXT_E_UTRAN_WB_S1                 4
#define EXT_E_UTRAN_NB_S1                 5
#define EXT_INVALID_T3324_T3412_EXT_VALUE 0xFFFF
#define EXT_IP_ADDR_LEN                   16
/*
 * MTU sizes
 * This will be replaced by a call to get MTU sizes from the Protocol Core
 *
 * 24.301 6.6.4.2 The recommended maximum size for link MTU is 1358 octets to prevent fragmentation
 * in the backbone network (see 3GPP TS 23.060 [74]). Depending on the network configuration,
 * setting link MTU size to a value larger than 1358 octets
 * could lead to inefficient core network implementation due to fragmentation.
 */
#define EXT_IP_MTU_SIZE    1358
#define EXT_NONIP_MTU_SIZE 1358

/* Value set to indicate there are currently no power readings (e.g. because we're not on a cell). */
#define EXT_UE_STATS_INVALID_POWER  EXT_S16_MIN
#define EXT_UE_STATS_INVALID_UNIT32 EXT_U32_MAX
#define EXT_UE_STATS_INVALID_UNIT16 EXT_U16_MAX
#define EXT_UE_STATS_INVALID_UNIT8  EXT_U8_MAX

/**
 * @brief PDN Type: IPv4, IPv6 or Dual
 */
typedef enum {
    SOC_PDN_TYPE_INVALID = 0x0,
    SOC_PDN_TYPE_IPV4 = 0x1,
    SOC_PDN_TYPE_IPV6 = 0x2,
    SOC_PDN_TYPE_IPV4V6 = 0x3,
    SOC_PDN_UNUSED = 0x4, /* shall be interpreted as "IPv6" if received by the network */
    SOC_PDN_TYPE_NON_IP = 0x5
} soc_pdn_type;

typedef enum {
    SOC_PDP_AUTH_PROTO_NONE = 0, /* NONE */
    SOC_PDP_AUTH_PROTO_PAP = 1,  /* PAP */
    SOC_PDP_AUTH_PROTO_CHAP = 2, /* CHAP */
    SOC_PDP_AUTH_PROTO_PAP_FIRST = 3, /* PAP优先，CHAP次选 */
} soc_pdp_auth_proto;

typedef enum {
    SOC_AUTOCONNECT_FUNCTION,
    SOC_NAS_SIM_POWER_SAVING_ENABLE,
    SOC_RPM_FUNCTION,
    SOC_SYNC_TIME_PERIOD,
    SOC_IPV6_GET_PREFIX_TIME,
    SOC_PCO_TYPE,
    SOC_T3324_T3412_EXT_CHANGE_REPORT,
#ifdef ENABLE_SMS
    SOC_SUPPORT_SMS,
#endif
    SOC_RADIO_HPPLMN_SEARCH_ENABLE,
    SOC_POWER_OFF_GUARD_TIME,
    SOC_HEAD_COMPRESS,
    SOC_SEMI_PERSISTENT_SCHEDULING,
    SOC_CELL_RESELECTION,
    SOC_AC_BARRING_CHECK_SKIPPING,
    SOC_CONNECTED_MEASUREMENTS,
    SOC_DISABLE_PDCP_DISCARD,
    SOC_SINR_BASED_RESELECTION,
    SOC_NCONFIG_FUNCTION_NUM
} soc_nconfig_function;

typedef struct {
    uint8_t plmn[EXT_PLMN_ID_LEN];
    uint8_t plmn_state;
} soc_plmn_info;

#define EXT_UE_CELL_INFO_VERSION    2
#define EXT_UE_MAX_CELL_INFO_NUM    10
#define EXT_UE_MAX_NUM_INTER_FREQ   8
typedef struct {
    uint8_t version;
    bool primary_cell;
    bool valid;
    uint16_t pci;
    uint32_t earfcn;
    int16_t rsrp;
    int16_t rsrq;
    int16_t rssi;
    int16_t snr;
    int16_t srxlev;
} soc_ue_cell_info;

#define UE_STATS_MAX_STORED_CELL_INFO_NUM  20
#define UE_STATS_MAX_STORED_PLMN_NUM     6
typedef struct {
    uint8_t        num_plmns;
    osal_plmn_id   plmn_list[UE_STATS_MAX_STORED_PLMN_NUM];
} soc_ue_plmn_list;

typedef struct {
    bool        is_tdd;
    uint8_t     dl_bandwidth;
    uint32_t    earfcn;
    uint16_t    pci;
    uint16_t    tac;
    uint32_t    cell_id;
    uint16_t    freq_band_indicator;
    int16_t     rsrp;
    int16_t     rsrq;
    int16_t     rssi;
    int16_t     snr;
    int16_t     srxlev;
    soc_ue_plmn_list plmn_info_list;
} soc_ue_cell_sib1_info;

typedef struct {
    uint8_t dl_bandwidth;
} soc_ue_scell_mib_info;

typedef struct {
    bool is_tdd;
    uint16_t freq_band_ind;
    uint32_t cell_id;
} soc_ue_scell_sib1_info;

typedef struct {
    uint8_t ul_bandwidth;
} soc_ue_scell_sib2_info;

typedef struct {
    uint8_t  cell_resel_priority;
    uint8_t  s_non_intra_search;
    uint8_t thresh_serving_low;
    uint8_t s_intra_search;
} soc_ue_scell_sib3_info;

typedef struct {
    uint32_t earfcn;
    uint8_t thresh_x_low;
    uint8_t thresh_x_high;
    uint8_t cell_resel_priority;
} soc_ue_scell_sib5_info;

typedef struct {
    uint8_t inter_num;
    soc_ue_scell_sib5_info inter_freq_info[EXT_UE_MAX_NUM_INTER_FREQ];
} soc_ue_scell_sib5_info_list;

typedef struct {
    soc_ue_scell_mib_info       mib;
    soc_ue_scell_sib1_info      sib1;
    soc_ue_scell_sib2_info      sib2;
    soc_ue_scell_sib3_info      sib3;
    soc_ue_scell_sib5_info_list sib5;
} soc_ue_scell_info;

typedef struct {
    int16_t rsrp;
    int16_t rsrq;
    int16_t rssi;
    int16_t snr;
} soc_ue_cell_radio_info;

typedef struct {
    bool                    is_tdd;
    uint16_t                mcc;
    uint16_t                mnc;
    uint8_t                 mnc_len;
    uint16_t                pci;
    uint16_t                band;
    uint16_t                tac;
    uint32_t                earfcn;
    uint32_t                cell_id;
    soc_ue_cell_radio_info  radio_info;
} soc_ue_pcell_info;

typedef struct {
    uint32_t cell_id;
    uint16_t tac;
    uint16_t freq_band_indicator;
    soc_ue_plmn_list plmn_info_list;
} soc_ue_ncell_sib1_info;

typedef struct {
    uint32_t earfcn;
    uint16_t pci;
    int16_t rsrp;
    int16_t rsrq;
    int16_t srxlev;
    uint8_t cell_resel_priority;
    uint8_t s_non_intra_search;
    uint8_t thresh_serving_low;
    uint8_t s_intra_search;
    bool is_details_valid;
    soc_ue_ncell_sib1_info details;
} soc_ue_intra_ncell_info;

typedef struct {
    int8_t num_of_cells;
    soc_ue_intra_ncell_info intra_ncells[EXT_UE_MAX_CELL_INFO_NUM];
} soc_ue_intra_ncell_list;

typedef struct {
    uint32_t earfcn;
    uint16_t pci;
    int16_t rsrp;
    int16_t rsrq;
    int16_t srxlev;
    uint8_t thresh_x_low;
    uint8_t thresh_x_high;
    uint8_t cell_resel_priority;
    bool is_details_valid;
    soc_ue_ncell_sib1_info details;
} soc_ue_inter_ncell_info;

typedef struct {
    int8_t num_of_cells;
    soc_ue_inter_ncell_info inter_ncells[EXT_UE_MAX_CELL_INFO_NUM];
} soc_ue_inter_ncell_list;

/* Make sure this is incremented for any change to structure */
#define EXT_PDP_CONTEXT_VERSION 3
#define EXT_MAX_APN_SIZE                  101
typedef struct {
    uint8_t version; /* structure version */
    soc_pdn_type pdp_type;
    uint8_t ebi; /* Used by +CGCONTRDP */
    uint8_t cid;
    uint8_t pcid;
    uint8_t h_comp;
    uint8_t d_comp;
    uint8_t nslpi;
    uint8_t secure_pco;
    uint8_t req_apn_len;
    uint8_t apn_nw_len;
    uint8_t request_type;
    uint8_t p_cscf_discovery;
    uint8_t req_apn[EXT_MAX_APN_SIZE];
    uint8_t apn_nw[EXT_MAX_APN_SIZE];
    bool    is_cplane_cntx;
    bool    im_cn_signalling;
    uint16_t  serv_plmn_ctrl_rate_count;
} soc_pdp_context;

/* Make sure this is incremented for any change to structure */
#define EXT_CGAUTH_PARAM_VERSION 1
typedef struct {
    uint8_t version; /* structure version */
    uint8_t auth_prot;
    uint8_t login_len;
    uint8_t password_len;
    uint8_t login[EXT_CGAUTH_MAX_USERNAME_LEN];
    uint8_t password[EXT_CGAUTH_MAX_PASSWORD_LEN];
} soc_cgauth_param;


/*
 * soc_ue_stats structure.
 * This structure is versioned. The version number must be checked before use. The
 * structure is inly valid if the version and UE_STATS_VERSION match.
 *
 * Make sure this is incremented for any change to structure, and is in sync with ue_stats.c
 */
#define EXT_UE_STATS_VERSION 8

typedef struct {
    uint16_t version;       /* structure version: will increment on any change. */
    uint16_t pci;           /* physical cell id */
    int32_t signal_power;   /* Signal power: <signal power in centibels> */
    int32_t total_power;    /* Total power: <total power in centibels> */
    uint32_t cell_id;       /* Cell ID:<last cell ID> */
    int32_t snr;            /* snr */
    uint32_t earfcn;        /* earfcn of serving cell */
    int32_t rsrq;           /* rsrq */
    uint8_t current_band;   /* band of serving cell */
    uint32_t rlc_ul_bler;   /* RLC UL throughput bler */
    uint32_t rlc_dl_bler;   /* RLC DL throughput bler */
    uint32_t mac_ul_bler;   /* MAC UL throughput bler */
    uint32_t mac_dl_bler;   /* MAC DL throughput bler */
    uint32_t ll1_transmitted_bytes;
    uint32_t ll1_received_bytes;
    uint16_t total_tb_tx;
    uint16_t total_tb_rx;
    uint16_t total_tb_retx;
    uint16_t total_harq_nack_received;
    uint32_t rlc_ul_data_rate; /* RLC UL throughput */
    uint32_t rlc_dl_data_rate; /* RLC DL throughput */
    uint32_t mac_ul_data_rate; /* MAC UL throughput */
    uint32_t mac_dl_data_rate; /* MAC DL throughput */
    int32_t tx_power;  /* lastet tx power, in cB. */
    uint64_t tx_power_timestamp;  /* the rtc timestamp of lastet tx power, in counts. */
} soc_ue_stats;

typedef enum {
    SOC_PLMN_MODE_AUTOMATIC = 0,
    SOC_PLMN_MODE_MANUAL,
    SOC_PLMN_MODE_DEREGISTER,
    SOC_PLMN_MODE_SET_FORMAT,
    SOC_PLMN_MODE_REGISTER_MANUAL_AUTO
} soc_plmn_mode;

typedef enum {
    SOC_CELL_TYPE_INVALID = 0,
    SOC_CELL_TYPE_EARFCN_PCI,
    SOC_CELL_TYPE_CGI
} soc_cell_type;

typedef enum {
    SOC_EMM_CAUSE_INFO_IMSI_UNKNOWN_IN_HSS = 2,
    SOC_EMM_CAUSE_INFO_ILLEGAL_UE = 3,
    SOC_EMM_CAUSE_INFO_IMEI_NOT_ACCEPTED = 5,
    SOC_EMM_CAUSE_INFO_ILLEGAL_ME = 6,
    SOC_EMM_CAUSE_INFO_EPS_SERVICES_NOT_ALLOWED = 7,
    SOC_EMM_CAUSE_INFO_EPS_AND_NON_EPS_SERVICES_NOT_ALLOWED = 8,
    SOC_EMM_CAUSE_INFO_UE_ID_NOT_DERIVED_BY_NETWORK = 9,
    SOC_EMM_CAUSE_INFO_IMPLICITLY_DETACHED = 10,
    SOC_EMM_CAUSE_INFO_PLMN_NOT_ALLOWED = 11,
    SOC_EMM_CAUSE_INFO_TRACKING_AREA_NOT_ALLOWED = 12,
    SOC_EMM_CAUSE_INFO_ROAMING_NOT_ALLOWED_IN_THIS_TAI = 13,
    SOC_EMM_CAUSE_INFO_EPS_SERVICES_NOT_ALLOWED_IN_THIS_PLMN = 14,
    SOC_EMM_CAUSE_INFO_NO_SUITABLE_CELLS_IN_TAI = 15,
    SOC_EMM_CAUSE_INFO_MSC_TEMPORARILY_NOT_ACCEPTABLE = 16,
    SOC_EMM_CAUSE_INFO_NETWORK_FAILURE = 17,
    SOC_EMM_CAUSE_INFO_CS_DOMAIN_NOT_AVAILABLE = 18,
    SOC_EMM_CAUSE_INFO_ESM_FAILURE = 19,
    SOC_EMM_CAUSE_INFO_MAC_FAILURE = 20,
    SOC_EMM_CAUSE_INFO_SYNC_FAILURE = 21,
    SOC_EMM_CAUSE_INFO_CONGESTION = 22,
    SOC_EMM_CAUSE_INFO_UE_SECURITY_CAPABILITIES_MISMATCH = 23,
    SOC_EMM_CAUSE_INFO_UE_SECURITY_MODE_REJECTED_UNSPECIFIED = 24,
    SOC_EMM_CAUSE_INFO_NOT_AUTHORISED_FOR_THIS_CSG = 25,
    SOC_EMM_CAUSE_INFO_NON_EPS_AUTH_UNACCEPTABLE = 26,
    SOC_EMM_CAUSE_INFO_REQUESTED_SERVICE_NOT_AUTHORISED_IN_THIS_PLMN = 35,
    SOC_EMM_CAUSE_INFO_CS_SERVICES_TEMPORARILY_NOT_AVAILABLE = 39,
    SOC_EMM_CAUSE_INFO_NO_EPS_BEARER_CONTEXT_ACTIVATED = 40,
    SOC_EMM_CAUSE_INFO_SEVERE_NETWORK_FAILURE = 42,
    SOC_EMM_CAUSE_INFO_SEMANTICALLY_INCORRECT_MSG = 95,
    SOC_EMM_CAUSE_INFO_INVALID_MANDATORY_INFORMATION = 96,
    SOC_EMM_CAUSE_INFO_MSG_TYPE_NON_EXISTENT_OR_NOT_IMPLEMENTED = 97,
    SOC_EMM_CAUSE_INFO_MSG_TYPE_NOT_COMPATIBLE_WITH_PROTOCOL_STATE = 98,
    SOC_EMM_CAUSE_INFO_IE_TYPE_NON_EXISTENT_OR_NOT_IMPLEMENTED = 99,
    SOC_EMM_CAUSE_INFO_CONDITIONAL_IE_ERROR = 100,
    SOC_EMM_CAUSE_INFO_MSG_NOT_COMPATIBLE_WITH_PROTOCOL_STATE = 101,
    SOC_EMM_CAUSE_INFO_UNSPECIFIED_PROTOCOL_ERROR = 102,
    SOC_EMM_CAUSE_INFO_PROTOCOL_ERROR_UNSPECIFIED = 111,
    SOC_EMM_CAUSE_INFO_UNKNOWN = 255 /* this is not in spec */
} soc_emm_cause_info;

typedef enum {
    SOC_PIN_COMMAND_VERIFY = 0,
    SOC_PIN_COMMAND_CHANGE,
    SOC_PIN_COMMAND_ENABLE,
    SOC_PIN_COMMAND_DISABLE,
    SOC_PIN_COMMAND_UNBLOCK
} soc_pin_cmd;

typedef enum {
    SOC_DNS_SERVER_IPV4_ADDR_REQUEST,
    SOC_DNS_SERVER_IPV6_ADDR_REQUEST,
    SOC_NUM_PDP_CONTEXT_DYNAMIC_PARAM
} soc_pdp_context_dynamic_param;

typedef enum {
    SOC_CPSMS_MODE_DISABLE,
    SOC_CPSMS_MODE_ENABLE,
    SOC_CPSMS_MODE_DISABLE_AND_RESET
} soc_cpsms_mode;

typedef enum {
    SOC_CEDRXS_PTW_MODE_DISABLE,
    SOC_CEDRXS_PTW_MODE_ENABLE,
    SOC_CEDRXS_PTW_MODE_ENABLE_UNSOLICITED,
    SOC_CEDRXS_PTW_MODE_DISABLE_AND_RESET,
} soc_cedrxs_ptw_mode;

typedef enum {
    SOC_CIOT_EPS_OPT_DISABLE_REPORTING = 0,
    SOC_CIOT_EPS_OPT_ENABLE_REPORTING,
    SOC_CIOT_EPS_OPT_DISABLE_REPORTING_AND_RESET = 3,
} soc_ciot_eps_opt_reporting;

typedef enum {
    SOC_CIOT_EPS_OPT_NO_SUPPORT = 0,
    SOC_CIOT_EPS_OPT_SUPPORT_CP,
    SOC_CIOT_EPS_OPT_SUPPORT_UP,
    SOC_CIOT_EPS_OPT_SUPPORT_CP_UP,
    SOC_CIOT_EPS_OPT_SUPPORT_INVALID,
} soc_ciot_eps_opt_support;

typedef enum {
    SOC_CIOT_EPS_OPT_NO_PREFERENCE = 0,
    SOC_CIOT_EPS_OPT_PREFERENCE_CP,
    SOC_CIOT_EPS_OPT_PREFERENCE_UP,
    SOC_CIOT_EPS_OPT_PREFERENCE_INVALID,
} soc_ciot_eps_opt_preference;

#define EXT_TFT_CONTEXT_VERSION 2

typedef struct {
    uint8_t pfi;
    uint8_t eval_prec;
    uint8_t dir;
    bool dir_present;
    bool tos_tc_present;
    bool proto_no_nh_present;
    bool addr_subnet_present;
    bool src_port_range_present;
    bool dest_port_range_present;
    bool spi_present;
    bool flow_label_present;
    /* 2 means the type accounts for two byte */
    uint8_t tos_tc[2];
    uint8_t proto_no_nh;
    uint8_t addr_subnet_type;
    uint8_t addr_subnet_addr[EXT_IP_ADDR_LEN];
    uint8_t addr_subnet_mask[EXT_IP_ADDR_LEN];
    /* 2 means the range from range[A] to range [B] */
    uint16_t src_port_range[2];
    /* 2 means the range from range[A] to range [B] */
    uint16_t dest_port_range[2];
    uint32_t spi;
    uint32_t flow_label;
} soc_tft_context;

/*
 * soc_reg_status structure.
 * Make sure the version is incremented for any change to structure, and is checked
 */
#define EXT_REG_STATUS_VERSION 1

typedef struct {
    uint8_t version; /* structure version */
    uint8_t state;
    uint16_t tac;
    uint32_t ci;
    bool reject_flag;
    soc_emm_cause_info reject_cause;
    uint16_t active_time;
    uint16_t periodic_tau;
    bool cell_change;
} soc_reg_status;

/*
 * soc_drx_status structure.
 */
typedef struct {
    uint8_t mode;                /**< RRC Connection Mode. 1: IDLE and camped on a cell, 2: CONNECTED,
                                      3: IDLE but out-of-coverage, e.g. Powered off/searching for a cell/in PSM */
    bool idle_drx_cycle_present; /**< Indicates if idle DRX cycle is present */
    uint16_t idle_drx_cycle;     /**< Idle DRX cycle for paging receiving. 32/64/128/256/512 rf */
    bool cdrx_cfg_present;       /**< Indicates if connected DRX params are present. Remaining fields in this
                                      structure are only valid if true */
    uint16_t inactivity_timer;   /**< Connected DRX inactivity timer. Range 1..2560 psf */
    uint16_t retrans_timer;      /**< Connected DRX retransmission timer. Range 1..33 psf */
    uint32_t drx_start_offset;   /**< Connected DRX Start Offset value in subframes. Range 0..long_drx_cycle-1 */
    uint32_t long_drx_cycle;     /**< Connected DRX Cycle. Range 10..10240 sf */
    uint16_t on_duration_timer;  /**< Connected DRX on duration timer. Range 1..200 psf */
} soc_drx_status;

/*
 * soc_edrx_status structure.
 * Make sure the version is incremented for any change to structure, and is checked
 */
#define EXT_EDRX_STATUS_VERSION 1

typedef struct {
    uint8_t version; /* structure version */
    uint8_t act_type;
    uint8_t req_edrx_value;
    uint8_t nw_provided_edrx_value;
    uint8_t paging_time_window;
    uint8_t req_paging_time_window;
} soc_edrx_status;

typedef enum {
    SOC_PDP_CONTEXT_REPORT_DEACTIVATE_RESULT,
    SOC_PDP_CONTEXT_REPORT_ACTIVATE_RESULT
} soc_pdp_context_report_result_state;

typedef enum {
    SOC_PDP_CONTEXT_REPORT_RESULT_OK,
    SOC_PDP_CONTEXT_REPORT_RESULT_NO_CONTEXT_DEFINED,
    SOC_PDP_CONTEXT_REPORT_RESULT_CONTEXT_NOT_ACTIVE,
    SOC_PDP_CONTEXT_REPORT_RESULT_CONTEXT_ALREADY_ACTIVE,
    SOC_PDP_CONTEXT_REPORT_RESULT_RESOURCE_ERROR,
    SOC_PDP_CONTEXT_REPORT_RESULT_LOCAL_REJECT,
    SOC_PDP_CONTEXT_REPORT_RESULT_APN_ERROR,
    SOC_PDP_CONTEXT_REPORT_RESULT_APN_BACKOFF_RUNNING,
    SOC_PDP_CONTEXT_REPORT_RESULT_IPV4_ONLY,
    SOC_PDP_CONTEXT_REPORT_RESULT_IPV6_ONLY,
    SOC_PDP_CONTEXT_REPORT_RESULT_IP_ONLY,
    SOC_PDP_CONTEXT_REPORT_RESULT_NON_IP_ONLY,
    SOC_PDP_CONTEXT_REPORT_RESULT_SINGLE_IP_ONLY,
    SOC_PDP_CONTEXT_REPORT_RESULT_SERVICE_ERROR,
    SOC_PDP_CONTEXT_REPORT_RESULT_MAX_CONN_REACHED,
    SOC_PDP_CONTEXT_REPORT_RESULT_REACTIVATION_REQUESTED,
    SOC_PDP_CONTEXT_REPORT_RESULT_LAST_PDN_DISC_NOT_ALLOWED,
    SOC_PDP_CONTEXT_REPORT_RESULT_FAILED,
    SOC_PDP_CONTEXT_REPORT_RESULT_NSLPI_OVERRIDE_NOT_ALLOWED,
    SOC_PDP_CONTEXT_REPORT_RESULT_ATTACHING,
    SOC_PDP_CONTEXT_REPORT_RESULT_BEARER_NOT_EXIT,
} soc_pdp_context_report_result;

typedef enum {
    SOC_UICC_FREE,
    SOC_UICC_RESTART,
} soc_uicc_status;

/* Make sure this is incremented for any change to structure */
#define EXT_SIM_ACCESS_PARAM_VERSION 1
#define EXT_SIM_DATA_MAX_LEN  261
typedef struct {
    uint8_t version; /* structure version */
    uint8_t info;    /* used for channel number in command and result in response */
    /* used for command to UICC and response from UICC */
    uint16_t len;
    uint8_t data[EXT_SIM_DATA_MAX_LEN];
} soc_sim_access_param;

#define EXT_MAX_PATH_SIZE      10 /* 5 levels file path * 2 */
#define EXT_MAX_CRSM_DATA_SIZE 255
typedef struct {
    bool p1_p2_p3_valid;
    uint8_t type;
    uint8_t path_len;
    uint8_t data_len;
    uint16_t p1;
    uint16_t p2;
    uint16_t p3;
    uint16_t file_id;
    uint8_t path_id[EXT_MAX_PATH_SIZE];
    uint8_t data[EXT_MAX_CRSM_DATA_SIZE];
} soc_crsm_command;

typedef enum {
    SOC_SOCKET_OR_CID_STATUS_AVAILABLE = 0,
    SOC_SOCKET_OR_CID_STATUS_NOT_EXIST,
    SOC_SOCKET_OR_CID_STATUS_FLOW_CONTROL,
    SOC_SOCKET_OR_CID_STATUS_BACK_OFF,
    SOC_SOCKET_OR_CID_STATUS_PS_DATA_OFF,
    SOC_SOCKET_OR_CID_STATUS_TCP_CLOSING,
} soc_socket_or_cid_status;

typedef enum {
    SOC_NO_BACKOFF_TIMER_RUNNING = 0,
    SOC_BACKOFF_TIMER_BI,
    SOC_BACKOFF_TIMER_T3448,
    SOC_BACKOFF_TIMER_T3447,
    SOC_BACKOFF_TIMER_T3346,
    SOC_BACKOFF_TIMER_T3396,
} soc_backoff_timer;

typedef struct {
    uint8_t plmn[EXT_PLMN_ID_LEN];
    uint8_t number_earfcn;
    uint32_t earfcns[EXT_MAX_EARFCN_NUM_PER_PLMN];
} soc_plmn_earfcn_mapping_item;

typedef struct {
    uint8_t number_item;
    soc_plmn_earfcn_mapping_item item[EXT_PLMN_ID_LEN];
} soc_plmn_earfcn_mapping;

/* Do NOT modify! needs to be the same as the one defined in rrc_search_types.h */
#define EXT_MAX_NUM_LOCKED_EARFCNS  10
#define EXT_MAX_NUM_LOCKED_CELL     1

typedef enum {
    SOC_EARFCN_LOCKING_MODE_NONE,
    SOC_EARFCN_LOCKING_MODE_EARFCN,
    SOC_EARFCN_LOCKING_MODE_EARFCN_PCI,
    SOC_EARFCN_LOCKING_MODE_EARFCN_NON_EXCLUSIVE
} soc_earfcn_locking_mode;

typedef struct {
    soc_earfcn_locking_mode mode;
    uint8_t  num_earfcns;
    uint16_t pci;
    uint32_t earfcn[EXT_MAX_NUM_LOCKED_EARFCNS];
} soc_earfcn_locking_status;

typedef enum {
    SOC_BIP_STATE_DEINIT      = 0x0,  /* BIP FSM is in Deinit state, at power ON or due to Power down */
    SOC_BIP_STATE_NAS_BUSY    = 0x1,  /* BIP FSM is unavailable as NAS is Busy */
    SOC_BIP_STATE_IDLE        = 0x02, /* BIP is in IDLE state, awaiting UICC commands */
    SOC_BIP_STATE_IDLE_NO_DEF_PDN = 0x03, /* BIP is IDLE state, with No Default PDN */
    SOC_BIP_STATE_IDLE_AWAIT_DATA = 0x04, /* BIP is IDLE state, Awaiting User Data to Open channel */
    SOC_BIP_STATE_CHAN_INITIATING = 0x05, /* BIP Channel has been initiated, and awaiting response results */
    SOC_BIP_STATE_CHAN_CONNECTED  = 0x06, /* BIP Channel is successfully established */
    SOC_BIP_STATE_CHAN_DEACTIVATING = 0x07, /* BIP Channel Deactivation is under progress */
    SOC_BIP_STATE_CHAN_CONN_PDN_UNAVAIL = 0x08, /* BIP Channel is connected, however PDN is temp. unavailable */
    SOC_BIP_STATE_CHAN_WAIT_TCP_CONN_RESULT = 0x09, /* BIP Channel is waiting for tcp connection result */
} soc_bip_state;

typedef struct {
    bool enabled; /* structure version */
    soc_pdn_type pdn_type;
    uint8_t apn_len;
    uint8_t apn[EXT_MAX_APN_SIZE];
} soc_roaming_config;

typedef struct {
    uint8_t   cntx_id;
    uint8_t   pdn_type;
    uint16_t  data_ip_length;
    bool new_ipv4_link_mtu;
    uint16_t  ipv4_link_mtu;
    uint8_t*  data_ip;
} soc_set_ip_req_msg;

typedef struct {
    uint16_t  ptr_len; /* 当前模块处理后的数据长度，对于IP数据，ptr=pbuf->len */
    uint16_t  buf_len;
    uint8_t   *ptr;    /* 当前模块数据指针指向地址，对于IP数据，ptr=pbuf->payload，NON-IP/SMS，ptr指向SMS送来的数据结构 */
    uint8_t   *ptr_free;
} data_node_t;

typedef struct {
    data_node_t data;
    uint8_t cid;
} ul_data_node;

typedef struct {
    data_node_t data;
    bool non_ack;
} ul_sms_data_node;
/** @} end of group libSOC_RADIO */
#endif /* LIB_SOC_RADIO_TYPES_H */
