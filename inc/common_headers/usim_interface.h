/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Author:
 * Create: 2023-3-1
 */

#ifndef USIM_INTERFACE_H
#define USIM_INTERFACE_H

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "local_rtc_time.h"
#include "usim_diag_report.h"
#include "stack_message.h"
#include "errcode.h"
#include "nv_common.h"
#include "soc_security_etypes.h"
#include "soc_ret.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

/*************************宏定义*************************************/
#define USIM_MAX_SIM_PAC_LEN_RE         261  /* same as max length of a C-APDU (Header + Body bytes) */
#define MAX_APN_LENGTH                  101
#define USIM_AUTH_RAND_AUTN_DATA_LEN    16   /* 鉴权请求数据长度 rand autn 单位:BYTE */
#define USIM_AUTH_IK_CK_RES_DATA_LEN    17   /* 鉴权响应数据长度 IK Ck RES 单位:BYTE */
#define USIM_AUTH_AUTS_DATA_LEN         15   /* 鉴权响应数据长度 AUTS  单位:BYTE */
#define NET_MAX_PDN_LEN 13 /* Max length of PDN address received from network */
#define USIM_MAX_IMPI_LEN               128
#define USIM_MAX_IMPU_LEN               128
#define USIM_MAX_DOMAIN_LEN             128

#define USIM_K_ASME_SIZE                32

#define USIM_IMSI_MAX_LEN               8
#define USIM_IMSI_DATA_TOTAL_LEN        9

#define USIM_ADMIN_LEN                  4
#define USIM_ACC_LEN                    2

#define USIM_ACC_TECH_LEN               2
#define USIM_PLMN_W_ACT_LEN             5

#define USIM_MAX_ACL_APNS               5

#define USIM_LOCATION_INFO_LEN          9

/* EPS Update Status  TS 131.102    4.2.91 */
#define USIM_EPS_STATUS_UPDATED             0
#define USIM_EPS_STATUS_NOT_UPDATED         1
#define USIM_EPS_STATUS_ROAMING_NOT_ALLOWED 2

#define USIM_HPPLMN_TIMER_INVAILD       0xFF

// EFsmss
#define USIM_TM_PR_INVALID              0xFF
#define USIM_EF_SMSS_MIN_LEN            2   /* EF SMSS文件内容最小长度 单位：BYTE */

#define SMSP_TPDU_MAX_LEN  12
#define SMSP_TPDU_MIN_LEN  1
#define USIM_PLMN_ID_LEN                3
#define SIM_MAX_IMSI_LEN    8
#define MAX_PIN_LEN         8
#define MIN_PIN_LEN         4
#define USIM_MAX_NUM_EARFCNLIST_EARFCNS 10

#define SIM_LAT_LEN  3
#define USIM_LAT_LEN  SIM_LAT_LEN
#define USIM_LON_LEN  USIM_LAT_LEN
#define USIM_GA_POLY_POINT_SIZE  (USIM_LAT_LEN + USIM_LON_LEN)

#define USIM_APDU_BASECHANNEL      (0)

#define USIM_MAX_CHANNEL_NUM 3 // 最大3通道 不包括basic channel 0

#define USIM_MAX_UPLMN_NUM   50

#define SOFT_SIM_MAGIC_NUM    0x5A5A
#define IMSI_APDU_LEN    9
#define EPSLOCI_APDU_LEN 18
#define EPSNSC_APDU_LEN  100
#define AUTHRSP_APDU_LEN 53
#define EHPLMN_APDU_LEN  12

#define usim_mem_free(ptr) do { \
    if ((ptr) != NULL) {  \
        uapi_free(ptr); \
    }  \
    (ptr) = NULL; \
} while (0)

/************************* 枚举定义 *************************************/
typedef enum {
    USIM_EPS_LOCI_USIM_DATA                         = 0,
    USIM_FPLMN_USIM_DATA                            = 1,
    USIM_EPS_NAS_SECURITY_CTX_DATA                  = 2,
    USIM_INVALID_EPS_NAS_SECURITY_CTX_DATA          = 3,
    USIM_RPM_COUNTS_USIM_DATA                       = 4,
    USIM_UPLMN_USIM_DATA                            = 5,
} usim_data_id_type_enum;

typedef enum  {
    NSIMSRP_REMOVE_IND_TYPE     = 0x00,
    NSIMSRP_INSERT_IND_TYPE     = 0x01,
    NSIMSRP_INITIALIZE_IND_TYPE = 0x02,
} usim_nsimsrp_type;

