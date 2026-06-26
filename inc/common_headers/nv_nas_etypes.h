/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: nas nv structures show in DBK
 */
#ifndef NV_NAS_ETYPES_H
#define NV_NAS_ETYPES_H

#include "stdbool.h"
#include "stdint.h"
#include "nv_soc_ue_etypes.h"

#define KV_MAX_APN_LEN 101
#define KV_MIDDLE_APN_LEN 52
#define MAX_AUTH_USERNAME_PASSWORD        60
#define MAX_AUTH_USERNAME_PASSWORD_PLUS_1 61
#define MAX_APN_USERNAME_LEN 32
#define MAX_APN_PASSWORD_LEN 32
#define NAS_NV_APN_MIDDLE_NUM          11
#define NAS_NV_APN_LARGE_NUM           4
#define NAS_NV_APN_TOTAL_NUM           (NAS_NV_APN_MIDDLE_NUM + NAS_NV_APN_LARGE_NUM)

/* Structure to encapsulate the NV_ID_NAS_NAS_CONFIG(0x7109) primitive. */
typedef struct {
    bool  nslpi_configured;                /*!< Whether NAS signalling low priority configured */
    bool  nslpi_override_configured;       /*!< Whether UE can override the NAS signalling low priority indicator */
#ifdef UE_TYPE_NB_IOT
    bool  excpt_data_report_configured;    /*!< Exception Data Reporting allowed */
#endif
    bool  fast_first_hpplmn_configured;    /*!< Whether the UE can perform Fast First HPPLMN Search
                                                   upon selecting a VPLMN */
    bool  min_periodic_search_time_available; /*!< Whether the minimum HPPLMN search time present on SIM */
    uint8_t    min_periodic_search_time;        /*!< a minimum value in minutes for the HPPLMN search timer */
    bool  t3245_behaviour;                 /*!< T3245 used/not used */
    bool  attach_with_imsi;                /*!< Attach with IMSI on change to non-EPLMN */
    bool  eab_configured;                  /*!< Whether Extended access barring configured */
    bool  eab_override_configured;         /*!< Whether UE can override the Extended access barring indicator */
} nas_kv_nas_config_t;

/* Structure to encapsulate the NV_ID_NAS_CONTEXT_CONFIG(0x710A) primitive. */
typedef struct {
#ifdef UE_TYPE_NB_IOT
    bool         emm_reg_w_o_pdn;     /*!< Attach without activating a context (if supported) */
#endif
    uint8_t      pdn_type;            /*!< IPv4, IPv6, non-IP  */
    uint8_t      request_type;        /*!< 1:initial, 4:emergency */
    uint8_t      apn_len;             /*!< >0 if optional APN defined */
    uint8_t      apn[KV_MAX_APN_LEN];    /*!< up to 100  bytes, in length/label format as 23.003 section 9 */
    uint8_t      auth_port;           /*!< 0 none 1 pap 2 chap, the most significant bit stores the !secure pco */
    uint8_t      auth_username_len;   /*!< >0 if optional autch username defined */
    uint8_t      auth_password_len;   /*!< >0 if optional autch password defined */
    uint8_t      auth_username[MAX_AUTH_USERNAME_PASSWORD_PLUS_1]; /*!< up to 60  bytes */
    uint8_t      auth_password[MAX_AUTH_USERNAME_PASSWORD_PLUS_1]; /*!< up to 60  bytes */
    uint8_t      h_comp;              /* controls PDP header compression */
    uint8_t      p_cscf_discovery;    /* 0:not influenced by +CGDCONT, 1:NAS signalling, 2:DHCP  */
    bool         nslpi;               /*  NAS signalling low priority */
    bool         im_cn_signaling;
} nas_kv_context_config_t;

#define NAS_NV_PDN_CONTEXT_NUM  3
typedef nas_kv_context_config_t nas_kv_context_config_nv_t[NAS_NV_PDN_CONTEXT_NUM];

/* Structure to encapsulate the NV_ID_NAS_UE_CAPABILITY_CONFIG(0x710B) primitive. */
typedef struct {
    bool  psm_supported;
    uint8_t    req_psm_active_timer;    /* T3324    GPRS timer 2 encoded value as 24.008 10.5.7.4 octet 3 */
    bool  ext_timer_support;       /* UE supports extended periodic timer */
    uint8_t    req_ext_periodic_timer;  /* T3412ext GPRS timer 3 encoded value as 24.008 10.5.7.4a octet 3 */
#ifdef UE_TYPE_NB_IOT
    bool  emm_reg_w_o_pdn_supported;
#endif
} nas_ue_capability_config_t;

/* Structure to encapsulate the NV_ID_NAS_PCO_IE_TYPE(0x710C) primitive. */
typedef enum {
    PCO_IE      = 1,
    EXT_PCO_IE  = 2
} nas_kv_pco_ie_type_t;

typedef enum {
    E_PTW_VAL_0 = 0,   /* 1,28 seconds */
    E_PTW_VAL_1 = 1,   /* 2,56 seconds */
    E_PTW_VAL_2 = 2,   /* 3,84 seconds */
    E_PTW_VAL_3 = 3,   /* 5,12 seconds */
    E_PTW_VAL_4 = 4,   /* 6,4 seconds */
    E_PTW_VAL_5 = 5,   /* 7,68 seconds */
    E_PTW_VAL_6 = 6,   /* 8,96 seconds */
    E_PTW_VAL_7 = 7,   /* 10,24 seconds */
    E_PTW_VAL_8 = 8,   /* 11,52 seconds */
    E_PTW_VAL_9 = 9,   /* 12,8 seconds */
    E_PTW_VAL_10 = 10, /* 14,08 seconds */
    E_PTW_VAL_11 = 11, /* 15,36 seconds */
    E_PTW_VAL_12 = 12, /* 16,64 seconds */
    E_PTW_VAL_13 = 13, /* 17,92 seconds */
    E_PTW_VAL_14 = 14, /* 19,20 seconds */
    E_PTW_VAL_15 = 15  /* 20,48 seconds */
} PAGING_TIME_WINDOW_LEN_e;

typedef enum {
    E_DRX_CYCLE_PARAM_0 = 0,   /* 0 */
    E_DRX_CYCLE_PARAM_1 = 1,   /* 1 */
    E_DRX_CYCLE_PARAM_2 = 2,   /* 2 */
    E_DRX_CYCLE_PARAM_3 = 3,   /* 4 */
    E_DRX_CYCLE_PARAM_4 = 4,   /* 6 */
    E_DRX_CYCLE_PARAM_5 = 5,   /* 8 */
    E_DRX_CYCLE_PARAM_6 = 6,   /* 10 */
    E_DRX_CYCLE_PARAM_7 = 7,   /* 12 */
    E_DRX_CYCLE_PARAM_8 = 8,   /* 14 */
    E_DRX_CYCLE_PARAM_9 = 9,   /* 16 */
    E_DRX_CYCLE_PARAM_10 = 10, /* 32 */
    E_DRX_CYCLE_PARAM_11 = 11, /* 64 */
    E_DRX_CYCLE_PARAM_12 = 12, /* 128 */
    E_DRX_CYCLE_PARAM_13 = 13, /* 256 */
    E_DRX_CYCLE_PARAM_14 = 14, /* 512,  illegal for WB-S1 */
    E_DRX_CYCLE_PARAM_15 = 15  /* 1024, illegal for WB-S1 */
} eDRX_CYCLE_PARAM_e;

/* Structure to encapsulate the NV_ID_NAS_EDRX_PTW_CONFIG(0x7114) primitive. */
typedef struct {
    bool                  e_drx_is_supported; /* Indicates whether UE supports eDRx */
    PAGING_TIME_WINDOW_LEN_e paging_time_window;
    eDRX_CYCLE_PARAM_e       edrx_cycle;
} nas_kv_edrx_ptw_config_t;

/* Structure to encapsulate the NV_ID_NAS_PSM_EDRX_DEFAULT_VALUE(0x7115) primitive. */
typedef struct {
    bool                   has_synchronized;
    uint8_t                     req_psm_active_timer;
    uint8_t                     req_ext_periodic_timer;
    PAGING_TIME_WINDOW_LEN_e  paging_time_window;
    eDRX_CYCLE_PARAM_e        edrx_cycle;
} nas_kv_psm_edrx_default_value_t;

/* Structure to encapsulate the NV_ID_NAS_PDP_CONTEXT_DYNAMIC_PARAM_REQUEST_ITEM_CONFIG(0x7118) primitive. */
typedef struct {
    bool dns_server_ipv4_addr_request;
    bool dns_server_ipv6_addr_request;
} nas_pdp_context_dynamic_param_request_item_config_t;

/* Structure to encapsulate the NV_ID_NAS_NAS_PRIORI_APN_DEPRECATED(0x7119) primitive. */
typedef struct {
    uint8_t                 apn[KV_MAX_APN_LEN];
    uint8_t                 auth_prot;
    char                    login_str[MAX_APN_USERNAME_LEN];
    char                    password_str[MAX_APN_PASSWORD_LEN];
} nas_kv_apn_adapt_t;

/* Structure to encapsulate the NV_ID_NAS_RPM_PARAMS(0x711B) primitive. */
typedef struct {
    uint8_t   rpm_n1;
    uint8_t   rpm_t1;
    uint8_t   rpm_f1;
    uint8_t   rpm_f2;
    uint8_t   rpm_f3;
    uint8_t   rpm_f4;

    uint8_t   rpm_lr1;
    uint8_t   rpm_lr2;
    uint8_t   rpm_lr3;
} nas_kv_rpm_params_t;

/* Structure to encapsulate the NV_ID_NAS_RPM_COUNTS(0x711C) primitive. */
typedef struct {
    uint8_t   rpm_c_br1;
    uint8_t   rpm_c_r1;
    uint8_t   rpm_c_pdn1;
    uint8_t   rpm_c_pdn2;
    uint8_t   rpm_c_pdn3;
    uint8_t   rpm_c_pdn4;
} nas_kv_rpm_counts_t;

/* Structure to encapsulate the NV_ID_NAS_S1_DRX_PARAMETER(0x711F) primitive. */
typedef struct {
    uint16_t    split_pg_cycle_code;
    uint8_t     non_drx_timer;
    uint8_t     split_on_ccch;
    uint8_t     drx_len;
    bool   drx_parameter_present;
} wb_s1_drx_parameter;

/* Structure to encapsulate the NV_ID_NAS_DRX_PARAMETER(0x7123) primitive. */
typedef struct {
    uint8_t     protocol_std;
    uint8_t     reserve;
    uint16_t    drx_cycle;
} nas_drx_parameter;

/* Structure to encapsulate the NV_ID_NAS_ATTACH_OPTIMIZE(0x7125) primitive. */
typedef struct {
    uint8_t     power_on_ignore_guti;
    uint8_t     attach_rej1315_reattempt;
    uint8_t     reattempt_wait_time;
    uint8_t     attach_rel_reattempt;
} nas_kv_attach_optimize_t;

/* Structure to encapsulate the NV_ID_NAS_BACKOFF_TIMER(0x7127) primitive. */
typedef struct {
    uint8_t     enable_backoff;
    uint8_t     reserve1;
    uint8_t     reserve2;
    uint8_t     reserve3;
    uint16_t    t3346_value;  /* unit: seconds */
    uint16_t    t3396_value;  /* unit: seconds */
} nas_kv_nas_backoff_timer_t;

/* Structure to encapsulate the NV_ID_NAS_TAU_OPTIMIZE(0x7128) primitive. */
typedef struct {
    uint8_t     tau_rach_fail_optimize;       /* rrc est rej, do not start T3411 */
    uint8_t     eNodeBid_changed_init_tau;    /* if eNodeBid changed, initiate tau */
    uint8_t     reserve2;
    uint8_t     reserve3;
} nas_kv_tau_optimize_t;

