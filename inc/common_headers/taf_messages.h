/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: xxx
 * Author:
 * Create:
 */

#ifndef TAF_MESSAGES_H
#define TAF_MESSAGES_H

#include "stack_message.h"
#include "pdcp_messages.h"
#include "esm_messages.h"
#include "emm_messages.h"
#include "esm_public.h"
#include "nas_messages.h"
#include "taf_ip_info.h"
#include "taf_lfs_net.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

#define PCSCF_ADDR_MAX_NUM           4
#define MAX_PREFIX_NUM_IN_RA         6

typedef enum {
    TAF_MSG_BASE = msg_base(TAF) | msg_verbosity(NORMAL),
    TAF_INIT_IND,
    TAF_DEINIT_IND,

    NDIS_DIAL_SETUP_REQ,
    NDIS_DIAL_SETUP_CNF,
    NDIS_DIAL_STATE_IND,
    NDIS_DIAL_SETDOWN_REQ,
    NDIS_DIAL_SETDOWN_CNF,
    NDIS_IPV4_PDN_CFG_IND,
    NDIS_IPV6_PDN_CFG_IND,
    NDIS_PDN_REL_IND,
    NDIS_PDP_RELEASE_IND,
    NDIS_USB_CON_STATE_IND,

    NDCLIENT_PDP_ACT_IND,
    NDCLIENT_PDP_DEACT_IND,
    NDCLIENT_DL_DATA_IND,
    CDS_IPV6_RA_INFO_IND,

    CDS_UL_DATA_REQ,
    CDS_UL_PPP_DATA_REQ,
    CDS_UL_NDIS_DATA_REQ,
    CDS_UL_LWIP_DATA_REQ,
    CDS_RATE_QUERY_REQ,
    CDS_RATE_QUERY_CNF,

    PPP_DATA_REQ,
    PPP_DATA_NOTIFY_IND,
    PPP_DIAL_SETUP_REQ,
    PPP_DIAL_SETDOWN_REQ,
    PPP_PDN_CFG_IND,
    PPP_IPV6_PDN_CFG_IND,
    PPP_PDN_REL_IND,
    PPP_USB_DISCON_IND,
    TAF_CID_STATUS_IND,
    TAF_UL_SUSPEND_RECOVER_IND,
    NDIS_E5_HANDOVER_REQ,
    NDIS_E5_HANDOVER_CNF,
} taf_msg_id;

typedef enum {
    TAF_TIMER_BASE = (msg_base(TAF) | msg_verbosity(NORMAL)) + 0x30,
    CDS_FAST_SLEEP_TIMER,
    CDS_TX_MONITOR_TIMER,
    CDS_LOOPBACK_B_TIMER,
    CDS_RATE_QUERY_AT_TIMER,
    CDS_RATE_QUERY_RATE_ADAPT_TIMER,
    NDIS_DHCP_ARP_TIMER,
    NDIS_DHCP_FLOWCTL_PANIC_TIMER,
    PPP_NEGO_TIMER,
    PPP_IPCP_PEND_TIMER,
    PPP_IPV6CP_PEND_TIMER,
    PPP_LCP_ECHO_TIMER,
    PPP_CHAP_RESEND_TIMER,
    PPP_FSM_LCP_RESEND_TIMER,
    PPP_FSM_IPCP_RESEND_TIMER,
    PPP_FSM_IPV6CP_RESEND_TIMER,
    NDIS_MULTI_SEND_TIMER,
    TAF_TIMER_BUTT,
} taf_timer_msg_id;

typedef enum {
    NDIS_DHCP_FLOWCTL_TRIGGER,
    TAF_TASK_SET_TASK_TO_NOTIFY_ERR,
    TAF_CREATE_NDIS_MUTEX_ERR,
    TAF_TASK_CREATE_QUEUE_FAIL,
    TAF_CREATE_SEMAPHORE_ERR,
} taf_panic_msg_id;

typedef enum {
    TIMER_ACTION_START = 0,
    TIMER_ACTION_RESTART
} timer_start_type;

