/*
 * Copyright (c) @CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: NV common header file.
 */

#ifndef __NV_COMMON_H__
#define __NV_COMMON_H__

#include "stdint.h"
#include "stdbool.h"

/* 修改此文件后需要先编译A核任意版本生成中间文件application.etypes后才能在编译nv.bin时生效 */
#define WLAN_MAC_ADDR_LEN 6
#define WLAN_COUNTRY_CODE_LEN 2
#define IMS_PARM_STRING_SIZE  129
#define NUM_TWO_SIZE          2
#define NUM_THREE_SIZE        3
#define EMC_URN_SIZE          65
#define EMC_CATEGOTY_URN_SIZE 6
#define IMSA_NV_IMPI_LEN                    128
#define IMSA_NV_IMPU_LEN                    128
#define IMSA_NV_HOME_NET_DOMAIN_NAME_LEN    128
#define IMSA_PASSWORD_LEN                128
#define IMSA_IMEI_SVN_NV_LEN            4

#define IMSA_NV_IPV4_ADDR_LEN            4
#define IMSA_NV_IPV6_ADDR_LEN            16

#define IMSA_NV_MAX_PERM_PDN_SINGLE_CAUSE_NUM   7
#define IMSA_NV_MAX_TEMP_PDN_SINGLE_CAUSE_NUM   23

#define CONN_VERTIFY_LEN                384
#define CONN_SALT_LEN                   20

#define MAX_IMSI_MASK_LEN           15
#define MAX_SIM_LOCK_LIST_NUM       20
#define SMS_NV_BCD_NUM_LEN          10

#define LNAS_GNSS_SUPPORT_LIST_NUM                      (2)
#define LPP_GNSS_GEN_ASSIST_NUM               (2)

#define MAX_FLAG_LEN 40
#define AES128_KEY_LEN 16

#define DNS_NUM         2
#define IPV4_ADDR_LEN   4
#define IPV6_ADDR_LEN   16
/* 基础类型无需在此文件中定义，直接引用即可，对应app.json中的sample0 */
#define APN_NUM_MAX   8  //add by unionman
#define APN_NAME_MAX 101
#define APN_USERNAME_MAX 61
#define APN_PASSWORD_MAX 61

#define UPLMN_LIST_MAX 10
#define EHPLMN_LIST_MAX 10
#define FPLMN_LIST_MAX 10
#define PLMN_MAX_LIST_SIZE \
    ((UPLMN_LIST_MAX > EHPLMN_LIST_MAX) ? \
     (UPLMN_LIST_MAX > FPLMN_LIST_MAX ? UPLMN_LIST_MAX : FPLMN_LIST_MAX) : \
     (EHPLMN_LIST_MAX > FPLMN_LIST_MAX ? EHPLMN_LIST_MAX : FPLMN_LIST_MAX))

#define PLMN_PROTOCOL_FORMAT_LEN 3


typedef struct {
    uint8_t ds_protect_switch;  // 深睡保护开关
    uint8_t ds_protect_length;  // 深睡保护时长
    uint8_t nds_after_boot;     // boot启动后的不进深睡时间
    uint8_t reserved;
} ds_basic_attr_config;

typedef struct {
    uint32_t baud_rate;
    uint8_t data_bits;      /* See @ref hal_uart_data_bit_t. */
    uint8_t stop_bits;      /* See @ref hal_uart_stop_bit_t. */
    uint8_t parity;         /* See @ref hal_uart_parity_t. */
    uint8_t flow_ctrl;      /* See @ref hal_uart_flow_ctrl_t. */
} diag_uart_attr;

typedef struct {
    uint8_t conn_vertify[CONN_VERTIFY_LEN]; /* 384 byte */
    uint8_t conn_salt[CONN_SALT_LEN];     /* 20 count */
    uint32_t salt_len;
} secure_conn_t;

typedef struct {
    uint32_t magic_head;
    uint8_t  encrypt_key[AES128_KEY_LEN];
    uint16_t key_crc;
    uint8_t  last_tool_addr;    /* see @ref diag_frame_fid_t. */
    uint8_t  pad;
} diag_reconn_info_t;

typedef enum {
    IMS_PARM_URI_FORMAT_TYPE_DEFAULT = 0,        /* default */
    IMS_PARM_URI_FORMAT_TYPE_SIP,                   /* sip */
    IMS_PARM_URI_FORMAT_TYPE_TEL,                   /* tel */
    IMS_PARM_URI_BUTT = 0xFF,
} ims_parm_uri_format_type;

typedef enum {
    IMS_PARM_TRANSPORT_TYPE_UDP = 0,
    IMS_PARM_TRANSPORT_TYPE_TCP,
    IMS_PARM_TRANSPORT_TYPE_BUTT = 0xFF,
} ims_parm_transport_type;

typedef struct {
    ims_parm_transport_type transport_type;
    ims_parm_uri_format_type uri_format;
    uint8_t                 header_compact_enabled;
    uint8_t                 forking_flag;
    uint32_t                server_port;
    uint32_t                timer_sip_reg_value;
    uint32_t                subs_reg_expires;
    uint32_t                rsv1;
    uint32_t                rsv2;
    uint32_t                rsv3;
    uint32_t                rsv4;
    uint32_t                sip_socket_keep_alive_value;
    int8_t                  user_agent[IMS_PARM_STRING_SIZE];
    int8_t                  timer_reg;
    int8_t                  sms_format_timer_dereg[NUM_TWO_SIZE];
    uint32_t                tcp_threshold;
} ims_parm_sip;


typedef enum {
    IMS_PARM_SESSION_REFRESH_TYPE_UAC = 0x00,        /* Client Refresh */
    IMS_PARM_SESSION_REFRESH_TYPE_UAS,               /* Server Refresh */
    IMS_PARM_SESSION_REFRESH_TYPE_BUTT = 0xFF,
} ims_parm_session_refresh_type;

typedef enum {
    IMS_PARM_SESSION_REFRESH_METHOD_UPDATE = 0x00,         /* Update */
    IMS_PARM_SESSION_REFRESH_METHOD_REINVITE,              /* Reinvite */
    IMS_PARM_SESSION_REFRESH_METHOD_BUTT = 0xFF,
} ims_parm_session_refresh_method;

typedef struct {
    uint8_t                             session_timer_enabled;
    uint8_t                             pre_condition_enable;
    ims_parm_session_refresh_type       session_refresh_type;
    ims_parm_session_refresh_method     session_refresh_method;
    uint16_t                            session_expires;
    uint8_t                             rtp_inactive_timer[NUM_TWO_SIZE];
} ims_parm_voip;

typedef enum {
    IMS_PARM_AUDIO_CAP_AMR_NB_AND_WB = 0x00,        /* AMR-NB and AMR-WB (AMR-NB preferred) */
    IMS_PARM_AUDIO_CAP_AMR_WB_AND_NB,               /* AMR-WB and AMR-NB (AMR-WB preferred) */
    IMS_PARM_AUDIO_CAP_AMR_NB,                      /* AMR-NB */
    IMS_PARM_AUDIO_CAP_AMR_WB,                      /* AMR-WB */
    IMS_PARM_AUDIO_CAP_EVS_AND_AMR_NB_AND_WB,       /* AMR-NB and AMR-WB and EVS (EVS preferred) */
    IMS_PARM_AUDIO_CAP_EVS = 5,
    IMS_PARM_AUDIO_CAP_TYPE_BUTT
} ims_parm_audio_cap;