/* Structure to encapsulate the NV_ID_NAS_HPPLMN_SEARCH_OVERRIDE(0x7129) primitive. */
typedef struct {
    bool       fast_first_hpplmn_configured;
    uint8_t    hpplmn_timer_length;
} nas_kv_nas_hpplmn_search_override_t;

typedef uint8_t plmn_id[PLMN_ID_LEN];
#define MAX_USER_HIGH_PRIO_PLMN_NUM  8
/* Structure to encapsulate the NV_ID_NAS_USER_HIGH_PRIO_PLMNS(0x712A) primitive. */
typedef struct {
    uint8_t         user_top_prio_plmn_num;
    uint8_t         user_sec_prio_plmn_num;
    plmn_id         user_top_prio_plmn[MAX_USER_HIGH_PRIO_PLMN_NUM];
    plmn_id         user_sec_prio_plmn[MAX_USER_HIGH_PRIO_PLMN_NUM];
} nas_kv_user_high_prio_plmn_t;

/* Structure to encapsulate the NV_ID_NAS_USER_CONFIG_APN_SIZE_MIDDLE_0(0x712B - 0x7135) primitive. */
/* 4 + 52 + 32 + 32 = 120 bytes, 120 * 11 = 1320 bytes */
typedef struct {
    uint8_t     apn_len;
    uint8_t     username_len;
    uint8_t     password_len;
    uint8_t     prot;
    uint8_t     apn[KV_MIDDLE_APN_LEN];             /* len: 52 */
    uint8_t     username[MAX_APN_USERNAME_LEN];     /* len: 32 */
    uint8_t     password[MAX_APN_PASSWORD_LEN];     /* len: 32 */
} nas_kv_nas_apn_size_middle_t;

/* Structure to encapsulate the NV_ID_NAS_USER_CONFIG_APN_SIZE_LARGE_11(0x7136 - 0x7139) primitive. */
/* 4 + 101 + 32 + 32 + 3 = 172 bytes, 172 * 4 = 688 bytes */
typedef struct {
    uint8_t     apn_len;
    uint8_t     username_len;
    uint8_t     password_len;
    uint8_t     prot;
    uint8_t     apn[KV_MAX_APN_LEN];             /* len: 101 */
    uint8_t     username[MAX_APN_USERNAME_LEN];  /* len: 32 */
    uint8_t     password[MAX_APN_PASSWORD_LEN];  /* len: 32 */
    uint8_t     reserve1;
    uint8_t     reserve2;
    uint8_t     reserve3;
} nas_kv_nas_apn_size_t;

/* Structure to encapsulate the NV_ID_NAS_PRIORI_APN(0x713A) primitive. */
/* 4 + 101 + 60 + 60 + 3 = 228 bytes */
typedef struct {
    uint8_t     apn_len;
    uint8_t     username_len;
    uint8_t     password_len;
    uint8_t     prot;                                  /* encryption mode, 1: PAP, 2: CHAP */
    uint8_t     apn[KV_MAX_APN_LEN];                   /* len: 101 */
    uint8_t     username[MAX_AUTH_USERNAME_PASSWORD];  /* len: 60 */
    uint8_t     password[MAX_AUTH_USERNAME_PASSWORD];  /* len: 60 */
    bool        valid;
    uint8_t     reserve1;
    uint8_t     reserve2;
} nas_kv_nas_priori_apn_size_t;

/* Structure to encapsulate the NV_ID_NAS_AUTO_APN_CONFIG(0x713B) primitive. */
typedef struct {
    uint8_t     enable_auto_apn;
    uint8_t     reattempt_times;        /* apn reattempt times when no response */
    uint8_t     reserve1;
    uint8_t     reserve2;
} nas_kv_auto_apn_config_t;
#endif