typedef nb_iot_timer_expiry_ind cds_rate_query_timer_t;
typedef nb_iot_timer_expiry_ind cds_fast_sleep_timer_t;
typedef nb_iot_timer_expiry_ind cds_tx_monitor_timer_t;
typedef nb_iot_timer_expiry_ind cds_loopback_b_timer_t;
typedef nb_iot_timer_expiry_ind ndis_dhcp_arp_timer_t;
typedef nb_iot_timer_expiry_ind ndis_dhcp_flowctl_panic_timer_t;
typedef nb_iot_timer_expiry_ind ppp_nego_timer_t;
typedef nb_iot_timer_expiry_ind ppp_ipcp_pend_timer_t;
typedef nb_iot_timer_expiry_ind ppp_ipv6cp_pend_timer_t;
typedef nb_iot_timer_expiry_ind ppp_lcp_echo_timer_t;
typedef nb_iot_timer_expiry_ind ppp_chap_resend_timer_t;
typedef nb_iot_timer_expiry_ind ppp_fsm_lcp_resend_timer_t;
typedef nb_iot_timer_expiry_ind ppp_fsm_ipcp_resend_timer_t;
typedef nb_iot_timer_expiry_ind ppp_fsm_ipv6cp_resend_timer_t;
typedef nb_iot_timer_expiry_ind ndis_multi_send_timer_t;

typedef stack_empty_message_t taf_init_ind_t;
typedef stack_empty_message_t taf_deinit_ind_t;
typedef stack_empty_message_t ppp_usb_discon_ind_t;

typedef struct {
    stack_message_header_t    header;
    uint8_t                   cid;
} ndis_e5_handover_req_t;

typedef struct {
    stack_message_header_t    header;
    uint8_t                   cid;
    int                       ret;
} ndis_e5_handover_cnf_t;

typedef enum {
    STATE_DISCONNECT = 0,
    STATE_CONNECT = 1,
} taf_conn_state;

typedef struct {
    stack_message_header_t    header;
    uint8_t                   cid;
    bool                      ipv4_conn;
    bool                      ipv6_conn;
    taf_conn_state            ipv4_state;
    taf_conn_state            ipv6_state;
} ndis_dial_state_ind_t;

typedef struct {
    stack_message_header_t    header;
    uint8_t                   usb_state;
} ndis_usb_con_state_ind_t;

typedef struct {
    stack_message_header_t    header;
    uint8_t                   cid;
} ndis_dial_setup_req_t;

typedef ndis_dial_setup_req_t ndis_dial_setdown_req_t;

typedef struct {
    stack_message_header_t    header;
    uint8_t                   cid;
    uint32_t                  result;
} ndis_dial_setup_cnf_t;

typedef ndis_dial_setup_cnf_t ndis_dial_setdown_cnf_t;

typedef struct {
    stack_message_header_t            header;
    uint8_t                           ebi;
    uint8_t                           *data;         // 数据包指针
    uint16_t                          data_len;      // 数据包长度
    uint8_t                           *ptr_free;     // 内存首地址
    uint16_t                          buf_len;       // 整个内存的长度
} cds_ul_data_req_t;

typedef struct {
    stack_message_header_t header;
    uint8_t ebi;
    uint8_t data_num;
    pdcp_ul_data_t *data_list;
    pdcp_ul_data_t data_info;
} cds_ul_ndis_data_req_t;
typedef cds_ul_ndis_data_req_t cds_ul_ppp_data_req_t;

typedef struct {
    stack_message_header_t            header;
    uint8_t                           cid;
    uint8_t                           *data;         // 数据包指针
    uint16_t                          data_len;      // 数据包长度
    uint8_t                           *ptr_free;     // 内存首地址
    uint16_t                          buf_len;       // 整个内存的长度
    uint16_t                          data_seq;
} cds_ul_lwip_data_req_t;

typedef enum {
    UL_RATE_QUERY = 0,
    DL_RATE_QUERY,
    UL_DL_RATE_QUERY,
    RATE_QUERY_BUTT
} rate_query_type;

typedef struct {
    stack_message_header_t            header;
    rate_query_type                   query_type;
    uint32_t                          query_time;
} cds_rate_query_req_t;

typedef struct {
    stack_message_header_t            header;
    bool                              result;
    rate_query_type                   query_type;
    uint32_t                          ul_rate;
    uint32_t                          dl_rate;
} cds_rate_query_cnf_t;

