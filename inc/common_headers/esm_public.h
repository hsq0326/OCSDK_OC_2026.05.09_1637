/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_ESM_PUBLIC_H
#define HI2131_L3_NAS_ESM_PUBLIC_H

#include "nas_messages.h"
#include "util_sll.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

#define ESM_NULL 0
#define ESM_MAX_APN_NUM 100
#define ESM_NO_EBI_ASSIGNED 0x00 /*  No EPS Bearer Id */
#define ESM_MAX_SERV_RATE_CTRL_COUNT 0xFFFF

/* Max length of PDN address received from network
 * 1 byte PDN type + 8 bytes IPV6 address + 4 bytes IPV4 address
 */
#define MAX_PDN_LEN 13 /* Max length of PDN address received from network */

#define IPV4_ADDR_LEN             4  /* Full IPv4 address length */
#define IPV6_INT_ID_LEN           8  /* IPv6 interface identifier length */
#define IPV6_FULL_ADDR_LEN        16 /* Full IPv6 address length with prefix */
#define IPV6_PACKET_HEADER_LENGTH 40
#define FLOW_LABEL_LENGTH         3
#define IPSEC_SPI_LENGTH          4
#define IPV6_TYPE                 6
#define ESM_CP_INVALID_PROC_ID    (0xFFFF)
#define EQOS_BR_LEN               4
#define MAX_TFT_LEN 255 /* Max length of Traffic Flow template IE received from network */
#define MIN_TFT_LEN 1
#define MAX_P_CSCF_ADDR            3
#define ESM_MSISDN_MAX_LEN         10

/* 空口消息类型 */
typedef enum {
    /* 消息名称 */                                   /* 消息ID */   /* 备注 */
    NAS_ESMCN_MSG_TYPE_ACT_DEFLT_EPS_BEARER_CNTXT_REQ = 0xC1,      /* 缺省承载激活请求 1100  0001
                                                                      Activate default EPS bearer context request  */
    NAS_ESMCN_MSG_TYPE_ACT_DEFLT_EPS_BEARER_CNTXT_ACC = 0xC2,      /* 缺省承载激活接受 1100  0010
                                                                      Activate default EPS bearer context accept  */
    NAS_ESMCN_MSG_TYPE_ACT_DEFLT_EPS_BEARER_CNTXT_REJ = 0xC3,      /* 缺省承载激活拒绝 1100  0011
                                                                      Activate default EPS bearer context reject  */

    NAS_ESMCN_MSG_TYPE_ACT_DEDCT_EPS_BEARER_CNTXT_REQ = 0xC5,      /* 专用承载激活请求 1100  0101
                                                                      Activate default EPS bearer context request  */
    NAS_ESMCN_MSG_TYPE_ACT_DEDCT_EPS_BEARER_CNTXT_ACC = 0xC6,      /* 专用承载激活接受 1100  0110
                                                                      Activate default EPS bearer context accept  */
    NAS_ESMCN_MSG_TYPE_ACT_DEDCT_EPS_BEARER_CNTXT_REJ = 0xC7,      /* 专用承载激活拒绝 1100  0111
                                                                      Activate default EPS bearer context reject  */

    NAS_ESMCN_MSG_TYPE_MOD_EPS_BEARER_CNTXT_REQ       = 0xC9,      /* 承载修改请求 1100  1001
                                                                      Modify EPS bearer context request  */
    NAS_ESMCN_MSG_TYPE_MOD_EPS_BEARER_CNTXT_ACC       = 0xCA,      /* 承载修改接受 1100  1010
                                                                      Modify EPS bearer context accept  */
    NAS_ESMCN_MSG_TYPE_MOD_EPS_BEARER_CNTXT_REJ       = 0xCB,      /* 承载修改拒绝 1100  1011
                                                                      Modify EPS bearer context reject  */

    NAS_ESMCN_MSG_TYPE_DEACT_EPS_BEARER_CNTXT_REQ     = 0xCD,      /* 承载去激活请求 1100  1101
                                                                      Deactivate EPS bearer context request  */
    NAS_ESMCN_MSG_TYPE_DEACT_EPS_BEARER_CNTXT_ACC     = 0xCE,      /* 承载去激活接受 1100  1110
                                                                      Deactivate EPS bearer context accept  */

    NAS_ESMCN_MSG_TYPE_PDN_CONNECT_REQ                = 0xD0,      /* PDN连接请求 1101  0000   PDN connectivity request  */
    NAS_ESMCN_MSG_TYPE_PDN_CONNECT_REJ                = 0xD1,      /* PDN连接拒绝 1101  0001   PDN connectivity reject  */

    NAS_ESMCN_MSG_TYPE_PDN_DISCONNECT_REQ             = 0xD2,      /* PDN去连接请求 1101  0010   PDN disconnect request  */
    NAS_ESMCN_MSG_TYPE_PDN_DISCONNECT_REJ             = 0xD3,      /* PDN去连接拒绝 1101  0011   PDN disconnect reject  */

    NAS_ESMCN_MSG_TYPE_BEARER_RSRC_ALLOC_REQ          = 0xD4,      /* 承载资源分配请求 1101  0100
                                                                      Bearer resource allocation request  */
    NAS_ESMCN_MSG_TYPE_BEARER_RSRC_ALLOC_REJ          = 0xD5,      /* 承载资源分配拒绝 1101  0101
                                                                      Bearer resource allocation reject  */
    NAS_ESMCN_MSG_TYPE_BEARER_RSRC_MOD_REQ            = 0xD6,      /* 承载资源修改请求 1101  0110
                                                                      Bearer resource modification request */
    NAS_ESMCN_MSG_TYPE_BEARER_RSRC_MOD_REJ            = 0xD7,      /* 承载资源修改拒绝 1101  0111
                                                                      Bearer resource modification reject */

    NAS_ESMCN_MSG_TYPE_ESM_INFORMATION_REQ            = 0xD9,
    NAS_ESMCN_MSG_TYPE_ESM_INFORMATION_RSP            = 0xDA,

    NAS_ESMCN_MSG_TYPE_ESM_NOTIFICATION               = 0xDB,

    NAS_ESMCN_MSG_TYPE_ESM_DUMMY                      = 0xDC,

    NAS_ESMCN_MSG_TYPE_ESM_STATUS                     = 0xE8,

    NAS_ESMCN_MSG_TYPE_ESM_DATA_TRANSPORT             = 0xEB,

    NAS_ESMCN_MSG_TYPE_BUTT
} esm_msg_type;