typedef enum {
    USIM_PHYCARD_TYPE_UICC             = 0x00, // 卡插入
    USIM_PHYCARD_TYPE_NOCARD           = 0x01, // 卡拔出
    USIM_PHYCARD_TYPE_BUTT
} usim_card_status_enum;

typedef enum {
    TRANS_TYPE_UDP = 0,
    TRANS_TYPE_TCP = 1,
} trans_protocol_type;

typedef enum {
    TCP_LINK_ERROR_UNDEFINED = 0,
    TCP_LINK_ERROR_SEVERE_ERROR = 1,
    TCP_LINK_ERROR_SERVER_CRASHED  = 2
} tcp_link_error;

typedef enum {
    LOCATION_STATUS_NORMAL  = 0,
    LOCATION_STATUS_LIMITED,
    LOCATION_STATUS_NO_SERVICE,
} location_status;

typedef enum {
    REG_START = 0,             /*!< ESM Registration start */
    REG_FAIL,                  /*!< ESM Registration Result has Failed */
    REG_SUCC_WITH_DEF_PDN,     /*!< ESM Registration Success with Default PDN */
    REG_SUCC_WITH_NO_DEF_PDN,  /*!< ESM Registration Success with NO PDN Connectivity */
    REG_LOST,                  /*!< Lost service, all contexts deactivated. */
    REG_NEW_PDN_ACTIVATED,     /*!< Already registered, new PDN activated */
    REG_PDN_DEACTIVATED,       /*!< Single PDN deactivated */
    REG_PDN_REJECTED           /*!< PDN Connectivity Reject received */
} net_reg_status;

typedef enum {
    USIM_RPM_LR_1 = 0,
    USIM_RPM_LR_2,
    USIM_RPM_LR_3,
    USIM_RPM_NUM_LR
} rpm_lr;

typedef enum {
    USIM_RPM_FX_1 = 0,
    USIM_RPM_FX_2,
    USIM_RPM_FX_3,
    USIM_RPM_FX_4,
    USIM_RPM_NUM_FX,
    USIM_RPM_FX_INVALID
} rpm_fx;

typedef enum {
    USIM_PIN_TYPE_PIN1 = 0,
    USIM_PIN_TYPE_ADM,
    USIM_PIN_TYPE_BUTT,
} usim_pin_type;

/* 依赖USIM模块提供 */
typedef enum {
    USIM_PIN_CMD_VERIFY = 0,
    USIM_PIN_CMD_CHANGE,
    USIM_PIN_CMD_ENABLE,
    USIM_PIN_CMD_DISABLE,
    USIM_PIN_CMD_UNBLOCK,
} usim_pin_command;

typedef enum {
    USIM_PIN_DISABLED      = 0,      /* 未使能 */
    USIM_PIN_ENABLED       = 1,      /* 已经使能 */
    USIM_PIN_ENABLE_BUTT
}usim_pin_enable_status_enum;

typedef enum {
    USIM_PIN_STATUS_OK,
    USIM_PIN_STATUS_PIN_DISABLED,
    USIM_PIN_STATUS_PIN_ALREADY_ENABLED,
    USIM_PIN_STATUS_PIN_ENTRY_NEEDED,
    USIM_PIN_STATUS_PIN_BLOCKED,
    USIM_PIN_STATUS_PUK_BLOCKED,
    USIM_PIN_STATUS_PIN_FORMAT_ERROR,
    USIM_PIN_STATUS_PIN_MISMATCH,
    USIM_PIN_STATUS_PUK_MISMATCH,
    USIM_PIN_STATUS_CARD_NOT_PRESENT,
    USIM_PIN_STATUS_NO_HW_SIM,
    USIM_PIN_STATUS_UNKNOWN_COMMAND,
    USIM_PIN_STATUS_ACCESS_ERROR,
    USIM_PIN_STATUS_USIM_FAIL,
} usim_pin_verify_status;

typedef enum {
    USIM_AUTH_SUCCESS              = 0x00000000,
    USIM_AUTH_MAC_FAILURE          = 0x00000001,        /* MAC失败 */
    USIM_AUTH_SYNC_FAILURE         = 0x00000002,        /* 重同步失败 */
    USIM_AUTH_OTHER_FAILURE        = 0x00000003,        // 对应 NB NON_EPS_AUTH 统一表示 其他错误
    USIM_AUTH_RESULT_BUTT
} usim_auth_ret_enum;