typedef struct {
    stack_message_header_t            header;
    uint8_t                           ebi;
    // IPv6接口标示符，由网络分配，用于UE IPv6 Link local 地址的生成,
    // ipv6_interfac_id[0]为接口标示符高字节,ipv6_interfac_id[7]为接口标示符低字节，0,0,0,0,0,0,0,0为无效接口标示符
    uint8_t                           ipv6_interfac_id[IP_IPV6_IFID_LENGTH];
} ndclient_pdp_activate_ind_t;

typedef struct {
    stack_message_header_t            header;
    uint8_t                           ebi;
} ndclient_pdp_deact_ind_t;

typedef struct {
    stack_message_header_t            header;
    uint8_t                           ebi;
    uint16_t                          data_len;     // 数据包长度
    uint8_t                           *data;        // 数据包内容
    uint8_t                           *ptr_free;
    uint16_t                          buf_len;
} ndclient_dl_data_ind_t;

typedef struct {
    bool                     l_value;
    bool                     a_value;
    uint8_t                  prefix_len;

    uint32_t                 valid_life_time;
    uint32_t                 preferred_life_time;
    uint8_t                  prefix[IP_IPV6_ADDR_LEN];
} ndis_ipv6_prefix;

typedef struct {
    bool                              op_mtu;
    uint8_t                           cur_hop_limit;
    bool                              m_mark;
    bool                              o_mark;

    uint32_t                          mtu;
    uint32_t                          prefix_num;
    ndis_ipv6_prefix                  prefix_list[MAX_PREFIX_NUM_IN_RA];
} ndclient_ipv6_info;

typedef struct {
    stack_message_header_t            header;
    uint8_t                           ebi;

    ndclient_ipv6_info                ipv6_info;
} cds_ipv6_ra_info_ind_t;

typedef struct {
    bool                pdn_addr_valid;
    bool                dns_prim_valid;
    bool                dns_sec_valid;
    bool                pcscf_prim_valid;
    bool                pcscf_sec_valid;

    uint8_t             pdn_addr[IPV4_ADDR_LENGTH];
    uint8_t             net_mask_addr[IPV4_ADDR_LENGTH];     // 子网掩码
    uint8_t             gate_way_addr[IPV4_ADDR_LENGTH];     // 网关地址
    uint8_t             dns_prim_addr[IPV4_ADDR_LENGTH];     // 主DNS信息
    uint8_t             dns_sec_addr[IPV4_ADDR_LENGTH];      // 辅DNS信息
    uint8_t             pcscf_prim_addr[IPV4_ADDR_LENGTH];   // 主pcscf信息
    uint8_t             pcscf_sec_addr[IPV4_ADDR_LENGTH];    // 辅pcscf信息
} ndis_ipv4_pdn_info;

typedef struct {
    bool                op_mtu;
    uint8_t             cur_hop_limit;
    bool                m_value;
    bool                o_value;
    uint8_t             interface_id[IP_IPV6_IFID_LENGTH];
    uint32_t            mtu;
    uint32_t            prefix_num;
    ndis_ipv6_prefix    prefix_list[MAX_PREFIX_NUM_IN_RA];

    bool                dns_prim_valid;
    bool                dns_sec_valid;
    bool                pcscf_prim_valid;
    bool                pcscf_sec_valid;
    uint8_t             dns_num;
    uint8_t             dns_prim_addr[IP_IPV6_ADDR_LEN];     // 主DNS信息
    uint8_t             dns_sec_addr[IP_IPV6_ADDR_LEN];      // 辅DNS信息
    uint8_t             pcscf_num;
    uint8_t             pcscf_prim_addr[IP_IPV6_ADDR_LEN];   // 主pcscf信息
    uint8_t             pcscf_sec_addr[IP_IPV6_ADDR_LEN];    // 辅pcscf信息
} ndis_ipv6_pdn_info;

typedef struct {
    stack_message_header_t    header;
    bool                      ipv4_pdn_valid;
    bool                      ipv6_pdn_valid;
    uint8_t                   ebi;
    ndis_ipv4_pdn_info        ipv4_pdn;
    ndis_ipv6_pdn_info        ipv6_pdn;
} ndis_pdn_cfg_ind_t;