typedef enum {
    IMS_PARM_AUDIO_CODE_MODE_OCTECT_ALIGN = 0x00,       /* Octet-aligned Mode */
    IMS_PARM_AUDIO_CODE_MODE_BAND_EFFICIENT,            /* Bandwidth-Efficient Mode */
    IMS_PARM_AUDIO_CODE_MODE_EF_AND_OC,                 /* bandwidth-efficient and octet-aligned Mode */
    IMS_PARM_AUDIO_CODE_MODE_OC_AND_EF,                 /* octet-aligned and bandwidth-efficient Mode */
    IMS_PARM_AUDIO_CODE_TYPE_BUTT
} ims_parm_audio_code_mode;

typedef struct {
    ims_parm_audio_cap                  comm_audio_cap;
    uint8_t                             set_nb_amr_mode_flag;
    uint8_t                             set_wb_amr_mode_flag;
    ims_parm_audio_cap                  nr_audio_cap;
    uint32_t                            nb_amr_mode_set;
    uint32_t                            wb_amr_mode_set;
    ims_parm_audio_code_mode            nb_amr_audio_code_mode;
    ims_parm_audio_code_mode            wb_amr_audio_code_mode;
    uint16_t                            ptimer_value;
    uint8_t                             video_resolution; // 以下参数为保持和IMS一致
    uint8_t                             h264_level;
    uint8_t                             video_fps;
    uint8_t                             cvo_flag;
    uint32_t                            video_bitrate;
} ims_parm_voip_code;

typedef struct {
    uint8_t     conf_factory_uri[IMS_PARM_STRING_SIZE];
    uint8_t     reject_with_486[NUM_THREE_SIZE];
} ims_parm_ss_conf;

typedef struct {
    uint8_t     null;
    uint8_t     aes;
    uint8_t     gcm;
    uint8_t     rsv[1];
} ealgo_capability;

typedef struct {
    uint8_t     gmac;
    uint8_t     sha;
    uint8_t     rsv[2];
} algo_capability;

typedef struct {
    uint8_t                     srtp_flag;
    uint8_t                     sock_support_linger[NUM_THREE_SIZE];
    ealgo_capability            ealgo;
    algo_capability             algo;
} ims_parm_security;

typedef struct {
    uint8_t        dtx_enable;
    uint8_t        rsv[3];
} ims_parm_media;

typedef struct {
    uint8_t     reserved0;
    uint8_t     reserved1;
    uint8_t     reserved2;
    uint8_t     reserved3;
    uint8_t     reserved4;
    uint8_t     reserved5;
    uint8_t     reserved6;
    uint8_t     reserved7;
    uint8_t     reserved8;
    uint8_t     reserved9;
    uint8_t     reserved10;
    uint8_t     reserved11;
    uint8_t     reserved12;
    uint8_t     reserved13;
    uint8_t     reserved14;
    uint8_t     reserved15;
} uint8_nv_stru;

typedef struct {
    uint16_t     reserved0;
    uint16_t     reserved1;
    uint16_t     reserved2;
    uint16_t     reserved3;
    uint16_t     reserved4;
    uint16_t     reserved5;
    uint16_t     reserved6;
    uint16_t     reserved7;
} uint16_nv_stru;

typedef struct {
    uint32_t     reserved0;
    uint32_t     reserved1;
    uint32_t     reserved2;
    uint32_t     reserved3;
    uint32_t     reserved4;
    uint32_t     reserved5;
    uint32_t     reserved6;
    uint32_t     reserved7;
} uint32_nv_stru;

typedef struct {
    uint8_t                 rsp_sip_timeout;
    uint8_t                 image_attr_flag;
    uint8_t                 att_feature_flag;
    uint8_t                 vdf_switch;
    uint8_t                 keep_alive_flag;
    uint8_t                 ipsec_flag;
    uint8_t                 rsv[2];
    uint8_nv_stru           uint8_nv_para[16];
    uint16_nv_stru          uint16_nv_para[16];
    uint32_nv_stru          uint32_nv_para[8];
} ims_parm_ue_capability;

typedef struct {
    uint32_t    timer_t1_value;
    uint32_t    timer_t2_value;
    uint32_t    timer_t4_value;
    uint32_t    timer_ta_value;
    uint32_t    timer_tb_value;
    uint32_t    timer_tc_value;
    uint32_t    timer_td_value;
    uint32_t    timer_te_value;
    uint32_t    timer_tf_value;
    uint32_t    timer_tg_value;
    uint32_t    timer_th_value;
    uint32_t    timer_ti_value;
    uint32_t    timer_tj_value;
    uint32_t    timer_tk_value;
} ims_parm_sip_timer;

typedef struct {
    uint8_t     category;
    uint8_t     urn[EMC_URN_SIZE];
    uint8_t     rsv[2];
} ims_emc_category_urn;

typedef struct {
    ims_emc_category_urn    emc_cat_urn[EMC_CATEGOTY_URN_SIZE];
} ims_nv_emergency_urn;

typedef struct {
    char            phone_context[IMS_PARM_STRING_SIZE];
    char            phone_context_impu[IMS_PARM_STRING_SIZE];
    char            dislay_name[IMS_PARM_STRING_SIZE];
    uint8_t         rsv[1];
} ims_parm_string_switch_value;

typedef struct {
    uint8_t                            single_cause_num;     // 临时被禁原因数量
    uint8_t                            single_cause_list[IMSA_NV_MAX_TEMP_PDN_SINGLE_CAUSE_NUM];     // 临时被禁列表
} imsa_nv_pdn_temp_rej_cause_list;

typedef struct {
    uint8_t                            single_cause_num;     // 永久被禁原因数量
    uint8_t                            single_cause_list[IMSA_NV_MAX_PERM_PDN_SINGLE_CAUSE_NUM];     // 永久被禁列表
} imsa_nv_pdn_perm_rej_cause_list;

typedef struct {
    uint8_t                             temp_forb_feature_flag;     // 临时被禁特性控制开关
    uint8_t                             perm_forb_feature_flag;     // 永久被禁特性控制开关
    uint8_t                             rsv[2];
    imsa_nv_pdn_temp_rej_cause_list     pdn_temp_rej_cause_list;    // PDN临时被拒原因值列表
    imsa_nv_pdn_perm_rej_cause_list     pdn_perm_rej_cause_list;    // pdn永久被拒原因值列表
} imsa_pdn_rej_forbidden_ctrl;

typedef struct {
    uint32_t    max_time;           // RFC5626计算重试时间时的maxtime，单位秒
    uint32_t    base_time;          // RFC5626计算重试时间时的basetime，单位秒
    uint32_t    retry_period;        // 注册失败后周期性重试时间间隔，单位秒
    uint32_t    save_retry_times;    // 保存NV配置的IMS注册失败重新尝试次数,0表示无限次尝试

    imsa_pdn_rej_forbidden_ctrl pdn_rej_forb_ctrl;         // 承载被拒控制模块
} imsa_nv_ims_ctrl;