typedef enum {
    /* local cause values for reporting internal errors */
    ESM_CAUSE_SUCCESS                                               =   0x00,
    ESM_CAUSE_ERROR                                                 =   0x01,
    ESM_CAUSE_LOCAL_CAUSE                                           =   0xA1,
    ESM_CAUSE_APN_CONGESTION_TIMER_RUNNING                          =   0xA2,
    ESM_CAUSE_APN_NOT_ALLOWED_IN_ACL                                =   0xA3,
    ESM_CAUSE_NSLPI_OVERRIDE_NOT_ALLOWED                            =   0xA4,
    ESM_CAUSE_NO_RESPONSE_FROM_NETWORK                              =   0xA5,
    ESM_CAUSE_REQ_TEMP_UNAVAIL                                      =   0xA6,
    ESM_CAUSE_COLLISION_WITH_DETACH                                 =   0xA7,
    ESM_CAUSE_EMM_CONGESTION_ERROR                                  =   0xA8,
    ESM_CAUSE_EMM_TEMP_NO_SERVICE                                   =   0xA9,
    ESM_CAUSE_EMM_NOT_REGISTERED                                    =   0xAA,
    ESM_CAUSE_EMM_REESTABLISHMENT                                   =   0xAB,
    ESM_CAUSE_PDN_IS_ACTIVATING                                     =   0xAC,
    ESM_CAUSE_NO_APN_CAN_USE                                        =   0xAD,
    ESM_CAUSE_INVALID                                               =   0xFF,

    /* From 24.301 9.9.4.4 */
    ESM_CAUSE_8_OPERATOR_DETERMINE_BARRING	                        =   0x08,
    ESM_CAUSE_26_INSUFFICIENT_RESOURCES	                            =   0x1A,
    ESM_CAUSE_27_UNKNOWN_OR_MISSING_APN                             =   0x1B,
    ESM_CAUSE_28_UNKNOWN_PDN_TYPE                                   =   0x1C,
    ESM_CAUSE_29_USER_AUTH_FAIL                                     =   0x1D,
    ESM_CAUSE_30_REQ_REJ_BY_SGW_OR_PGW                              =   0x1E,
    ESM_CAUSE_31_REQ_REJ_UNSPECITY                                  =   0x1F,
    ESM_CAUSE_32_SERVICE_OPTION_NOT_SUPPORT	                        =   0x20,
    ESM_CAUSE_33_REQ_SERVICE_NOT_SUBSCRIBED	                        =   0x21,
    ESM_CAUSE_34_SERVICE_OPTION_TEMP_OUT_ORDER                      =   0x22,
    ESM_CAUSE_35_PTI_ALREADY_IN_USED                                =   0x23,
    ESM_CAUSE_36_REGULAR_DEACTIVATION                               =   0x24,
    ESM_CAUSE_37_EPS_QOS_NOT_ACCEPT                                 =   0x25,
    ESM_CAUSE_38_NETWORK_FAILURE                                    =   0x26,
    ESM_CAUSE_39_REACTIVATION_REQUESTED                             =   0x27,
    ESM_CAUSE_40_FEATURE_NOT_SUPPORTED                              =   0x28,
    ESM_CAUSE_41_SEMANTIC_ERR_IN_TFT                                =   0x29,
    ESM_CAUSE_42_SYNTACTIC_ERR_IN_TFT                               =   0x2A,
    ESM_CAUSE_43_INVALID_EPS_BEARER_IDENTITY                        =   0x2B,
    ESM_CAUSE_44_SEMANTIC_ERR_IN_PACKET_FILTER                      =   0x2C,
    ESM_CAUSE_45_SYNCTACTIC_ERR_IN_PACKET_FILTER                    =   0x2D,
    ESM_CAUSE_46_BEARER_WITHOUT_TFT_ACT                             =   0x2E,
    ESM_CAUSE_47_PTI_MISMATCH                                       =   0x2F,
    ESM_CAUSE_49_LAST_PDN_DISCONN_NOT_ALLOWED                       =   0x31,
    ESM_CAUSE_50_PDNTYPE_IPV4_ONLY_ALLOWED                          =   0x32,
    ESM_CAUSE_51_PDNTYPE_IPV6_ONLY_ALLOWED                          =   0x33,
    ESM_CAUSE_52_SINGLE_ADDR_BEARER_ONLY_ALLOWED	                =   0x34,
    ESM_CAUSE_53_ESM_INFORMATION_NOT_RECEIVED	                    =   0x35,
    ESM_CAUSE_54_PDN_CONNECTION_DOES_NOT_EXIST          	        =   0x36,
    ESM_CAUSE_55_SAME_APN_MULTI_PDN_CONNECTION_NOT_ALLOWED	        =   0x37,
    ESM_CAUSE_56_COLLISION_WITH_NETWORK_INITIATED_REQUEST	        =   0x38,
    ESM_CAUSE_57_PDN_TYPE_IPV4_IPV6_ONLY                            =   0x39,
    ESM_CAUSE_58_PDN_TYPE_NONIP_ONLY                                =   0x3A,
    ESM_CAUSE_59_UNSUPPORTED_QCI_VALUE                              =   0x3B,
    ESM_CAUSE_60_BEARER_HANDLING_NOT_SUPP                  	        =   0x3C,
    ESM_CAUSE_65_MAX_NUMBER_OF_EPS_BEARER_REACHED                   =   0x41,
    ESM_CAUSE_66_APN_NOT_SUPPORT_IN_CURRENT_RAT_AND_PLMN            =   0x42,
    ESM_CAUSE_81_INVALID_PTI_VALUE                                  =   0x51,
    ESM_CAUSE_95_SEMANTICALLY_INCORRECT_MESSAGE                     =   0x5F,
    ESM_CAUSE_96_INVALID_MANDATORY_INFORMATION                      =   0x60,
    ESM_CAUSE_97_MESSAGE_TYPE_NON_EXIST_OR_NOT_IMPLEMENTED          =   0x61,
    ESM_CAUSE_98_MESSAGE_TYPE_NOT_COMPATIBLE_WITH_PROT_STA          =   0x62,
    ESM_CAUSE_99_INFO_ELEMENT_NON_EXIST_OR_NOT_IMPLEMENTED          =   0x63,
    ESM_CAUSE_100_CONDITIONAL_IE_ERROR                              =   0x64,
    ESM_CAUSE_101_MESSAGE_NOT_COMPATIBLE_WITH_PROT_STA              =   0x65,
    ESM_CAUSE_111_PROTOCOL_ERROR                                    =   0x6F,
    ESM_CAUSE_112_APN_RESTRICTION_VAL_INCOMPATIBLE_WITH_ACT_BEARER  =   0x70,
    ESM_CAUSE_113_MULT_ACCESS_PDN_NOT_ALLOWED                       =   0x71,
    ESM_CAUSE_200_MSG_TOO_SHORT                                     =   0xC8
} esm_cause;

typedef enum {
    NAS_ESM_MSG_NONE_IEI            = 0x00,
    NAS_ESM_MSG_NLLC_IEI            = 0x32,
    NAS_ESM_MSG_PDN_IEI             = 0x59,
	NAS_ESM_MSG_TFT_IEI             = 0x36,
	NAS_ESM_MSG_PCO_IEI             = 0x27,
	NAS_ESM_MSG_APN_IEI             = 0x28,
	NAS_ESM_MSG_EPS_QOS_IEI         = 0x5B,
	NAS_ESM_MSG_ESM_CAU_IEI         = 0x58,
	NAS_ESM_MSG_T3396_IEI           = 0x37,
	NAS_ESM_MSG_ESMTXFG_IEI         = 0xD0,
	NAS_ESM_MSG_DEV_PROPE_IEI       = 0xC0,
	NAS_ESM_MSG_BACKOFF_TIMER_IEI   = 0x37,
	NAS_ESM_MSG_HEADER_COM_IEI      = 0x66,
	NAS_ESM_MSG_REATTEMPT_IND_IEI   = 0x6B,
	NAS_ESM_MSG_SERV_PLMN_RATE_CTRL = 0x6E,
	NAS_ESM_MSG_E_PCO_IEI           = 0x7B,
	NAS_ESM_MSG_CP_ONLY_IND_IEI     = 0x90,
	NAS_ESM_MSG_DATA_CONTAIN_IEI    = 0x60,
    NAS_ESM_MSG_REL_ASS_IEI         = 0xF0,
    NAS_ESM_MSG_LINKED_EPS_IEI      = 0xFF
} esm_iei_type;


typedef enum {
    ESM_CFG_ADD = 0,
    ESM_CFG_DEL,
    ESM_CFG_BUTT
} esm_cfg_type;

typedef enum {
    ESM_PDN_TRIGGER_APP = 0,
    ESM_PDN_TRIGGER_NDIS,
    ESM_PDN_TRIGGER_PPP,
    ESM_PDN_TRIGGER_IMSA,
    ESM_PDN_TRIGGER_BIP,
    ESM_PDN_TRIGGER_SMS,
    ESM_PDN_TRIGGER_EMM,
    ESM_PDN_TRIGGER_E5,
    ESM_PDN_TRIGGER_PPP_E5,
    ESM_PDN_TRIGGER_NONE,
    ESM_PDN_TRIGGER_SPI,
    ESM_PDN_TRIGGER_BUTT
} esm_pdn_trigger_type;

typedef enum {
    ESM_PDN_CONFIG_APP = 0,
    ESM_PDN_CONFIG_BIP,
    ESM_PDN_CONFIG_SMS,
    ESM_PDN_CONFIG_ALL,
    ESM_PDN_CONFIG_NW,
    ESM_PDN_CONFIG_BUTT
} esm_pdn_config_module;

typedef enum {
    ESM_PDN_STATE_INACTIVE,              /* Inactive state */
    ESM_PDN_STATE_ACTIVATING,            /* Activating */
    ESM_PDN_STATE_ACTIVE,                /* Active state */
    ESM_PDN_STATE_MODIFYING,             /* Modifying */
    ESM_PDN_STATE_DEACTIVATING,          /* Deactivating */
    ESM_PDN_STATE_NOT_EXIST,             /* Not Exist */
    ESM_PDN_STATE_BUTT = 0xFF
} esm_pdn_state;

typedef enum {
    PDN_REQ_TYPE_NORMAL = 0,                /* new pdp context or handover from a non-3GPP */
    PDN_REQ_TYPE_EMERGENCY = 1,
    PDN_REQ_TYPE_NEW_PDP = 2,
    PDN_REQ_TYPE_HANDOVER = 3,
    PDN_REQ_TYPE_HANDOVER_EMERGENCY = 4,
    PDN_REQ_TYPE_BUTT
} esm_pdn_req_type;                         /* 3GPP TS 27.007 10.1.1 request_type */

typedef enum {
    ESM_PTI_PDP_SETUP,
    ESM_PTI_PDP_MODIFY,
    ESM_PTI_PDP_RELEASE,
    ESM_PTI_ATTACH,
    ESM_PTI_PS_DATA_OFF,
    ESM_PTI_T3420_T3418,
    ESM_PTI_WILL_FREE,
    ESM_PTI_PDP_BUTT
} esm_pti_type;

typedef enum {
    ESM_APN_STATUS_SUSPEND = 0,
    ESM_APN_STATUS_RESUME,
    ESM_APN_STATUS_BUTT
} esm_apn_backoff_type;

#define TFT_E_BIT             0x10
typedef enum {
    TFT_IGNORE_IE           = 0x00,
    TFT_CREATE_NEW_TFT      = 0x20,         /* 0010 0000 */
    TFT_DELETE_EXISTING_TFT = 0x40,         /* 0100 0000 */
    TFT_ADD_PF_TO_EXISTING  = 0x60,         /* 0110 0000 */
    TFT_REPLACE_PF_EXISTING = 0x80,         /* 1000 0000 */
    TFT_DELETE_PF_EXISTING  = 0xA0,         /* 1010 0000 */
    TFT_NO_OPERATION        = 0xC0,         /* 1100 0000 */
    TFT_RESERVED            = 0xE0          /* 1110 0000 */
} esm_tft_opcode;                           /* 3GPP TS 27.008 Table 10.5.162 */

typedef enum {
    TFT_PRE_REL_7   = 0x00,
    TFT_DL          = 0x01,
    TFT_UL          = 0x02,
    TFT_DLUL        = 0x03
} esm_tft_dir;

typedef enum {
    TFT_AUTH_TOKEN  = 0x01,
    TFT_FLOW_ID     = 0x02,
    TFT_PF_ID       = 0x03,
} esm_tft_parameter_id;

typedef enum {
    ESM_AUTH_PROT_NONE = 0,
    ESM_AUTH_PROT_PAP  = 1,
    ESM_AUTH_PROT_CHAP = 2,
    ESM_AUTH_PROT_PAP_PREFER = 3,
    ESM_AUTH_PROT_CHAP_PREFER = 4,
    ESM_AUTH_PROT_BUTT
} esm_auth_protocol_type;

typedef struct {
    uint8_t                           apn_len;
    uint8_t                           apn_name[ESM_MAX_APN_NUM];
} esm_context_apn;

/**
 * @brief PDN Address: Max 12 bytes
 */
typedef struct {
    nas_pdn_type   pdn_type;
    uint8_t    len;
    uint8_t    pdn_data[MAX_PDN_LEN];
} esm_pdn_addr;

/* PROTOCOL CONFIGURATION_OPTIONS */
typedef enum {
    APN_RATE_CTRL_UNRESTRICTED = 0,
    APN_RATE_CTRL_MINUTE,
    APN_RATE_CTRL_HOUR,
    APN_RATE_CTRL_DAY,
    APN_RATE_CTRL_WEEK
} esm_apn_rate_ctrl_time_unit;

typedef struct {
    esm_apn_rate_ctrl_time_unit  ul_time_unit;
    /* following are used if ul_time_unit != EXT_APN_RATE_CTRL_UNRESTRICTED */
    uint32_t max_ul_rate;
} esm_apn_rate_ctrl_param;