typedef ndis_pdn_cfg_ind_t ndis_ipv4_pdn_cfg_ind_t;
typedef ndis_pdn_cfg_ind_t ndis_ipv6_pdn_cfg_ind_t;

typedef struct {
    stack_message_header_t    header;
    uint8_t                   ebi;
} ndis_pdn_rel_ind_t;

typedef struct {
    stack_message_header_t    header;
    uint8_t                   ebi;
    /* IPv6接口标示符，由网络分配，用于UE IPv6 Link local 地址的生成,
    aucIpv6InterfacId[0]为接口标示符高字节,aucIpv6InterfacId[7]为接口标示符低字节，
    0,0,0,0,0,0,0,0为无效接口标示符 */
    uint8_t                   ipv6_interfac_id[IP_IPV6_IFID_LENGTH];
} ndclient_pdp_act_ind_t;

typedef struct {
    stack_message_header_t            header;
    uint8_t                           *data;
    uint16_t                          data_len;
    uint8_t                           *ptr_free;
    uint16_t                          ptr_len;
    uint16_t                          protocol;
} ppp_data_req_t;

typedef struct {
    stack_message_header_t    header;
} ppp_data_notify_ind_t;

typedef struct {
    uint32_t    bit_pri_dns : 1;    /* Primary DNS server Address */
    uint32_t    bit_sec_dns : 1;    /* Secondary DNS server Address */
    uint32_t    bit_gateway : 1;    /* Peer IP address */
    uint32_t    bit_rsv : 29;       /* Secondary DNS server Address */
    uint8_t     pri_dns[IP_IPV4_ADDR_LEN];
    uint8_t     sec_dns[IP_IPV4_ADDR_LEN];
    uint8_t     gateway[IP_IPV4_ADDR_LEN];
} ppp_ipv4_pdn_info;

typedef struct {
    stack_message_header_t    header;
    uint8_t                   ebi;
    soc_pdn_type              rcv_pdp_type;
    bool                      ipv4_pdn_valid;
    bool                      ipv6_pdn_valid;
    uint8_t                   ip_addr[IP_IPV4_ADDR_LEN];
    ppp_ipv4_pdn_info         ipv4_info;
    uint8_t                   ipv6_interface_id[IP_IPV6_IFID_LENGTH]; /* 主机IPV6地址 */
} ppp_pdn_cfg_ind_t;

typedef struct {
    stack_message_header_t    header;
    uint8_t                   ebi;
    ndis_ipv6_pdn_info        ipv6_pdn;
} ppp_ipv6_pdn_cfg_ind_t;

typedef struct {
    stack_message_header_t    header;
    uint8_t                   ebi;
} ppp_pdn_rel_ind_t;

typedef void (*ppp_drv_exit_func)(void);
typedef int32_t (*ppp_usb_write_func)(uint32_t index, const char *buffer, uint32_t buflen);
typedef struct {
    stack_message_header_t  header;
    uint8_t                 cid;
    soc_pdn_type            pdp_type;
    uint16_t                port_id;
    uint16_t                drv_id;
    ppp_drv_exit_func       exit_func;
    ppp_usb_write_func      usb_write_func;
} ppp_dial_setup_req_t;

typedef struct {
    stack_message_header_t  header;
} ppp_dial_setdown_req_t;

typedef struct {
    stack_message_header_t      header;
    uint8_t                     status;
    uint8_t                     cid;
} taf_cid_status_ind_t;

typedef enum {
    TAF_UL_RECOVER = 0,
    TAF_UL_SUSPEND = 1,
} taf_ul_suspend_enum_t;

typedef struct {
    stack_message_header_t   header;
    taf_ul_suspend_enum_t    flag;
    suspend_task_enum_t      task;
    uint16_t                 suspend_cnt;
} taf_ul_suspend_recover_ind_t;