typedef enum {
    USIM_ACTIVE_DEINIT,
    USIM_ACTIVE_INITIALIZING,
    USIM_ACTIVE_SUCC,
    USIM_ACTIVE_FAIL_CARD_NOT_PRESENT,
    USIM_ACTIVE_FAIL_PIN_ENTRY_NEEDED,
    USIM_ACTIVE_FAIL_PUK_ENTRY_NEEDED,
    USIM_ACTIVE_FAIL_PUK_BLOCKED,
    USIM_ACTIVE_FAIL_SIM_LOCKED,
    USIM_ACTIVE_FAIL_SIM_LOCK_CONFIG_ERROR,
} usim_active_result;

typedef enum {
    USIM_CHANNEL_CLOSED = 0,
    USIM_CHANNEL_OPENED
} usim_channel_status;

typedef enum {
    USIM_SOFT_SIM_IMSI  = 0,
    USIM_SOFT_SIM_EPSLOCI,
    USIM_SOFT_SIM_EPSNSC,
    USIM_SOFT_SIM_AUTHRSP,
    USIM_SOFT_SIM_EHPLMN,
} usim_soft_info_enum;

/************************* 结构体定义 *************************************/

typedef struct {
    uint8_t             eps_id; // EPS承载ID
    uint8_t             esm_l3_cause; // 连接失败时，填写失败的cause，成功时填写OK
    uint8_t             pdn_type; // 建立承载或建立被拒绝时，填写pdn_type
    uint8_t             len;
    uint8_t             apn[MAX_APN_LENGTH]; // 建立承载或建立被拒绝时，填写apn
} data_conn_status;

#define USIM_ICCID_LEN 10
typedef struct {
    uint8_t iccid[USIM_ICCID_LEN];
} usim_iccid_info;

#define USIM_SERVICE_TABLE_LEN 17
typedef struct {
    uint8_t services[USIM_SERVICE_TABLE_LEN];
} usim_ust_info;

#define USIM_ENABLE_SERVICES_TABLE_LEN    4
typedef struct {
    uint8_t services[USIM_ENABLE_SERVICES_TABLE_LEN];
} usim_est_info;

#define USIM_PHONENUM_LEN 22
typedef struct {
    uint16_t msisdn_len;
    uint8_t  msisdn[USIM_PHONENUM_LEN];
    uint16_t net_msisdn_len;
    uint8_t  net_msisdn[USIM_PHONENUM_LEN];
} usim_msisdn_info;

typedef struct {
    uint8_t   smsp_len;
    uint8_t  *smsp;
    bool      tp_serv_cent_addr_valid;
    uint8_t   tp_serv_cent_addr[SMSP_TPDU_MAX_LEN];
} usim_smsp_info;

typedef struct {
    uint8_t  last_used_tp_mr;
    uint8_t  memory_cap_exceeded_flag;
} usim_smss_info;

typedef struct {
    uint8_t  exempt_home;
    uint8_t  exempt_roaming;
} usim_psdo_info;

typedef struct {
    uint8_t   n1;
    uint8_t   t1;
    uint8_t   f[USIM_RPM_NUM_FX];
} rpm_parameters;

typedef struct {
    uint8_t   lr[USIM_RPM_NUM_LR];
} rpm_leak_rates;

typedef struct {
    uint8_t   c_br_1;
    uint8_t   c_r_1;
    uint8_t   c_pdn[USIM_RPM_NUM_FX];
} rpm_counters;

typedef struct {
    uint16_t len;
    uint8_t imsi[SIM_MAX_IMSI_LEN];
} usim_imsi_t;

typedef struct {
    bool           enabled;   /*!< false (OFF), true (ON) */
    rpm_parameters  params;
    rpm_leak_rates   leak_rates;
    rpm_counters    counts;
} rpm_information;

typedef struct {
    /*----------------------- Location, ID  Info ------------------*/
    usim_imsi_t                 imsi;         /*!< EF IMSI */
    usim_iccid_info             iccid_info;   /*!< EF iccid */
    usim_ust_info               ust_info;     /*!< EF ust */
    usim_est_info               est_info;     /*!< EF est */
    usim_smsp_info              smsp_info;    /*!< EF smsp */
    usim_smss_info              smss_info;    /*!< EF smss */
    usim_psdo_info              psdo_info;    /*!< EF psdo */
    usim_msisdn_info            msisdn_info;  /*!< EF msisdn */
    rpm_information            rpm_info;
} usim_file_data_info_ctx;

typedef struct {
    uint8_t plmn_id[USIM_PLMN_ID_LEN];
    uint8_t acc_tech[USIM_ACC_TECH_LEN];
} usim_plmn_wact_t;

typedef uint8_t usim_plmn_id[USIM_PLMN_ID_LEN];