typedef struct {
    uint8_t user_info_flag;
    uint8_t auth_type;
    uint8_t esim_switch;
    uint8_t attach_for_ims;
    char impi[IMSA_NV_IMPI_LEN];
    char impu[IMSA_NV_IMPU_LEN];
    char domain[IMSA_NV_HOME_NET_DOMAIN_NAME_LEN];
    char pass_word[IMSA_PASSWORD_LEN];
} imsa_nv_ims_config;

typedef struct {
    uint8_t voice_call_on_ims_support_flag;        // IMS语音使能项，1:支持，0:不支持
    uint8_t sms_on_ims_support_flag;              // IMS短信使能项，1:支持，0:不支持
    int16_t call_rsrp_threhold;                   // 呼叫门限值
    uint32_t res_ready_timer_len;                 // 资源预留定时器时长
} imsa_ue_cap;

typedef enum {
    IMSA_PCSCF_DISCOVERY_POLICY_PCO           = 0,      // PCO方式获取P-CSCF
    IMSA_PCSCF_DISCOVERY_POLICY_NV            = 1,      // NV配置P-CSCF
    IMSA_PCSCF_DISCOVERY_POLICY_BUTT          = 0xFF
} imsa_pcscf_discovery_policy;

typedef struct {
    uint32_t                          bit_op_prim_pcscf_addr  : 1;
    uint32_t                          bit_op_sec_pcscf_addr   : 1; // 如果bitOpSecPcscfAddr为1，bitOpPrimPcscfAddr也必须为1
    uint32_t                          bit_op_spare          : 30;

    uint8_t                           prim_pcscf_addr[IMSA_NV_IPV4_ADDR_LEN];
    uint8_t                           sec_pcscf_addr[IMSA_NV_IPV4_ADDR_LEN];
} imsa_nv_pdp_ipv4_pcscf;

typedef struct {
    uint32_t                          bit_op_prim_pcscf_addr  : 1;
    uint32_t                          bit_op_sec_pcscf_addr   : 1; // 如果bitOpSecPcscfAddr为1，bitOpPrimPcscfAddr也必须为1
    uint32_t                          bit_op_spare          : 30;

    uint8_t                           prim_pcscf_addr[IMSA_NV_IPV6_ADDR_LEN];
    uint8_t                           sec_pcscf_addr[IMSA_NV_IPV6_ADDR_LEN];
} imsa_nv_pdp_ipv6_pcscf;

typedef struct {
    imsa_pcscf_discovery_policy pcscf_discover_policy;  // P-CSCF获取策略
    uint8_t                     rsv[3];
    imsa_nv_pdp_ipv4_pcscf       ipv4_pcscf;            // 承载IPv4 P-CSCF信息
    imsa_nv_pdp_ipv6_pcscf       ipv6_pcscf;            // 承载IPv6 P-CSCF信息
} imsa_nv_pcscsf_discovery_policy;

typedef struct {
    uint16_t    ims_min_port;
    uint16_t    ims_max_port;
} ims_sip_port;

typedef struct {
    uint32_t    speech_start;
    uint32_t    speech_end;
    uint32_t    video_start;
    uint32_t    video_end;
} ims_comm_para_config;

typedef enum {
    IMSA_CALL_CCWA_CTRL_BY_NW = 0,
    IMSA_CALL_CCWA_CTRL_BY_UE = 1,
    IMSA_CALL_CCWA_CTRL_MODE_BUTT = 0xFF,
} imsa_call_ccwa_ctrl_mode;

typedef enum {
    IMSA_CALL_CCWAI_MODE_DISABLE = 0,
    IMSA_CALL_CCWAI_MODE_ENABLE = 1,

    IMSA_CALL_CCWAI_MODE_BUTT = 0xFF,
} imsa_call_ccwai_mode;

typedef struct {
    imsa_call_ccwa_ctrl_mode    ccwa_ctrl_mode;
    imsa_call_ccwai_mode        ccwai_mode;
    uint8_t                     rsv[2];
} imsa_nv_call_ims_ccwa_ctrl_mode;

typedef enum {
    NO_SIM_LOCK,
    SIM_LOCK_BLOCK_LIST,
    SIM_LOCK_ALLOW_LIST
} sim_lock_mode;

typedef struct {
    uint8_t                  len;
    uint8_t                  start[MAX_IMSI_MASK_LEN];
    uint8_t                  end[MAX_IMSI_MASK_LEN];
    uint8_t                  res;
} imsi_mask_interval;

typedef struct {
    sim_lock_mode                             mode;
    uint8_t                                   intervals_num;
    uint8_t                                   res[2];
    imsi_mask_interval                        intervals[MAX_SIM_LOCK_LIST_NUM];
} sim_lock_config;

typedef struct {
    uint8_t                                   times;
} usim_retry_times;

/* Content of Sms BCD Address */
typedef struct {
    uint8_t           bcd_len;
    uint8_t           addr_type; /* bcd number type */
    uint8_t           bcd_num[SMS_NV_BCD_NUM_LEN]; /* bcd number array */
} sms_store_bcd_addr;

typedef struct {
    sms_store_bcd_addr  sc_addr;
    uint8_t             cmgf;
    uint8_t             csdh;
    uint8_t             cpms;
    uint8_t             csmp_fo;
    uint8_t             csmp_pid;
    uint8_t             csmp_dcs;
    uint8_t             csmp_vp;
    uint8_t             reserve;
} sms_nv_config_para;

typedef struct {
    uint8_t fast_sleep_switch;
    uint8_t rsv[NUM_THREE_SIZE];
    uint32_t fast_sleep_time;

    uint8_t trans_monitor_switch;
    uint8_t trans_monitor_time;

    uint8_t dhcp_flowctl_switch;
    uint8_t dhcp_flowctl_time;
    uint16_t dhcp_lease_time;

    uint8_t ppp_auth_type;
    uint8_t ppp_echo_max_lost_cnt;

    uint8_t net_discon_is_drop_ul_pkt;
    uint8_t ndis_conn_hold_switch;
    uint8_t ecm_netcard_dial_succ_switch;
    uint8_t flow_ctl_shr_mem_byte;
} taf_nv_config;

typedef struct {
    uint16_t taf_tdd_sa0_dl;
    uint16_t taf_tdd_sa0_ul;
    uint16_t taf_tdd_sa1_dl;
    uint16_t taf_tdd_sa1_ul;
    uint16_t taf_tdd_sa2_dl;
    uint16_t taf_tdd_sa2_ul;
    uint16_t taf_tdd_sa3_dl;
    uint16_t taf_tdd_sa3_ul;
    uint16_t taf_tdd_sa4_dl;
    uint16_t taf_tdd_sa4_ul;
    uint16_t taf_tdd_sa5_dl;
    uint16_t taf_tdd_sa5_ul;
    uint16_t taf_tdd_sa6_dl;
    uint16_t taf_tdd_sa6_ul;
} taf_tdd_ws_config;

typedef struct {
    uint16_t taf_fdd_dl;
    uint16_t taf_fdd_ul;
    uint16_t taf_fdd_scale_thd;
    uint16_t taf_tdd_scale_thd;
    taf_tdd_ws_config normal_sa_config;
    taf_tdd_ws_config ssp_sa_config;
} taf_nv_tcp_ws_config;

typedef struct {
    uint8_t buffer[MAX_FLAG_LEN];
} undetermined_size_buffer;