typedef union {
    stack_message_header_t         header;
    pdcp_data_ind_t                pdcp_data_ind;
    pdcp_data_cnf_t                pdcp_data_cnf;
    emm_drb_info_ind_t             emm_drb_info_ind;
    emm_reestablish_cnf_t          emm_reestab_cnf;
    emm_up_resume_ind_t            emm_ul_resume_ind;
    emm_up_suspend_ind_t           emm_up_suspend_ind;
    emm_test_loopback_close_req_t  emm_test_loop_back_close_req;
    emm_test_loopback_open_req_t   emm_test_loop_back_open_req;
    esm_eps_activate_ind_t         esm_eps_activate_ind;
    esm_eps_deactivate_ind_t       esm_eps_deactivate_ind;
    esm_eps_modification_ind_t     esm_eps_modify_ind;
    emm_cds_state_ind_t            emm_state_ind;
    cds_ipv6_ra_info_ind_t         cds_ipv6_ra_info_ind;
    cds_ul_data_req_t              cds_ul_data_req;
    cds_ul_ppp_data_req_t          cds_ul_ppp_data_req;
    cds_ul_ndis_data_req_t         cds_ul_ndis_data_req;
    cds_ul_lwip_data_req_t         cds_ul_lwip_data_req;
    cds_rate_query_req_t           cds_rate_query_req;
    nb_iot_timer_expiry_ind        cds_timer;
    stack_empty_message_t          rlc_ul_start_data_ind;
    pdcp_data_backup_ntf_t         data_backup_ntf;
} taf_cds_rcv_msg_queue;

typedef union {
    stack_message_header_t         header;
    ndis_dial_setup_req_t          ndis_dial_setup_req;
    ndis_dial_setdown_req_t        ndis_dial_setdown_req;
    esm_pdp_setup_cnf_t            esm_pdp_setup_cnf;
    esm_pdp_setup_ind_t            esm_pdp_setup_ind;
    esm_pdp_release_cnf_t          esm_pdp_release_cnf;
    esm_pdp_release_ind_t          esm_pdp_release_ind;
    ndis_ipv4_pdn_cfg_ind_t        ndis_ipv4_pdn_cfg_ind;
    ndis_ipv6_pdn_cfg_ind_t        ndis_ipv6_pdn_cfg_ind;
    ndis_pdn_rel_ind_t             ndis_pdn_rel_ind;
    ndis_usb_con_state_ind_t       ndis_usb_con_state_ind;
    nb_iot_timer_expiry_ind        ndis_timer;
    ndis_e5_handover_req_t         ndis_e5_handover_req;
} taf_ndis_rcv_msg_queue;

typedef union {
    stack_message_header_t         header;
    ndclient_pdp_activate_ind_t    ndclient_pdp_activate_ind;
    ndclient_pdp_deact_ind_t       ndclient_pdp_deact_ind;
    ndclient_dl_data_ind_t         ndclient_dl_data_ind;
} taf_nd_rcv_msg_queue;

typedef union {
    stack_message_header_t         header;
    esm_pdp_setup_cnf_t            esm_pdp_setup_cnf;
    esm_pdp_setup_ind_t            esm_pdp_setup_ind;
    esm_pdp_release_cnf_t          esm_pdp_release_cnf;
    esm_pdp_release_ind_t          esm_pdp_release_ind;
    ppp_data_req_t                 ppp_data_req;
    ppp_pdn_cfg_ind_t              ppp_pdn_cfg_ind;
    ppp_pdn_rel_ind_t              ppp_pdn_rel_ind;
    ppp_ipv6_pdn_cfg_ind_t         ppp_ipv6_pdn_cfg_ind;
    ppp_dial_setup_req_t           ppp_dial_setup_req;
    ppp_dial_setdown_req_t         ppp_dial_setdown_req;
    ppp_usb_discon_ind_t           ppp_usb_discon_ind;
    nb_iot_timer_expiry_ind        ppp_timer;
} taf_ppp_rcv_msg_queue;

typedef  union {
    stack_message_header_t         header;
    taf_ul_suspend_recover_ind_t   taf_ul_suspend_recover_ind;
    emm_conn_status_ind_t          emm_conn_status_ind;
    emm_psm_status_ind_t           emm_psm_status_ind;
} taf_comm_rcv_msg_queue;

typedef struct {
    stack_message_header_t    header;
    uint8_t                   cid;
} ndis_pdp_release_ind_t;

void taf_send_message(stack_message_wrapper_t *wrapper);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif


#endif