typedef struct {
    uint8_t              max_num_plmns; /*!< number of FPLMNs that can be stored on SIM */
    uint16_t             num_plmns;
    usim_plmn_id          *plmn_list; /*!< Forbidden PLMN list  */
} usim_fplmn_list_info;

typedef struct {
    uint16_t             num_plmns; /*!< number of UPLMNs that can be stored on SIM */
    usim_plmn_wact_t     *plmn_list;
} usim_uplmn_list_info;

typedef struct {
    uint16_t          num_plmns;
    usim_plmn_wact_t     *plmn_list;
} usim_hplmn_list_info;

typedef struct {
    uint16_t              num_plmns;
    usim_plmn_wact_t         *plmn_list;
} usim_oplmn_list_info;

typedef struct {
    uint16_t            num_plmns;
    usim_plmn_id         *plmn_list; /*!< EHPLMN list */
} usim_ehplmn_list_info;

typedef struct {
    bool       nslpi_present;                 /*!< NAS signalling priority configuration found on SIM */
    bool       nslpi_configured;              /*!< NAS signalling priority configuration */

    bool       nslpi_override_present;        /*!< NAS signalling priority override found on SIM */
    bool       nslpi_override_configured;     /*!< Whether UE can override the NAS signalling low priority */
#ifdef UE_TYPE_NB_IOT
    bool       excpt_data_report_present;     /*!< CIOT-Exception Data Reporting */
    bool       excpt_data_report_configured;  /*!< CIOT-Exception Data Reporting */
#endif
    bool       fast_first_hpplmn_present;     /*!< Whether Fast First HPPLMN Search found on SIM */
    bool       fast_first_hpplmn_configured;  /*!< Whether the UE can perform Fast First HPPLMN Search upon
                                                 selecting a VPLMN */

    bool       min_periodic_search_time_present; /*!< Whether the minimum HPPLMN search time is present on SIM */
    uint8_t    min_periodic_search_time;      /*!< a minimum value in minutes for the HPPLMN search timer */

    bool       t3245_behaviour_present;       /*!< T3245 behaviour present on SIM */
    bool       t3245_behaviour;               /*!< T3245 used. If false then T3247 used instead. */

    bool       attach_with_imsi_present;      /*!< attach with IMSI present on SIM */
    bool       attach_with_imsi;              /*!< whether attach with IMSI is performed when moving to a
                                                 non-equivalent PLMN */

    bool       dcn_id_present;                /*!< DCN-ID present on SIM */
    uint16_t   dcn_id;                        /*!< default DCN-ID */

    bool       eab_present;                   /*!< Extended access barring present on SIM */
    bool       eab_configured;                /*!< Extended access barring configuration */

    bool       eab_override_present;          /*!< Override Extended access barring override found on SIM */
    bool       eab_override_configured;       /*!< Whether UE can override the EAB */
} usim_nasconfig_params_info;

typedef struct {
    uint16_t            len;
    uint8_t            *imsi; /* 敏感信息动态申请 */
} usim_file_imsi;

typedef struct {
    uint8_t             e_ksi;
    uint8_t             *nas_k_asme_value;
    uint32_t            uplink_nas_count;
    uint32_t            dnlink_nas_count;

    secu_int_alg_t       intg_algorithm;
    secu_ciph_alg_t     ciph_algorithm;
} usim_eps_nas_security_ctx;

typedef struct {
    uint8_t   latitude[USIM_LAT_LEN];  /* most significant bit used for sign indication */
    uint8_t   longitude[USIM_LON_LEN];
} usim_ga_polygon_point_info;

typedef struct {
    uint8_t                   num_points;
    usim_ga_polygon_point_info   *point;
} usim_ga_polygon_info;

typedef struct {
    nb_iot_earfcn          value;
#if defined(USE_USIM_EARFCNLIST_POSITION_DATA)
    uint8_t              num_ga_polygons;
    usim_ga_polygon_info    ga_polygon[USIM_MAX_NUM_EARFCNLIST_EARFCNS];
#endif
} usim_earfcn_info;

typedef struct {
    uint8_t             num_earfcns;
    usim_earfcn_info      earfcn[USIM_MAX_NUM_EARFCNLIST_EARFCNS];
} usim_earfcn_list_info;

typedef struct {
    uint8_t  apn_len;
    uint8_t *apn_data;
} usim_acl_apn_info;

typedef struct {
    bool                acl_enabled;
    bool                network_provided_apn_allowed;
    uint8_t             no_of_apns;
    usim_acl_apn_info   apns[USIM_MAX_ACL_APNS];
} usim_acl_info;