#ifndef PLATFORM_CORE_H
typedef enum {
    S_MGPIO0  = 0,         // GPIO0_0   C_PINMUX_CTL offset: 0x0300
    S_MGPIO1  = 1,         // GPIO0_1   C_PINMUX_CTL
    S_MGPIO2  = 2,         // GPIO0_2   C_PINMUX_CTL
    S_MGPIO3  = 3,         // GPIO0_3   C_PINMUX_CTL
    S_MGPIO4  = 4,         // GPIO0_4   C_PINMUX_CTL
    S_MGPIO5  = 5,         // GPIO0_5   C_PINMUX_CTL
    S_MGPIO6  = 6,         // GPIO0_6   C_PINMUX_CTL
    S_MGPIO7  = 7,         // GPIO0_7   C_PINMUX_CTL
    S_MGPIO8  = 8,         // GPIO0_8   C_PINMUX_CTL
    S_MGPIO9  = 9,         // GPIO0_9   C_PINMUX_CTL
    S_MGPIO10 = 10,        // GPIO0_10  C_PINMUX_CTL
    S_MGPIO11 = 11,        // GPIO0_11  C_PINMUX_CTL
    S_MGPIO12 = 12,        // GPIO0_12  C_PINMUX_CTL
    S_MGPIO13 = 13,        // GPIO0_13  C_PINMUX_CTL
    S_MGPIO14 = 14,        // GPIO0_14  C_PINMUX_CTL
    S_MGPIO15 = 15,        // GPIO0_15  C_PINMUX_CTL
    S_MGPIO16 = 16,        // GPIO0_16  C_PINMUX_CTL
    S_MGPIO17 = 17,        // GPIO0_17  C_PINMUX_CTL
    S_MGPIO18 = 18,        // GPIO0_18  C_PINMUX_CTL
    S_MGPIO19 = 19,        // GPIO0_19  C_PINMUX_CTL
    S_MGPIO20 = 20,        // GPIO0_20  C_PINMUX_CTL
    S_MGPIO21 = 21,        // GPIO0_21  C_PINMUX_CTL
    S_MGPIO22 = 22,        // GPIO0_22  C_PINMUX_CTL
    S_MGPIO23 = 23,        // GPIO0_23  C_PINMUX_CTL
    S_MGPIO24 = 24,        // GPIO0_24  C_PINMUX_CTL
    S_MGPIO25 = 25,        // GPIO0_25  C_PINMUX_CTL
    S_MGPIO26 = 26,        // GPIO0_26  C_PINMUX_CTL
    S_MGPIO27 = 27,        // GPIO0_27  C_PINMUX_CTL
    S_MGPIO28 = 28,        // GPIO0_28  C_PINMUX_CTL offset: 0x031C
    S_MGPIO29 = 29,        // GPIO0_29  C_PINMUX_CTL
    S_MGPIO30 = 30,        // GPIO0_30  C_PINMUX_CTL
    S_MGPIO31 = 31,        // GPIO0_31  C_PINMUX_CTL
    S_MGPIO32 = 32,        // GPIO0_32  C_PINMUX_CTL
    S_MGPIO33 = 33,        // GPIO0_33  C_PINMUX_CTL
    S_MGPIO34 = 34,        // GPIO0_34  C_PINMUX_CTL
    S_MGPIO35 = 35,        // GPIO0_35  C_PINMUX_CTL
    S_MGPIO36 = 36,        // GPIO0_36  C_PINMUX_CTL
    S_MGPIO37 = 37,        // GPIO0_37  C_PINMUX_CTL
    S_MGPIO38 = 38,        // GPIO0_38  C_PINMUX_CTL
    S_MGPIO39 = 39,        // GPIO0_39  C_PINMUX_CTL
    S_MGPIO40 = 40,        // GPIO0_40  C_PINMUX_CTL
    S_MGPIO41 = 41,        // GPIO0_41  C_PINMUX_CTL
    S_MGPIO42 = 42,        // GPIO0_42  C_PINMUX_CTL
    S_MGPIO43 = 43,        // GPIO0_43  C_PINMUX_CTL
    S_MGPIO44 = 44,        // GPIO0_44  C_PINMUX_CTL
    S_MGPIO45 = 45,        // GPIO0_45  C_PINMUX_CTL
    S_MGPIO46 = 46,        // GPIO0_46  C_PINMUX_CTL
    S_MGPIO47 = 47,        // GPIO0_47  C_PINMUX_CTL
    S_MGPIO48 = 48,        // GPIO0_48  C_PINMUX_CTL
    S_MGPIO49 = 49,        // IO0_49  XO_FREQ_SEL
    S_MGPIO50 = 50,        // IO0_50  SFC_CLK
    S_MGPIO51 = 51,        // IO0_51  SFC_CSN
    S_MGPIO52 = 52,        // IO0_52  SFC_IO0
    S_MGPIO53 = 53,        // IO0_53  SFC_IO1
    S_MGPIO54 = 54,        // IO0_54  SFC_IO2
    S_MGPIO55 = 55,        // IO0_55  SFC_IO3
    S_MGPIO56 = 56,        // IO0_56  SIM_HPD
    S_MGPIO57 = 57,        // IO0_57  JTAG_ENABLE
    S_MGPIO58 = 58,        // IO0_58  RSTN
    S_MGPIO59 = 59,        // IO0_59  USB_BOOT
    S_MGPIO60 = 60,        // IO0_60  USB_VBUS

    PIN_NONE =  61,       // used as invalid/unused PIN number
    ULP_PIN = PIN_NONE,
} pin_t;
#endif

#ifndef UART_H
typedef struct {
    pin_t tx_pin;
    pin_t rx_pin;
    pin_t cts_pin;
    pin_t rts_pin;
} uart_pin_config_t;
#endif

#ifndef LP_UART_PORTING_H
typedef struct {
    uint32_t baudrate;
    uint8_t stopbits;
    uint8_t parity;
    uint8_t sw_flow_control;
    uint8_t extra_cfg;
} at_uart_config;
#endif

typedef struct {
    uint8_t remote_wakeup_type;
    uint8_t ndis_dial_type;
    uint8_t net_card_type;
    uint8_t ppp_dial_type;
} usb_init_config;

typedef struct {
    uint8_t                          bit_get_gnss_cap_by_nv;      /* bit值为1，表示通过NV获取；为0表示通过MTA获取 */

    uint8_t                          bit_modem_orig;              /* bit值为1,表示允许modem发起位置信息请求，0表示不允许 */
    uint8_t                          bit_gps_sup_flag;            /* bit值为1，表示支持GPS测量，为0不支持GPS */
    uint8_t                          bit_period_pro_ctrl_flag;
} lpp_nv_long_bit;

typedef struct {
    uint8_t     bit_access_type_ext;
    uint8_t     access_types_cnt;
    uint8_t     access_types;
} lpp_nv_access_type;

typedef struct {
    uint8_t     bit_gnss_id_bitmap_ext;
    uint8_t     us_gnss_ids_cnt;
    uint16_t    us_gnss_ids;
} lpp_nv_gnss_id_bitmap;

typedef struct {
    uint8_t                             bit_assist_sup_list_ext;
    uint8_t                             bit_fta_sup;

    lpp_nv_access_type                  fta_support;
    lpp_nv_gnss_id_bitmap               gnss_system_time;
} lpp_nv_gnss_ref_time_sup;

typedef struct {
    uint8_t                             bit_gnss_ref_loc_ext;
} lpp_nv_gnss_ref_loc_sup;

typedef struct {
    uint8_t                             bit_gnss_iono_sup_ext;
    uint8_t                             iono_model;
    uint8_t                             iono_model_len;
} lpp_nv_gnss_iono_model;

typedef struct {
    uint8_t                             bit_com_assist_sup_list_ext;
    uint8_t                             bit_ref_time_sup;
    uint8_t                             bit_ref_loc_sup;
    uint8_t                             bit_ionospheric_model_sup;
    uint8_t                             bit_earth_orientation_para_sup;
    lpp_nv_gnss_ref_time_sup            ref_time_sup;
    lpp_nv_gnss_ref_loc_sup             ref_loc_sup;
    lpp_nv_gnss_iono_model              iono_model_sup;
} lpp_nv_gnss_com_assist_sup;

typedef struct {
    uint8_t                             bit_gnss_id_ext;
    uint8_t                             en_gnss_id;
} lpp_nv_gnss_id;

typedef struct {
    uint8_t                             bit_sbas_id_ext;
    uint8_t                             en_sbas_id;
} lpp_nv_gnss_sbas_id;

typedef struct {
    uint8_t                             bit_nav_model_sup_ext;
    uint8_t                             bit_clock_model;
    uint8_t                             bit_orbit_model;
    uint8_t                             clock_model;
    uint8_t                             clock_model_num;
    uint8_t                             orbit_model;
    uint8_t                             orbit_model_num;
} lpp_nv_gnss_mode_sup;

typedef struct {
    uint8_t                             bit_almanac_sup_ext;
    uint8_t                             bit_almanac;
    uint8_t                             almanac_model;
    uint8_t                             almanac_model_num;
} lpp_nv_almanac_sup;

typedef struct {
    uint8_t                             bit_acq_assist_sup_ext;
    uint8_t                             bit_confidence_sup_r10;
    uint8_t                             bit_doppler_uncertain_ext_sup;
    uint8_t                             confidence_sup_r10;
    uint8_t                             doppler_uncertain_ext_sup_r10;
} lpp_nv_acq_assist_sup;

typedef struct {
    uint8_t                         gnss_signal_ids;
    uint8_t                         gnss_valid_time_sup;
} lpp_nv_diff_correct_sup;

typedef struct {
    uint8_t                         bit_bsd_diff_correct;
    uint8_t                         gnss_signal_ids;
    uint8_t                         bds_grid_model_sup;
} lpp_nv_bds_info_sup;

typedef struct {
    uint8_t                          bit_assist_sup_ext;
    uint8_t                          bit_sbas_id;
    uint8_t                          bit_tim_model_sup;
    uint8_t                          bit_diff_correct_sup;
    uint8_t                          bit_nav_model_sup;
    uint8_t                          bit_real_time_sup;
    uint8_t                          bit_data_bit_sup;
    uint8_t                          bit_acq_assist_sup;
    uint8_t                          bit_almanac_sup;
    uint8_t                          bit_utc_model_sup;
    uint8_t                          bit_aux_info_sup;
    uint8_t                          bit_bds_info_sup;

    lpp_nv_gnss_id                      gnss_id;
    lpp_nv_gnss_sbas_id                 gnss_sbas_id;
    lpp_nv_gnss_mode_sup                nav_model_sup;
    lpp_nv_acq_assist_sup               acq_assist_sup;
    lpp_nv_almanac_sup                  alamanac_sup;
    lpp_nv_diff_correct_sup             diff_correct_sup;
    lpp_nv_bds_info_sup                 bds_info;
} lpp_nv_gnss_sup_element;

typedef struct {
    uint8_t                                     ul_support_element_num;
    lpp_nv_gnss_sup_element                     ast_gnss_gen_sup_element_array[LPP_GNSS_GEN_ASSIST_NUM];
} lpp_nv_gnss_gen_assist_sup;

typedef struct {
    uint8_t                             bit_assist_sup_list_ext;
    lpp_nv_gnss_com_assist_sup          gnss_com_assist_sup;
    lpp_nv_gnss_gen_assist_sup          gnss_gen_assist_sup;
} lpp_nv_gnss_assist_sup_list;

typedef struct {
    uint8_t                          bit_Signal_id_ext;
    uint8_t                           gnss_signal_ids;
} lpp_nv_gnss_signal_id;

typedef struct {
    uint8_t                          bit_position_mode_ext;
    uint8_t                           pos_mode_len;
    uint8_t                           positioning_modes;
} lpp_nv_gnss_positioning_modes;

typedef struct {
    uint8_t                             bit_fta_meas_sup_ext;

    lpp_nv_access_type                  access_types;
    lpp_nv_gnss_positioning_modes       mode;
} lpp_nv_gnss_fat_meas_sup;

typedef struct {
    uint8_t                              bit_support_element_ext;
    uint8_t                             bit_sbas_id;
    uint8_t                             bit_fta_meas_sup;
    uint8_t                             bit_velocity_meas_sup;
    lpp_nv_gnss_id                      gnss_id;
    lpp_nv_gnss_positioning_modes       agnss_modes;
    lpp_nv_gnss_signal_id               gnss_signal_ids;
    lpp_nv_gnss_fat_meas_sup            fta_meas_sup;
} lpp_nv_gnss_support_element;

typedef struct {
    uint8_t                                     ul_support_element_num;
    lpp_nv_gnss_support_element                 ast_gnss_support_element_array[LNAS_GNSS_SUPPORT_LIST_NUM];
} lpp_nv_gnss_support_list;

typedef struct {
    uint8_t                            bit_loc_coordinate_type_ext;
    uint8_t                            b_ellipsoid_point;
    uint8_t                            b_ellipsoid_point_with_uncertainty_circle;
    uint8_t                            b_ellipsoid_point_with_uncertainty_ellipse;

    uint8_t                            b_polygon;
    uint8_t                            b_ellipsoid_point_with_altitude;
    uint8_t                            b_ellipsoid_point_with_altitude_and_uncertainty_ellipsoid;
    uint8_t                            b_ellipsoid_arc;
} lpp_nv_gnss_loc_coordinate_type;

typedef struct {
    uint8_t                             bit_velocity_type_ext;
    uint8_t                                b_horizontal_velocity;
    uint8_t                                b_horizontal_with_vertical_velocity;
    uint8_t                                b_horizontal_velocity_with_uncertainty;
    uint8_t                                b_horizontal_with_vertical_velocity_and_uncertainty;
} lpp_nv_gnss_velocity_type;

typedef struct {
    uint8_t                                  bit_gnss_provide_cap_ext;
    uint8_t                                  bit_gnss_support_list;
    uint8_t                                  bit_assist_data_sup_list;
    uint8_t                                  bit_loc_coordinate_types;
    uint8_t                                  bit_velocity_types;
    lpp_nv_gnss_support_list                 gnss_sup_list;
    lpp_nv_gnss_assist_sup_list              gnss_assist_sup_list;
    lpp_nv_gnss_loc_coordinate_type          loc_coordinate_type;
    lpp_nv_gnss_velocity_type                velocity_types;
} lpp_gnss_cap_cfg_nv;

typedef struct {
    lpp_nv_long_bit                     st_lpp_nv_long_bit;
    lpp_gnss_cap_cfg_nv                 st_lpp_agnss_cap_nv;
    uint16_t                            us_re_trans_timer_len;  /* 上行空口消息重传定时器时长，单位: ms */
    uint16_t                            us_attempe_trans_cnt;   /* 上行消息尝试传输的总的次数 */
    uint8_t                             lpp_layer_switch;
    uint8_t                             lpp_layer_norm;
    uint8_t                             lpp_layer_info;
    uint8_t                             lpp_layer_warn;
    uint8_t                             lpp_layer_err;
    uint32_t                            ul_response_time_allowance; /* response time 定时器余量，单位: ms */
} lpp_nv_config_para;

// add by unionman start
typedef struct tag_config_args
{
    uint32_t    mode;
    uint32_t    bsmode;
    uint32_t    recv_data_format;
    uint32_t    auto_update;
    uint8_t   ip[64+1];
    uint32_t  port;
    uint32_t   lifetime;
    uint32_t    security_mode;
    uint8_t     psk[16 + 1];
    uint32_t    psk_len;
    uint8_t     pskid[15 + 1];
    uint32_t    rsp_timeout;                        //ack timeout rang:[2~20]s   default:2s
    uint32_t    obs_autoack;                        //automatically respond to subscription requests. 0:no, 1:yes
    uint32_t    auth_enable;                        //Authentication connectio. 0:no, 1:yes
    uint8_t     auth_code[16 + 1];
    uint32_t    write_format;                       //Output format for writing operation data. 0:hex, 1:string
    uint32_t    buf_URC_mode;                       //Downlink data cache.  0:no, 1:yes
    //Configuration of downlink data cache. 0:no cahe, 1:only cache the downlink write data, 2:only cache Downlink execution data, 3:both
    uint32_t    buf_cfg;
} lwm2m_config_s;

typedef struct {
    bool is_block;
    uint32_t token_len;
    uint32_t in_use;
    uint32_t block_more;
    uint32_t block_size;
    uint32_t ota_mid;
    uint32_t block_num;
    uint32_t reboot_block_num;
    uint32_t block_offset;
    uint32_t uri_len;
    char* uri;
    char* token;
    uint32_t transferred_bytes;
    uint32_t reboot_transferred_bytes;
} lwm2m_fw_record_s;

typedef struct {
    char buffer[8];
} size_of_8_buffer_s;

typedef char undetermined_size_string[0];

typedef struct {
    unsigned int format;
    unsigned char token[8]; 
    unsigned int tokenLen;
    unsigned int counter;
} fota_watcher_s;

typedef struct {
    uint8_t platform;
    uint8_t endpoint_name_mode;
    char other_endpoint_name[64];
    uint8_t binding_mode;
} cm_lwm2m_cfg_s;

typedef struct
{
    uint8_t   ipv4Dns[DNS_NUM][IPV4_ADDR_LEN];
    uint8_t   ipv6Dns[DNS_NUM][IPV6_ADDR_LEN];
}ip_dns_cfg_s;

typedef struct {
    uint8_t dial_mode;
    uint8_t auto_dial;
    uint8_t dial_workmode;
    uint8_t nicmaxcnt;
    uint8_t auto_dial_conn_if;
    uint8_t dial_cid;
    uint8_t dhcp_en;
    uint8_t dhcp_ip[4];
    uint8_t dhcp_start;
    uint8_t dhcp_end;
    int lease_time;
    bool mdialupcfg_auto_dial_is_set;
}mdialupcfg_info_t;

typedef enum
{
    DM_TEST_PLATFORM = 0x0,
    DM_COMMERCIAL_PLATFORM = 0x1
} AutoRegisterDmPlatform_ConfigE;

//ICAT EXPORTED ENUM
typedef enum
{
    AUTO_REGISTER_CLOSE = 0x0,
    AUTO_REGISTER_OPEN = 0x1,
    AUTO_REGISTER_TYPE_MAX = 0xFF,
} AutoRegister_ConfigE;
#define DM_REG_48_LEN                   48
#define DM_REG_32_LEN                   32
#define DM_REG_16_LEN                   16
#define DM_REG_8_LEN                    8
#define DM_REG_255_LEN                  255

typedef struct {
    unsigned int    enable;
    unsigned int    updatePeriod;
    uint8_t         appkey[DM_REG_16_LEN + 1];
    uint8_t         password[DM_REG_48_LEN + 1];
    uint8_t         host[DM_REG_48_LEN + 1];
    unsigned int    port;
    uint8_t         appinfo[DM_REG_255_LEN + 1];
    unsigned int    tmType;
    uint8_t         szDMv[DM_REG_16_LEN + 1];
    uint8_t         mac[DM_REG_48_LEN + 1];
    uint8_t         cpu[DM_REG_16_LEN + 1];
    uint8_t         ram[DM_REG_8_LEN + 1];
    uint8_t         rom[DM_REG_8_LEN + 1];
    uint8_t         gpu[DM_REG_16_LEN + 1];
    uint8_t         board[DM_REG_16_LEN + 1];
    uint8_t         osver[DM_REG_16_LEN + 1];
    uint8_t         firmver[DM_REG_16_LEN + 1];
    uint8_t         firmName[DM_REG_16_LEN + 1];
    uint8_t         nettype[DM_REG_16_LEN + 1];
    uint8_t         volte[DM_REG_8_LEN + 1];
    uint8_t         phonenum[DM_REG_16_LEN + 1];
    uint8_t         account[DM_REG_16_LEN + 1];
    uint8_t         location[DM_REG_16_LEN + 1];
    uint8_t         rtMac[DM_REG_48_LEN + 1];
    uint8_t         btMac[DM_REG_48_LEN + 1];
    uint8_t         brand[DM_REG_16_LEN + 1];
    uint8_t         model[DM_REG_32_LEN + 1];
    uint8_t         tmplid[DM_REG_16_LEN + 1];
    uint8_t         batcap[DM_REG_16_LEN + 1];
    uint8_t         scrnsz[DM_REG_16_LEN + 1];
    uint8_t         resolution[DM_REG_16_LEN + 1];
    unsigned int    wearing;
    } mdmpcfg_t;

typedef struct {
     char host[128 + 2];
     char clientid[128 + 2];
     char username[128 + 2];
     char password[128 + 2];
     char sub_topic[128 + 2];
     char pub_topic[128 + 2];

     int32_t  port;
     int32_t  uartchannel;
     int32_t  uartchannel_status;
     int32_t  h_connec_status ;
     int keeplive;
 } hdwlcfg_e;

typedef struct {
     hdwlcfg_e mqclient[2];
} hdwlcfg_t;

typedef struct {
    uint8_t type;
    uint8_t cid;
    uint8_t urc;
}qi_pos_qnetdevctl_t;


typedef enum{
    USBAT = 0x0,
    USBMODEM,
    UART1,
    ALL_PORT,
    PORT_MAX_TYPE
} um_urc_port_type_e;


typedef struct {
    um_urc_port_type_e port;
} um_urc_port_t;

typedef struct {
    uint8_t write_flag;
    uint8_t ssl_id;
    char ca_cert_name[65];
    char client_cert_name[65];
    char client_key_name[65];
    char psk_name[65];
} ssl_id_cert_t;

typedef struct {
    ssl_id_cert_t certs[6];
} ssl_id_cert_all_t;

typedef struct {
    uint16_t risignaltype;
    uint16_t delay_time;
    uint16_t other_typeri;
    uint16_t other_pulse_duration;
    uint16_t other_pulse_count;
    uint16_t ring_typeri;
    uint16_t ring_pulse_duration;
    uint16_t ring_pulse_count;
}RI_CFG_S;

typedef struct {
    uint8_t enable;
    uint8_t user_cfg_flag;
    uint8_t gpio_num;
} netlight_cfg_t;

typedef struct {
    uint8_t enable;
    uint8_t gpio_num;
    uint8_t valid_level;
} status_light_cfg_t;

typedef struct {
    uint16_t mode;
    uint8_t s_ip[4];
    uint16_t s_port;
    uint16_t rpt_period;
    uint16_t data_type;
    uint16_t autostop;
    uint16_t resend_times;
    uint16_t wakeup_data_len;
    uint8_t send_data[129];
    uint8_t wakeup_data[129];
}tuokuohb_cfg_t;

typedef struct{
    uint8_t index;
    uint8_t apn_name[APN_NAME_MAX];
    uint8_t auth_type;
    uint8_t username[APN_USERNAME_MAX];
    uint8_t password[APN_PASSWORD_MAX];
}apnlist_info_s;

typedef struct {
    uint8_t apn_num;
    uint8_t cur_act_index;
    apnlist_info_s apn[APN_NUM_MAX];
}apnlist_cfg_s;

typedef struct {
    uint16_t on_off;
    uint16_t period;
}tk_wakeup_cfg_s;


typedef struct {
    uint8_t enable;
    int low_vbat;
    int high_vbat;
} gtvrictr_cfg_nv_t;

typedef struct {
    uint8_t on_off;
    int period;
}TUOKUOTIME_S;

typedef struct {
    uint8_t net_cfg_bitmap;
} net_config_t;

typedef struct {
    char server_ip[64];
    uint16_t port;
}LWM2M_SERVER_S;

typedef struct {
    char server_ip[64];
    uint16_t port;
    uint8_t bs_mode;
    uint8_t dtls_swt;
}LWM2M_ONENET_CFG_S;

typedef struct {
    uint16_t oos_delay_rpt_s;
}oos_delay_rpt_cfg_t;

typedef struct {
    uint8_t index;
    uint8_t apn[APN_NAME_MAX];           // APN值
    uint8_t auth_type;                // 认证类型
    uint8_t username[APN_USERNAME_MAX];  // 用户名
    uint8_t password[APN_PASSWORD_MAX];  // 密码
}hist_apn_cfg_t;

typedef struct {
    uint8_t reg_timeout_s;
}reg_timeouts_t;

typedef struct {
    uint8_t uplmn[UPLMN_LIST_MAX][PLMN_PROTOCOL_FORMAT_LEN];
    uint8_t ehplmn[EHPLMN_LIST_MAX][PLMN_PROTOCOL_FORMAT_LEN];
    uint8_t fplmn[FPLMN_LIST_MAX][PLMN_PROTOCOL_FORMAT_LEN];
} umplmn_cfg_t;

#if 1
typedef enum
{
    GNSS_DEFAULT_NONE = 0x0,
    GNSS_DEFAULT_PASS = 0x1
} UM_GNSS_FAC_CFG_E;

typedef struct {
    UM_GNSS_FAC_CFG_E test_flag;
}UM_GNSS_FAC_S;

#define DGNSS_IP_ADDRESS_LEN 64
#define DGNSS_MOUNT_POINT_LEN 64
#define DGNSS_ACCOUNT_LEN 16
#define DGNSS_PASSWORD_LEN 16

#define AGNSS_BUFFER_LEN    128

typedef struct {
    unsigned char   ip_addr[DGNSS_IP_ADDRESS_LEN];      // 域名或ip地址
    unsigned short  port;                               // 端口号
    unsigned char   mount_point[DGNSS_MOUNT_POINT_LEN]; // 挂载点
    unsigned char   user_name[DGNSS_ACCOUNT_LEN];       // 差分账号
    unsigned char   password[DGNSS_PASSWORD_LEN];       // 差分密码
    unsigned short  timer;                              // GGA上报频率定时时间
}UM_NTRIP_CFG_S;

typedef struct {
    uint32_t     agnss;
    char         domain_url[AGNSS_BUFFER_LEN];       // AGNSS服务器域名
    char         cid[AGNSS_BUFFER_LEN];              // AGNSS服务器账号
    char         base64_pwd[AGNSS_BUFFER_LEN];       // AGNSS服务器Base64密码
}UM_AGNSS_CFG_S;

typedef struct {
    uint32_t                    chip;
    uint32_t                    onoff;
    uint32_t                    baudRate;
    uint32_t                    satType;
    uint32_t                    msgType;
    uint32_t                    output;
    UM_NTRIP_CFG_S              ntrip_cfg;
    UM_AGNSS_CFG_S              agnss_cfg;
}UM_GNSS_CFG_S;

#define APPCODE_LEN    64
typedef struct {
    uint8_t         appcode[APPCODE_LEN];
}um_lbs_nv_cfg_t;

#else
typedef struct {
    unsigned char   ip_addr[DGNSS_IP_ADDRESS_LEN];      // 域名或ip地址
    unsigned short  port;                               // 端口号
    unsigned char   mount_point[DGNSS_MOUNT_POINT_LEN]; // 挂载点
    unsigned char   user_name[DGNSS_ACCOUNT_LEN];       // 差分账号
    unsigned char   password[DGNSS_PASSWORD_LEN];       // 差分密码
    unsigned short  timer;                              // GGA上报频率定时时间

}UM_NTRIP_CFG_S;

#define AGNSS_BUFFER_LEN    128

//ICAT EXPORTED STRUCT
typedef struct {
    UM_GNSS_AGNSS_E agnss;
    char         domain_url[AGNSS_BUFFER_LEN];       // AGNSS服务器域名
    char         cid[AGNSS_BUFFER_LEN];              // AGNSS服务器账号
    char         base64_pwd[AGNSS_BUFFER_LEN];       // AGNSS服务器Base64密码

}UM_AGNSS_CFG_S;

/* GNSS配置结构体 */
//ICAT EXPORTED STRUCT
typedef struct {
    UM_GNSS_CHIP_PROVIDER_E     chip;
    UM_GNSS_ONOFF_E             onoff;
    UM_GNSS_BAUD_E              baudRate;
    UM_GNSS_SAT_TYPE            satType;
    UM_GNSS_MSG_TYPE            msgType;
    UM_NMEA_OUTPUT_E            output;
    UM_NTRIP_CFG_S              ntrip_cfg;
    UM_AGNSS_CFG_S              agnss_cfg;
}UM_GNSS_CFG_S;

/* GNSS产测标志NVM start */
//ICAT EXPORTED ENUM
typedef enum
{
    GNSS_DEFAULT_NONE = 0x0,
    GNSS_DEFAULT_PASS = 0x1

} UM_GNSS_FAC_CFG_E;

//ICAT EXPORTED STRUCT
typedef struct {
    UM_GNSS_FAC_CFG_E test_flag;

}UM_GNSS_FAC_S;


#endif

#define UM_MIDEA_LICENSE_LEN_MAX    (2048)

typedef struct {
    uint8_t data[UM_MIDEA_LICENSE_LEN_MAX];
}um_midea_license_info_t;

#define MIDEA_LBS_LEN 32

typedef struct{
    uint8_t app_key[MIDEA_LBS_LEN];
    uint8_t app_secret[MIDEA_LBS_LEN];
    uint8_t access_number[MIDEA_LBS_LEN];
}MIDEA_LBS_CFG_S;

typedef struct{
    uint8_t quota;
    uint8_t remain;
}MIDEA_LBS_NUM_S;

typedef struct {
    uint8_t  server_ip[64]; //[IP_MAX_LENGTH];
    uint16_t port;
    uint8_t  auto_reg_en;
    uint8_t  lifetime_swt;
    uint32_t lifetime;

    uint8_t  dtls_mode;
    uint8_t  psk[17];    //[PSK_LEN + 1];
    uint8_t  pskid[16];  //[PSK_ID_LEN + 1];
    uint8_t  reserve[2];
}CTWING_LWM2M_CFG_S;

typedef struct {
    uint8_t  server_ip[64];
    uint16_t port;
    uint8_t  bs_mode;

    uint8_t  rsp_timeout;
    
    uint8_t  obs_autoack;
    
    uint8_t  auth_mode;
    uint8_t  auth_code[17];
    
    uint8_t  dtls_mode;
    uint8_t  psk[16];

    uint8_t  write_format;
    uint8_t  buf_urc_cfg;
    uint8_t  buf_urc_mode;
    uint8_t  reserve;
}ONENET_LWM2M_FLASH_CFG_S;

typedef struct {
    uint8_t state;
    uint8_t result;
    uint8_t platform;
    uint8_t reserve; 
} UM_LWM2M_FOTA_INFO_S;

typedef struct {
    uint32_t format;
    uint32_t tokenLen;
    uint32_t counter;
    uint8_t  token[8]; 
} UM_LWM2M_FOTA_WATCHER_S;

typedef struct 
{
    uint32_t is_use;
    uint32_t block_more;
    uint32_t block_num;
    uint32_t block_offset;
    uint32_t block_size;
} lwm2m_firmware_record_t;
// add by unionman end
typedef struct {
    uint8_t support;
    uint8_t rsv1;
    uint16_t timer_len;
} lwip_socket_nv;

typedef struct {
    _Bool       delay_switch;
    uint8_t       rsv[3];
    uint16_t      effplmn_count;
    uint16_t      efepsloci_count;
    uint16_t      efepsnsc_count;
    uint16_t      efplmnwact_count;
} usim_delay_update_file;

#define CTWING_FOTA_VERSION_LEN  32
#define CTWING_FOTA_MODULE_LEN  16
#define CTWING_FOTA_HOSTNAME_LEN  128
#define CTWING_FOTA_DEVICEID_LEN  64
#define CTWING_FOTA_USERNAME_LEN  64
#define CTWING_FOTA_PASSWORD_LEN  64

typedef struct {
    int32_t result;
    int32_t taskId;
    char module[CTWING_FOTA_MODULE_LEN];
    char version[CTWING_FOTA_VERSION_LEN];
    char hostname[CTWING_FOTA_HOSTNAME_LEN];
    char deviceId[CTWING_FOTA_DEVICEID_LEN];
    char username[CTWING_FOTA_USERNAME_LEN];
    char password[CTWING_FOTA_PASSWORD_LEN];
}ctwing_fota_info_t;

#define CT_STRING_LEN 128
typedef struct{
    char hostname[CT_STRING_LEN + 4];
    char username[CT_STRING_LEN + 4];
    char password[CT_STRING_LEN + 4];
    char clientid[CT_STRING_LEN + 4];
    int32_t port;
    int32_t mqtt_version;
    int32_t keepalive;
    int32_t clean_session;
    int32_t ssl_enable;
}ct_mqtt_cfg_t;

typedef enum{
    CT_AUTH_CLOSE = 0,
    CT_AUTH_MQTT,
    CT_AUTH_CLOSE_ALL,
    CT_AUTH_TYPE_MAX = 0xFF,
}ctwing_rep_type_e;

typedef struct{
    ct_mqtt_cfg_t auth_mqtt_config;
    ctwing_rep_type_e rep_type;
}ctwing_cfg_t;

#define AUTO_REGISTER_URL_LEN 64  // URL最大长度
#define AUTO_REGISTER_ICCID_LEN 32  // ICCID最大长度
#define AUTO_REG_SWVER_LEN               32
#define AUTO_REG_REGVER_LEN              6
#define AUTO_REG_MEID_LEN                16
#define AUTO_REG_MODEL_LEN               20
#define AUTO_REG_UETYPE_LEN              4
#define AUTO_REG_ACCESSTYPE_LEN          1
#define AUTO_REG_MACIDE_LEN              20
#define AUTO_REG_OSVERSION_LEN           32
#define AUTO_REG_MSPLVER_LEN              8
#define AUTO_REG_ROM_LEN                  5
#define AUTO_REG_RAM_LEN                  5
#define AUTO_REG_NETTYPE_LEN              4
#define AUTO_REG_VOTLESTAT_LEN            4
typedef enum{
    MODE_ONE = 0x0,
    MODE_TWO = 0x1
}AutoRegUrlMode_E;

typedef struct{
    AutoRegister_ConfigE status;
    char swver[AUTO_REG_SWVER_LEN + 1];
    char auto_url[AUTO_REGISTER_URL_LEN + 1];
    AutoRegUrlMode_E url_mode;
    char ct_regver[AUTO_REG_REGVER_LEN + 1];          //自注册格式版本号
    char ct_meid[AUTO_REG_MEID_LEN + 1];           //终端的串号
    char ct_uetype[AUTO_REG_UETYPE_LEN + 1];         //终端类型
    char ct_accesstype[AUTO_REG_ACCESSTYPE_LEN + 1];      //使用数据通道的类型：1~2{1 代表移动数据，2 代表 WIFI}
    char ct_odlswver[AUTO_REG_SWVER_LEN + 1]; 
    char ct_mlplver[AUTO_REG_MSPLVER_LEN + 1];         // MLPL 版本号
    char ct_msplver[AUTO_REG_MSPLVER_LEN + 1];         // MSPL 版本号

    char model[AUTO_REG_MODEL_LEN + 1];              //model
    char osversion[AUTO_REG_OSVERSION_LEN + 1];          //操作系统版本号
    char rom[AUTO_REG_ROM_LEN + 1];                 //rom信息
    char ram[AUTO_REG_RAM_LEN + 1];                 //ram信息
    char macid[AUTO_REG_MACIDE_LEN + 1];              //终端 Mac 地址
    char netType[AUTO_REG_NETTYPE_LEN + 1];             //网络类型
    char votlestat[AUTO_REG_VOTLESTAT_LEN + 1];           //votle开关状态

    char iccid_value[AUTO_REGISTER_ICCID_LEN + 1];  // ICCID值
}AutoRegister_Config_S;

typedef struct {
    int32_t need_upgrade;
    int32_t src_offset;
    int32_t len;
    char src_partition[32];
    char dest_partition[32];
} ocapp_cover_cfg_t;

#endif /* __NV_COMMON_H__ */