typedef struct {
    util_sll_item sll_item;
    nas_pdn_type type;
    uint8_t dns_server_address[IPV6_FULL_ADDR_LEN]; /* ipv4 and ipv6 use the same array */
} esm_dns_server_addr;

typedef struct {
    uint8_t ipv4_num;
    uint8_t ipv6_num;
    uint8_t ipv4_addr[MAX_P_CSCF_ADDR][IPV4_ADDR_LEN];
    uint8_t ipv6_addr[MAX_P_CSCF_ADDR][IPV6_FULL_ADDR_LEN];
} esm_p_cscf_addr;

typedef struct {
    uint8_t len;
    uint8_t phone_num[ESM_MSISDN_MAX_LEN];
} esm_msisdn_t;

typedef struct {
    bool ipv4_link_mtu_rxd;
    bool non_ip_link_mtu_rxd;
    bool apn_rate_ctrl_rxd;
    bool additional_exp_reports_allowed;
    bool excpt_apn_rate_ctrl_rxd;
    bool ps_data_off_support_rxd;  /* 24.008 CR3040 PS Data Off network support */
    bool im_cn_sig_flag;    // 是否支持IM CN subsystem Signaling
    uint16_t ipv4_link_mtu;
    uint16_t non_ip_link_mtu;
    esm_apn_rate_ctrl_param apn_rate_ctrl;
    esm_apn_rate_ctrl_param exception_apn_rate_ctrl;
    util_sll dns_server_addr_list;
    esm_p_cscf_addr p_cscf_addr;
    esm_msisdn_t    msisdn;
} esm_pco_rx;

typedef struct {
    bool                    secure_pco;
    uint8_t                 auth_prot;
    uint8_t                 login_str_len;
    uint8_t                 password_str_len;
    uint8_t                 *login_str;
    uint8_t                 *password_str;
    uint8_t                 cur_auth_prot;
    uint8_t                 *ppp_auth_ptr;
    uint32_t                 ppp_auth_len;
} esm_pdn_auth_t;

typedef struct {
    bool             apn_rejected;
    uint8_t          no_response_times;
    nas_apn          apn;
    esm_pdn_auth_t   auth;
} esm_apn_adapt_t;

typedef struct {
    uint8_t          apn_len;
    uint8_t          username_len;
    uint8_t          password_len;
    uint8_t          prot;
    uint8_t          *apn;
    uint8_t          *username;
    uint8_t          *password;
} esm_apn_adapt_info_t;         /* 仅用于传参 */

typedef enum {
    APN_FROM_NONE,
    APN_FROM_CGDCONT,
    APN_FROM_PRIORI,
    APN_FROM_NV,
    APN_FROM_API,
    APN_FROM_BLANK,
    APN_BUTT
} esm_apn_source;

typedef struct {
    esm_apn_source  apn_source;
    uint8_t         nv_apn_index;  /* 仅apn_source为APN_FROM_NV时使用 */
} esm_auto_apn_config_t;

typedef enum {
    ESM_IP_ALLOC_VIA_NAS_SIGNALLING,
    ESM_IP_ALLOC_VIA_DHCP,
} esm_ip_alloc_type;

typedef enum {
    ESM_P_CSCF_NOT_INFLUENCED_BY_CGDCONT,
    ESM_P_CSCF_NAS_SIGNALLING,
    ESM_P_CSCF_DHCP,
} esm_p_cscf_type;

/* PCO will currently only be sent in PDN connectivity request and ESM info response */
typedef struct {
    /* IPV4 */
    esm_ip_alloc_type       ipv4_addr_alloc;   /* 0 NAS signalling, 1 = DHCP */
    bool                    ipv4_link_mtu_request;
    /* IPV6 */
    /* during context activation can request DNS server IP address only
     * no defaults used */
    /* Non-IP */
    bool                    non_ip_link_mtu_request;
    /* DNS Server IPv6 Address Request */
    bool                    dns_sever_ipv6_addr_reqest;
    /* DNS Server IPv4 Address Request */
    bool                    dns_sever_ipv4_addr_reqest;
    /* IMS */
    esm_p_cscf_type         p_cscf_discovery;   /* 0:not influenced by +CGDCONT, 1:NAS signalling, 2:DHCP  */
    bool                    p_cscf_ipv4_addr_req;
    bool                    p_cscf_ipv6_addr_req;
    bool                    im_cn_signalling;
} esm_pco_tx;

/**
 * @brief EQOS Field
 * For NB-IoT, only the QCI is used
 */
typedef struct {
    bool        eqos_valid;
    uint8_t     qci;                /* 支持 0,1,5,9, 其余暂不支持 */
    uint16_t    ul_mbr;             /* 可配置 0 ~ 5120kbps */
    uint16_t    ul_gbr;             /* 可配置 0 ~ 5120kbps */
    uint16_t    dl_mbr;             /* 可配置 0 ~ 10240kbps */
    uint16_t    dl_gbr;             /* 可配置 0 ~ 10240kbps */
} esm_pdn_eqos_t;
typedef esm_pdn_eqos_t esm_eqos;

typedef struct {
    uint8_t                 pcid;
    nas_pdn_type            pdn_type;
    uint8_t                 h_comp;
    esm_pdn_req_type        request_type;
    bool                    nslpi;
    esm_pco_tx              pco;
    nas_apn                 apn;
    esm_auto_apn_config_t   apn_config;
} esm_pdn_cntx_t;

#define MAX_NUM_PACKET_FILTERS     16
#define MAX_LEN_PACKET_FILTER      60 /* 60 octets max length for IPv6 filter */

typedef struct {
    uint8_t       data_len;
    uint8_t       *data;
} esm_pf_content;

typedef struct {
    uint8_t         pfi;
    esm_tft_dir     dir;
    uint8_t         evaluation_precedence;
    esm_pf_content  contents;
} esm_packet_filter;

typedef struct {
    bool                tft_valid;
    bool                error;
    esm_tft_opcode      opcode;
    uint8_t             num_packet_filters;
    esm_packet_filter   *packet_filters;
} esm_pdn_tft_t;

typedef struct {
    util_sll_item           sll_item;
    uint8_t                 cid;
    uint8_t                 ebi;
    esm_pdn_state           state;
    bool                    reattach;
    esm_pdn_config_module   module;
    esm_pdn_trigger_type    trigger;
    esm_cause               cause;
    esm_pdn_cntx_t          cntx;
    esm_pdn_auth_t          auth;
    esm_pdn_eqos_t          eqos;
    esm_pdn_tft_t           tft;
} esm_pdn_t;

typedef struct {
    bool    present;
    bool    deactivated;
    ms           timer_value;
} esm_t3396;

typedef struct {
    bool    present;
    bool    eplmn_retry_allowed;
} esm_reattempt_ind;

typedef struct {
    nas_data_pdu        decode_data;
    bool                integery_protected;
    nas_msg_type        emm_type;
    emm_cause           emm_cause_value;
    uint8_t             pti;
    uint8_t             ebi;
    uint8_t             linked_ebi;
    esm_msg_type        msg_type;
    esm_cause           cause;
    esm_eqos            eqos;
    esm_pdn_addr        pdn_addr;
    nas_apn             apn;
    esm_pco_rx          rcv_pco;
    esm_t3396           t3396;
    cp_rohc_info        rohc;
    bool                cp_only;
    uint16_t            plmn_rate;
    nas_data_pdu        user_data;
    esm_reattempt_ind   reattempt_ind;
    esm_pdn_tft_t       tft_info;
} esm_nw_msg_t;

typedef struct esm_pt_info_tag {
    esm_pti_type            type;
    uint8_t                 pti;
    uint8_t                 ebi;
    uint8_t                 cid;
    bool                    emergency;
    bool                    dedicated;
    bool                    normal_prio;
    bool                    apn_sent;
    uint8_t                 msg_send;
    uint8_t                 retry_count;
    nas_data_pdu            retrans_msg;
    stack_msg_id            proc_timer_id;
    nb_iot_timer            proc_timer;
} esm_pt_info_t;

#ifdef __cplusplus
    #if __cplusplus
        }
    #endif
#endif


#endif