typedef struct {
    uint8_t         data_len;
    uint8_t         auth_data[USIM_AUTH_RAND_AUTN_DATA_LEN];
} usim_u8_auth_data_stru;

typedef struct {
    uint8_t      ik[USIM_AUTH_IK_CK_RES_DATA_LEN]; // 完保秘钥，第一个字节表示秘钥长度
    uint8_t      ck[USIM_AUTH_IK_CK_RES_DATA_LEN]; // 加密秘钥，第一个字节表示秘钥长度
    uint8_t      auts[USIM_AUTH_AUTS_DATA_LEN];    // AUTS，用于鉴权重同步场景，第一个字节表示秘钥长度
    uint8_t      auth_res[USIM_AUTH_IK_CK_RES_DATA_LEN]; // RES，第一个字节表示秘钥长度
} usim_auth_info_stru;

typedef struct {
    uint8_t                          pin_ref;
    uint8_t                          pin_remain_time;            /* PIN码剩余次数 */
    uint8_t                          puk_remain_time;            /* PUK码剩余次数 */
    uint8_t                          pin_len;
    usim_pin_enable_status_enum      pin_enable;                 /* PIN激活状态 */
    bool                             pin_verified;               /* PIN验证状态 */
    bool                             pin_blocked;                /* PIN验证状态 */
    bool                             puk_blocked;
    bool                             msg_sent;
    uint8_t                          pin[MAX_PIN_LEN]; /* PIN码操作成功后记录下当前PIN码 */
} usim_pin_status_info;

#define SIM_GUTI_LEN        12
#define SIM_TAI_LEN         5

typedef struct usim_eps_loci_t_ {
    uint8_t guti[SIM_GUTI_LEN];
    uint8_t tai[SIM_TAI_LEN];
    uint8_t update_status; /* Should really be eps_update_status */
} usim_eps_loci_t;

typedef union {
    usim_eps_loci_t                  eps_loci;                    /*!< EFEPSLOCI */
    usim_fplmn_list_info                fplmn_list;                  /*!< EFFPLMN */
    usim_uplmn_list_info                uplmn_list;                  /*!< EFPLMN */
    usim_eps_nas_security_ctx           eps_nas_security_ctx;        /*!< EFEPSNSC */
    rpm_counters                   rpm_counts;
} usim_file_data;

typedef struct {
    uint8_t    channel_id; // 取值范围 1-3
    usim_channel_status chn_status;
} usim_logical_channel;

typedef struct {
    bool            csim_in_progress;
    uint8_t              active_channel_nums;
    usim_logical_channel channel[USIM_MAX_CHANNEL_NUM];
} usim_logical_channel_info;

uint32_t usim_get_update_count(void);
usim_pin_status_info *usim_get_pin_status_info(void);
void usim_set_cur_handle_pin_type(usim_pin_type cur_handle_pin);
usim_pin_type usim_get_cur_handle_pin_type(void);
uint8_t usim_get_pin_state(uint8_t *state);
uint8_t usim_get_pin_remaining_retries(uint8_t code, uint8_t *retries, uint8_t *default_retries);
bool usim_pin_is_pin1_enabled(void);

usim_smsp_info *usim_get_smsp_info(void);
usim_psdo_info *usim_get_psdo_settings(void);
usim_smss_info *usim_get_smss_info(void);
bool usim_get_ust_valid(void);
bool usim_get_est_valid(void);
rpm_information *usim_get_rpm_info(void);
usim_imsi_t *usim_get_imsi(void);
usim_logical_channel_info get_usim_channel_info(void);
void usim_send_message(stack_message_wrapper_t *wrapper);

errcode_t nb_iot_get_sim_lock_config(sim_lock_config *config);
uint8_t *usim_get_iccid_ptr(void);
usim_msisdn_info *usim_get_msisdn_ptr(void);
uint8_t usim_get_fast_recovery_times(void);
void usim_set_fast_recovery_times(uint8_t recovery_times);
void init_usim_fast_recovery_times(void);
soc_ret uapi_usim_get_card_presence(bool *card_presence);
void set_usim_channel_info(bool is_open_channel, uint8_t channel_id);
void init_usim_delay_update_file_info(void);
bool usim_pin_is_pin1_verified(void);
bool usim_get_delay_uptate_file_switch(void);
void usim_set_soft_sim_flag(uint16_t flag);
uint16_t usim_get_soft_sim_flag(void);
void usim_set_soft_sim_info(uint8_t *data_info, uint16_t data_len, usim_soft_info_enum data_id);
void uapi_set_soft_sim_admin(uint8_t mnc_len);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif
