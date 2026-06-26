/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef PROTOCOL_LTE_NAS_COMM_PUBLIC_GLOBAL_COMMON_TYPES_H
#define PROTOCOL_LTE_NAS_COMM_PUBLIC_GLOBAL_COMMON_TYPES_H

#include "soc_ret.h"
#include "l2_common.h"
#include "stack.h"

#define MAX_APN_LEN 101

#define MS_IN_1_SEC       1000
#define MS_IN_1_MIN       60000
#define MS_IN_1_DECIHOUR  360000
#define MS_IN_1_HOUR      3600000
#define MS_IN_15_MINS     (MS_IN_1_HOUR / 4)

#define MINS_IN_1_HOUR    60
#define MINS_IN_2_HOURS   120
#define SECS_IN_1_MIN     60

#define EMM_NAS_SECURE_MSG_SPACE    6   /* byte count for SECURE NAS Msg, before the plain msg starts */

#define EMM_ESM_DATA_SEQ_INVALID    0

#define ROHC_HEADER_PROTECT_LENGTH   10 /* NONIP data header change after ROHC compress */

#define EMM_K_NAS_SIZE           16
#define EMM_MAC_CODE_SIZE        4    /* Integrity protection part of a SECURE NAS MSG */

/* As per code NB-IOT Spec also EBI ranges from 5 to 15 so MAX NUM of EBI is 11 */
#define MS_MIN_EBI_VAL 5
#define MS_MAX_EBI_VAL 15
#define MS_MAX_NO_OF_EBI 11
#define TAF_MAX_NO_OF_CID (11)
#define EMM_MOVEMENT_5_BITS 5

#define PDCP_HLEN          1
#define ROHC_PROTECT_HLEN  10
#define ESM_HLEN           5
/* Pre alloc head for cpsr */
#define EMM_HLEN           12
/* For IP and NonIP data, transmit through ESM_DATA_TRANSPORT msg will consume L2_SRB1(1) + RRC(3) + EMM(6) + ESM(5)
 * + ROHC protect header(10), totally 25, less than transmit through CPSR(RRC not byte aligned, will be copied in RRC).
 * So we use CPSR condition as max pre alloc header length */
#define IP_NONIP_DATA_HLEN   (ROHC_PROTECT_HLEN + ESM_HLEN + EMM_HLEN)
#define UP_DATA_HLEN   (PDCP_HLEN + ROHC_PROTECT_HLEN)

#define RAI_TLEN           1
#define CPSR_MAX_TLEN      5
#define IP_NONIP_DATA_TLEN   (RAI_TLEN + CPSR_MAX_TLEN)

/* For SMS data, transmit through UPLINK_NAS_TRANSPORT msg will consume L2_SRB1(1) + RRC(3) + EMM(6 + 4),
 * totaly 14 bytes header, and CPSR max 5 bytes at tail */
#define SMS_DATA_HLEN      14
#define SMS_DATA_TLEN   (RAI_TLEN + CPSR_MAX_TLEN)

/**
 * @brief APN Field: length to delimit field
 */
typedef struct {
    uint8_t len;
    uint8_t apn[MAX_APN_LEN];
} nas_apn;

#define APN_PADDING   8  /* add to nas_apn len to get enough bytes to store len and APN array with padding */
#define MAX_ACL_APNS  5

#define SEC_HEADER_MASK          0x07
#define SET_TOP_3_BITS_MASK      0xE0
#define GET_TOP_3_BITS_MASK      0x07

/*
 * Supported Profiles
 */
typedef struct {
    bool profile0x0002;
    bool profile0x0003;
    bool profile0x0004;
    bool profile0x0006;
    bool profile0x0102;
    bool profile0x0103;
    bool profile0x0104;
} supported_rohc_profiles;

/* 3GPP 24.301, CR 2564, Change MAX number based on requirement, it could be up to 251 */
#define MAX_UE_ROHC_DATA_LEN 2 /* This is the maximum set up in the UE configuration */

#define MAX_ROHC_DATA_LEN 251 /* This is the maximum set as received from network */

/**
 * @brief  Enum describing Additional Header Compression Context Parameter Types
 */
typedef enum {
    ROHC_ADDIT_PROFILE_TYPE_NO_COMPRESSION = 0,
    ROHC_ADDIT_PROFILE_TYPE_UDP_IP_002     = 1,
    ROHC_ADDIT_PROFILE_TYPE_ESP_IP_003     = 2,
    ROHC_ADDIT_PROFILE_TYPE_IP_004         = 3,
    ROHC_ADDIT_PROFILE_TYPE_TCP_IP_006     = 4,
    ROHC_ADDIT_PROFILE_TYPE_UDP_IP_102     = 5,
    ROHC_ADDIT_PROFILE_TYPE_ESP_IP_103     = 6,
    ROHC_ADDIT_PROFILE_TYPE_IP_104         = 7,
    ROHC_ADDIT_PROFILE_TYPE_OTHER          = 8,
    ROHC_ADDIT_PROFILE_TYPE_SPARE          = 0xFF
} rohc_addit_profile_type;

typedef struct {
    rohc_addit_profile_type    profile_type;
    uint8_t                      len;
    uint8_t                      *params;
} rohc_addit_profile_data;

/* same data structure used for UE and network header compression configuration
 * for control plane
 */
typedef struct {
    bool                  rohc_info_present;      /*!< whether ROHC configuration present/supported */
    supported_rohc_profiles  supp_rohc_profiles;     /*!< Supported ROHC Profiles */
    uint16_t                   max_cid;                /*!< MAX CID value, as per 36.323 spec */
    rohc_addit_profile_data  addit_rohc_params;      /*!< Additional ROHC profile-specific information */
} cp_rohc_info;


#define NAS_DEFAULT_CID   0
#define NAS_MAX_CID       (MS_MAX_NO_OF_EBI - 1) /* numbered from 0 */
#define NAS_INVALID_CID   0xFF

#define SMCH_INVALID_EBI    0xFF

#define DATA_FLAGS_EXCEPTION_BIT          0x01
#define DATA_FLAGS_NAS_RAI_BIT_MASK       0x06
#define DATA_FLAGS_BIP_DATA_BIT           0x08
#define DATA_FLAGS_NON_IP_CP_ONLY_BIT     0x10
#define DATA_FLAGS_PING_PACKET            0x20
#define DATA_FLAGS_TCP_PACKET             0x40
#define DATA_FLAGS_REMAP_PACKET           0x80

/* 31.102 CR717 bit map of services in the 3GPP PS Data Off exempt list */
#define NAS_PSDO_SERVICE_NONE           0x00
#define NAS_PSDO_SERVICE_USSI           0x01
#define NAS_PSDO_SERVICE_MMTEL_VOICE    0x02
#define NAS_PSDO_SERVICE_MMTEL_VIDEO    0x04
#define NAS_PSDO_SERVICE_SSP_XCAP       0x08
#define NAS_PSDO_SERVICE_SMS_IP         0x10
#define NAS_PSDO_SERVICE_BIP            0x20
#define NAS_PSDO_SERVICE_DM_PS          0x40

/* 24.301 CR2763 When PS Data Off activated, need to indicate data to flush */
typedef enum {
    NAS_FLUSH_DATA_ALL = 0,
    NAS_FLUSH_DATA_NON_BIP,
    NAS_FLUSH_DATA_PING_PACKET,
    NAS_FLUSH_DATA_EXCEPTION
} nas_flush_data_type;

/**
 * @brief   Describes the possible Release Assistance Indication values.
 */
typedef enum {
    RELEASE_ASSISTANCE_UNKNOWN = 0,           /* no information available */
    RELEASE_ASSISTANCE_ULDL_NOT_EXPECTED = 1, /* No further UL or UL data transmission subsequent to the
                                               * UL data transmission is expected */
    RELEASE_ASSISTANCE_DL_EXPECTED = 2        /* Only a single DL data transmission and no further UL data
                                               * transmission subsequent to the UL data transmission is expected */
} release_assistance;

typedef enum {
    L3_EMM_NONE                          = 0x00,

    /* The following do not exist in spec but created for ease of use */
    L3_USER_PLANE_IP_PACKET              = 0x01,   /*  <->  */
    L3_EMM_SERVICE_REQ                   = 0x02,   /*  -->  */
    L3_EMM_UPLINK_ESM_DATA               = 0x03,   /*  -->  */
    L3_EMM_UPLINK_ESM                    = 0x04,   /*  -->  */

    /* The following are message types from 24.301 9.8 */
    L3_EMM_ATTACH_REQ                    = 0x41,   /*  -->  */
    L3_EMM_ATTACH_ACCEPT                 = 0x42,   /*  <--  */
    L3_EMM_ATTACH_COMPLETE               = 0x43,   /*  -->  */
    L3_EMM_ATTACH_REJECT                 = 0x44,   /*  <--  */
    L3_EMM_DETACH_REQ                    = 0x45,   /*  <->  */
    L3_EMM_DETACH_ACCEPT                 = 0x46,   /*  <->  */
    L3_EMM_TAU_REQ                       = 0x48,   /*  -->  */
    L3_EMM_TAU_ACCEPT                    = 0x49,   /*  <--  */
    L3_EMM_TAU_COMPLETE                  = 0x4A,   /*  -->  */
    L3_EMM_TAU_REJECT                    = 0x4B,   /*  <--  */
    L3_EMM_EXT_SERVICE_REQ               = 0x4C,   /*  -->  */
    L3_EMM_CONTROL_PLANE_SERVICE_REQ     = 0x4D,   /*  -->  */
    L3_EMM_SERVICE_REJECT                = 0x4E,   /*  <--  */
    L3_EMM_SERVICE_ACCEPT                = 0x4F,   /*  <--  */
    L3_EMM_GUTI_RE_ALLOC_CMD             = 0x50,   /*  <--  */
    L3_EMM_GUTI_RE_ALLOC_COMPLETE        = 0x51,   /*  -->  */
    L3_EMM_AUTH_REQ                      = 0x52,   /*  <--  */
    L3_EMM_AUTH_RSP                      = 0x53,   /*  -->  */
    L3_EMM_AUTH_REJ                      = 0x54,   /*  <--  */
    L3_EMM_ID_REQ                        = 0x55,   /*  <--  */
    L3_EMM_ID_RSP                        = 0x56,   /*  -->  */
    L3_EMM_AUTH_FAIL                     = 0x5C,   /*  -->  */
    L3_EMM_SECURITY_MODE_CMD             = 0x5D,   /*  <--  */
    L3_EMM_SECURITY_MODE_COMPLETE        = 0x5E,   /*  -->  */
    L3_EMM_SECURITY_MODE_REJ             = 0x5F,   /*  -->  */
    L3_EMM_STATUS                        = 0x60,   /*  <->  */
    L3_EMM_INFORMATION                   = 0x61,   /*  <--  */
    L3_EMM_DNLINK_NAS_TRANSPORT          = 0x62,   /*  <--  */
    L3_EMM_UPLINK_NAS_TRANSPORT          = 0x63,   /*  -->  */
    L3_EMM_CS_SERVICE_NOTIFICAITON       = 0x64,   /*  <--  */
    L3_EMM_DNLINK_GENERIC_NAS_TRANSPORT  = 0x68,   /*  <--  */
    L3_EMM_UPLINK_GENERIC_NAS_TRANSPORT  = 0x69,   /*  -->  */

    /* The following are message types from 36.509 6.x */
    L3_TEST_CLOSE_TEST_LOOP                 = 0x80,   /*  <--  */
    L3_TEST_CLOSE_TEST_LOOP_COMPLETE        = 0x81,   /*  -->  */
    L3_TEST_OPEN_TEST_LOOP                  = 0x82,   /*  <--  */
    L3_TEST_OPEN_TEST_LOOP_COMPLETE         = 0x83,   /*  -->  */
    L3_TEST_ACTIVATE_TEST_MODE              = 0x84,   /*  <--  */
    L3_TEST_ACTIVATE_TEST_MODE_COMPLETE     = 0x85,   /*  -->  */
    L3_TEST_DEACTIVATE_TEST_MODE            = 0x86,   /*  <--  */
    L3_TEST_DEACTIVATE_TEST_MODE_COMPLETE   = 0x87,   /*  -->  */
    L3_TEST_RESET_UE_POSITIONING_STORED     = 0x88,   /*  <--  */

    /* The following are message types from 24.301 9.8 */
    L3_ESM_ACTIVATE_EPS_DEF_BEARER_CONTEXT_REQ = 0xC1,   /*  <--  */
    L3_ESM_ACTIVATE_EPS_DEF_BEARER_CONTEXT_ACC = 0xC2,   /*  -->  */
    L3_ESM_ACTIVATE_EPS_DEF_BEARER_CONTEXT_REJ = 0xC3,   /*  -->  */
    L3_ESM_ACTIVATE_EPS_DED_BEARER_CONTEXT_REQ = 0xC5,   /*  <--  */
    L3_ESM_ACTIVATE_EPS_DED_BEARER_CONTEXT_ACC = 0xC6,   /*  -->  */
    L3_ESM_ACTIVATE_EPS_DED_BEARER_CONTEXT_REJ = 0xC7,   /*  -->  */
    L3_ESM_MODIFY_EPS_BEARER_CONTEXT_REQ       = 0xC9,   /*  <--  */
    L3_ESM_MODIFY_EPS_BEARER_CONTEXT_ACC       = 0xCA,   /*  -->  */
    L3_ESM_MODIFY_EPS_BEARER_CONTEXT_REJ       = 0xCB,   /*  -->  */
    L3_ESM_DEACTIVATE_EPS_BEARER_CONTEXT_REQ   = 0xCD,   /*  <--  */
    L3_ESM_DEACTIVATE_EPS_BEARER_CONTEXT_ACC   = 0xCE,   /*  -->  */
    L3_ESM_PDN_CONNECTIVITY_REQ                = 0xD0,   /*  -->  */
    L3_ESM_PDN_CONNECTIVITY_REJ                = 0xD1,   /*  <--  */
    L3_ESM_PDN_DISCONNECT_REQ                  = 0xD2,   /*  -->  */
    L3_ESM_PDN_DISCONNECT_REJ                  = 0xD3,   /*  <--  */
    L3_ESM_BEARER_RSRC_ALLOC_REQ               = 0xD4,   /*  -->  */
    L3_ESM_BEARER_RSRC_ALLOC_REJ               = 0xD5,   /*  <--  */
    L3_ESM_BEARER_RSRC_MOD_REQ                 = 0xD6,   /*  -->  */
    L3_ESM_BEARER_RSRC_MOD_REJ                 = 0xD7,   /*  <--  */
    L3_ESM_INFO_REQ                            = 0xD9,   /*  <--  */
    L3_ESM_INFO_RSP                            = 0xDA,   /*  -->  */
    L3_ESM_NOTIFICATION                        = 0xDB,   /*  <--  */
    L3_ESM_DUMMY                               = 0xDC,
    L3_ESM_STATUS                              = 0xE8,   /*  <->  */
    L3_ESM_DATA_TRANSPORT                      = 0xEB    /*  <->  */
} nas_msg_type;

/* Security header type + EMM PD */
typedef enum {
    EMM_NOT_SECURITY_PROTECTED                      = 0x07,
    EMM_INTG_PROT                                   = 0x17,
    EMM_INTG_PROT_AND_CIPHERED                      = 0x27,
    EMM_INTG_PROT_WITH_NEW_EPS_CONTEXT              = 0x37, /* only used by NW in SECURITY MODE COMMAND msg */
    EMM_INTG_PROT_AND_CIPHERED_WITH_NEW_EPS_CONTEXT = 0x47, /* only used by UE in SECURITY MODE COMPLETE msg */
    EMM_INTG_PROT_AND_PARTIALLY_CIPHERED            = 0x57,
    EMM_SERVICE_REQ_MSG_SECURITY_HDR                = 0xC7  /* only used by UE in SERVICE REQUEST msg */
} emm_sec_hdr_type;

/* Reject Causes */
typedef enum {
    EMM_CAUSE_OK                                               = 0,  /* this is not in spec, just made up */
    EMM_CAUSE_IMSI_UNKNOWN_IN_HSS                              = 2,
    EMM_CAUSE_ILLEGAL_UE                                       = 3,
    EMM_CAUSE_IMEI_NOT_ACCEPTED                                = 5,
    EMM_CAUSE_ILLEGAL_ME                                       = 6,
    EMM_CAUSE_EPS_SERVICES_NOT_ALLOWED                         = 7,
    EMM_CAUSE_EPS_AND_NON_EPS_SERVICES_NOT_ALLOWED             = 8,
    EMM_CAUSE_UE_ID_NOT_DERIVED_BY_NETWORK                     = 9,
    EMM_CAUSE_IMPLICITLY_DETACHED                              = 10,
    EMM_CAUSE_PLMN_NOT_ALLOWED                                 = 11,
    EMM_CAUSE_TRACKING_AREA_NOT_ALLOWED                        = 12,
    EMM_CAUSE_ROAMING_NOT_ALLOWED_IN_THIS_TAI                  = 13,
    EMM_CAUSE_EPS_SERVICES_NOT_ALLOWED_IN_THIS_PLMN            = 14,
    EMM_CAUSE_NO_SUITABLE_CELLS_IN_TAI                         = 15,
    EMM_CAUSE_MSC_TEMPORARILY_NOT_ACCEPTABLE                   = 16,
    EMM_CAUSE_NETWORK_FAILURE                                  = 17,
    EMM_CAUSE_CS_DOMAIN_NOT_AVAILABLE                          = 18,
    EMM_CAUSE_ESM_FAILURE                                      = 19,
    EMM_CAUSE_MAC_FAILURE                                      = 20,
    EMM_CAUSE_SYNC_FAILURE                                     = 21,
    EMM_CAUSE_CONGESTION                                       = 22,
    EMM_CAUSE_UE_SECURITY_CAPABILITIES_MISMATCH                = 23,
    EMM_CAUSE_UE_SECURITY_MODE_REJECTED_UNSPECIFIED            = 24,
    EMM_CAUSE_NOT_AUTHORISED_FOR_THIS_CSG                      = 25,
    EMM_CAUSE_NON_EPS_AUTH_UNACCEPTABLE                        = 26,
    EMM_CAUSE_REQUESTED_SERVICE_NOT_AUTHORISED_IN_THIS_PLMN    = 35,
    EMM_CAUSE_CS_SERVICES_TEMPORARILY_NOT_AVAILABLE            = 39,
    EMM_CAUSE_NO_EPS_BEARER_CONTEXT_ACTIVATED                  = 40,
    EMM_CAUSE_SEVERE_NETWORK_FAILURE                           = 42,
    EMM_CAUSE_SEMANTICALLY_INCORRECT_MSG                       = 95,
    EMM_CAUSE_INVALID_MANDATORY_INFORMATION                    = 96,
    EMM_CAUSE_MSG_TYPE_NON_EXISTENT_OR_NOT_IMPLEMENTED         = 97,
    EMM_CAUSE_MSG_TYPE_NOT_COMPATIBLE_WITH_PROTOCOL_STATE      = 98,
    EMM_CAUSE_IE_TYPE_NON_EXISTENT_OR_NOT_IMPLEMENTED          = 99,
    EMM_CAUSE_CONDITIONAL_IE_ERROR                             = 100,
    EMM_CAUSE_MSG_NOT_COMPATIBLE_WITH_PROTOCOL_STATE           = 101,
    EMM_CAUSE_PROTOCOL_ERROR_UNSPECIFIED                       = 111,

    EMM_CAUSE_CP_DATA_BACKOFF                                  = 254, /* this is not in spec, just made up */
    EMM_CAUSE_UNKNOWN                                          = 255  /* this is not in spec, just made up */
} emm_cause;

/* T3340 Causes */
typedef enum {
    EMM_T3440_CAUSE_NONE = 0,
    EMM_T3440_CAUSE_CASE_A,
    EMM_T3440_CAUSE_CASE_B,
    EMM_T3440_CAUSE_CASE_D,
    EMM_T3440_CAUSE_CASE_E,
    EMM_T3440_CAUSE_CASE_F,
    EMM_T3440_CAUSE_CASE_H
} emm_t3440_cause;

typedef enum {
    USIM_PIN1 = 0,
    USIM_PIN2,
    USIM_ADM,
    USIM_PUK1,
    USIM_PUK2,
    USIM_NUM_PINS,
    USIM_NO_PIN /* used for debug only */
} usim_pin;

typedef enum {
    PIN1_NEEDED = SOC_RET_SIM_PIN_REQUIRED,
    PUK1_NEEDED = SOC_RET_SIM_PUK_REQUIRED,
    PUK1_BLOCKED = SOC_RET_SIM_PUK_BLOCKED,
    ADM_NEEDED,        /* used for debug only */
    PIN_NO_NEED        /* used for debug only */
} usim_pin_status;

#define MAX_PIN_LEN   8

typedef struct {
    uint8_t len;
    uint8_t data[MAX_PIN_LEN];
} pin_puk_data;

/* DRB Types */
typedef struct {
    uint8_t          drb;    /*!< DRB-Identity */
    uint8_t          ebi;    /*!< eps-BearerIdentity */
    l2_rb_identity   rb_id;  /*!< internal radio bearer identity */
} drb_mapping;

/* Loop A Test Mode Data */
typedef struct {
    uint8_t       drb_id;
    uint16_t      ul_sdu_size;
} loop_a_drb_info;

typedef struct {
    uint8_t           no_of_drb;
    loop_a_drb_info lb_drb_info[MAX_DRB];
} loop_a_drb_list;

/**
 * @brief  NAS data structure in some of the following  messages
 */
typedef struct {
    bool  is_user_data; /*!< If data is user data， if true, NAS will process the data as zero copy
                                  before sending to AS */
    uint16_t   len;          /*!< valid data length */
    uint8_t    *ptr;         /*!< valid data ptr */
    uint8_t    *ptr_free;    /*!< memory allocated */
} nas_data_pdu;

typedef enum {
    PSM_STATE_NONE,
    PSM_STATE_NORMAL,
    PSM_STATE_ENHANCE
} psm_status_t;

typedef enum {
    PSM_MODE_NORMAL = 1, /* from AT set value */
    PSM_MODE_ENHANCE,
} psm_mode_t;

typedef enum {
    EMM_NO_PSM_TRIGGER = 0,
    EMM_MO_SMS_PSM_TRIGGER,
    EMM_UPLINK_SIG_DATA_PSM_TRIGGER,
    EMM_RAB_RE_ESTABLISH_REQ_PSM_TRIGGER,
    EMM_DETACH_REQ_PSM_TRIGGER,
    EMM_DEINIT_REQ_PSM_TRIGGER,
    MMC_PLMN_SELECTION_PSM_TRIGGER,
    EMM_CELL_SELECT_PSM_TRIGGER,
    EMM_T3402_EXPIRY_PSM_TRIGGER,
    EMM_T3412_EXPIRY_PSM_TRIGGER,
    EMM_PAGING_RESPONSE_PSM_TRIGGER,
    MMC_PLMN_SEARCH_PSM_TRIGGER,    /* only used for COPS=? background search */
    MMC_SEARCH_TIMER_EXPIRY_PSM_TRIGGER,
    EMM_T3245_T3247_EXPIRY_PSM_TRIGGER,
    EMM_TAU_PSM_TRIGGER,
} exit_psm_cause_t;

typedef enum {
    NO_ENTRY_PSM_TRIGGER,
    ACTIVE_TIMER_EXPIRY_TRIGGER,
    USER_REQUESTED_PSM_TRIGGER,
    OOS_ENTRY_PSM_TRIGGER,
} enter_psm_cause_t;

typedef struct {
    bool     psm_enhance_config;
    bool     wait_for_as_enter_psm_ind;
    bool     react_from_psm;
    bool     wait_rrc_activated;
    bool     detach_req_pend_in_psm;
    psm_status_t  psm_status;
    exit_psm_cause_t  psm_exit_action;
#ifdef UE_TYPE_LTE
    int16_t     delayed_ac_car_ind;     /* enhance PSM期间是否收到RRC_ACCESS_GRANT_IND */
#endif
} psm_mngmnt_info_t;

typedef enum {
    AS_DEACTIVATED = 0,
    AS_DEACTIVATING_POWER_SAVE,
    AS_DEACTIVATING_POWER_OFF,
    AS_ACTIVATING,
    AS_ACTIVATED
} as_state_t;

typedef enum {
    CON_STATE_IDLE,
    CON_STATE_CONNECTED,
} con_state_t;

typedef struct {
    bool rejected_flag;
    emm_cause cause;
} attach_reject_info;

#endif
