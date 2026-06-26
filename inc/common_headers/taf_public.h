/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: xxx
 * Author:
 * Create:
 */

#ifndef TAF_PUBLIC_H
#define TAF_PUBLIC_H

#include "stack_message.h"
#include "lwip/ip_addr.h"
#include "lwip/netif.h"
#include "util_sll.h"
#include "taf_messages.h"
#include "soc_radio_types.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif
/* CID EBI DRB */
#define TAF_INVALID_CID     0XFF
#define TAF_INVALID_EBI     0XFF
#define TAF_INVALID_DRB     0XFF
#define MIN_CID_VAL         0
#define MAX_CID_VAL         10
#define MIN_EBI_VAL         5
#define MAX_EBI_VAL         15
#define MIN_DRB_VAL         3
#define MAX_DRB_VAL         10

#define MAX_CID_NUM         31
#define MAX_EBI_NUM         11
#define EBI_OFFSET_NUM       5
#define SINGLE_STACK_CID_OFFSET_NUM     20
#define ETH_HEADER_LEN                  14       /* 以太网帧头长度 */
#define TAF_PKT_HEAD_RSV_LEN_USB        2
#define TAF_PKT_TAIL_RSV_LEN            16       /* 需要和CRYPTO_EEA_INPUT_LEN_LCM一致 */
#define TAF_PKT_HEAD_RSV_LEN            16

#define EXTERNAL_DIAL_MAX_EBI_NUM       2
#define E5_INVALID_LOCAL_PORT           0
#define IPV4_PING_REQ                   0
#define IPV4_PING_REPLY                 8
#define IPV6_PING_REQ                   128
#define IPV6_PING_REPLY                 129
/*############um add####################################*/
#define MAX_E5_PORT_MAP_NUM_VALUE       1000
#define MAX_E5_PORT_MAP_NUM_DEFAULT     1000
/*############um end####################################*/
#define MAX_E5_FRAG_MAP_NUM_DEFAULT     200
#define E5_MIN_LOCAL_PORT               0xF000
#define E5_MAX_LOCAL_PORT               0xFFFF
#define E5_IPV4_FRAG_MASK_BIT           0x40
#define E5_IPV4_FRAG_MASK               0xFF7F
#define E5_IPV6_FRAG_MASK               0xF9FF
#ifdef SUPPORT_SPI_NIC
#define SPI_NIC_MIN_LOCAL_PORT               0xC000
#define SPI_NIC_MAX_LOCAL_PORT               0xF000
#endif
typedef enum {
    NDIS_STICK_MODE = 0,
    NDIS_E5_MODE = 1,
} ndis_dial_mode;

typedef enum {
    PPP_STICK_MODE = 0,
    PPP_E5_MODE = 1,
} ppp_dial_mode;

typedef enum {
    E5_TCP = 0,
    E5_UDP = 1,
    E5_DNS = 2,
    E5_ICMP = 3,
    E5_BUTT = 4,
} e5_map_type;

typedef struct {
    util_sll_item sll_item;
    uint32_t rtc_time_s;
    uint16_t port_before;
    uint16_t port_after;
    uint8_t  ipv6_addr_index;
} e5_port_map_node;

typedef struct {
    util_sll_item sll_item;
    uint32_t rtc_time_s;
    uint16_t port_after;
    uint32_t identification;
} e5_frag_map_node;

typedef struct {
    util_sll_item     sll_item;
    uint16_t          used_port;
} lwip_used_port;

typedef enum {
    STATE_NDIS_NO_DIAL = 0,
    STATE_NDIS_SETUP_DIALING,
    STATE_NDIS_SUCC_DIALED,
    STATE_NDIS_SETDOWN_DIALING,
} taf_ndis_dial_state;

typedef struct {
    uint8_t cid;
    taf_ndis_dial_state state;
} taf_ndis_dial_info;

typedef enum {
    STATE_PPP_NO_DIAL = 0,
    STATE_PPP_SETUP_DIALING,
    STATE_PPP_SUCC_DIALED,
    STATE_PPP_SETDOWN_DIALING,
} taf_ppp_dial_state;

typedef struct {
    uint8_t cid;
    taf_ppp_dial_state state;
} taf_ppp_dial_info;

typedef struct {
    util_sll_item     sll_item;
    uint8_t           *data;
    uint16_t          data_len;
    uint8_t           *ptr_free;
    uint16_t          buf_len;
    uint16_t          tx_proc_id;
} taf_ul_data_node;

typedef struct {
    uint8_t pkt_num;
    uint16_t pkt_len;
    uint16_t next_tx_id;
    util_sll ul_data_list;
    osTimerId_t multi_send_timer;
} multi_send_list;

void taf_reset_multi_send_entity(void);
multi_send_list *taf_get_multi_send_entity(uint8_t ebi);
void taf_flush_multi_ul_data_list(util_sll *ul_data_list);
void taf_ndis_send_ul_data_proc(uint8_t ebi, uint8_t *data, uint16_t data_len,
    uint8_t *ptr_free, uint16_t buf_len);

uint32_t taf_set_uint32_address(const uint8_t *ip_data);
bool taf_get_ndis_dial_state(uint8_t cid, taf_ndis_dial_state *state);
void taf_set_ndis_dial_state(uint8_t cid, taf_ndis_dial_state state);
bool taf_ndis_check_usb_state(void);
void command_lwip_report_ipv6_info(uint8_t cid, uint8_t cause, struct netif *netif_p);
uint8_t command_get_ip_addr(uint8_t cid, ip_addr_t *ip_addr);
soc_ret command_get_dns_server_addr(uint8_t cid, uint16_t *dns_server_ip_address_value_length,
    uint8_t **dns_server_ip_address_value);
bool command_get_flow_control_state(void);
bool command_get_lwip_defined_cid(uint8_t *cid);
void command_get_backoff_status(soc_socket_or_cid_status *status, uint16_t *backoff);
void command_get_lwip_pending_data_seqs(uint16_t seqs_max_length, uint16_t socket_num,
    uint16_t *data_seqs_length, uint8_t *data_seqs);
soc_ret command_is_unavailable_data_sequence(uint16_t sequence_num);
soc_ret command_get_cid_status(uint8_t cid, uint8_t ignore_bi_backoff,
    uint8_t *status, uint16_t *backoff, uint8_t *backoff_timer_id);
bool taf_check_lwip_cid_status(uint8_t cid);
void taf_get_lwip_defined_cids(uint16_t cids_max_length, uint16_t *cids_length, uint8_t *cids_tmp);
soc_ret uapi_get_cid_status(uint8_t cid, soc_socket_or_cid_status *status, uint16_t *backoff);
void uapi_set_fast_sleep_info(bool fast_sleep_switch, uint32_t fast_sleep_time, uint8_t mode);
/* add by unionman bengin */
int32_t um_uapi_get_fast_sleep_info(bool *fast_sleep_switch, uint32_t *fast_sleep_time);
/* add by unionman end */
soc_ret uapi_set_ul_max_speed(uint32_t speed);
soc_ret uapi_get_data_transfer_state(void);
bool taf_cds_up_list_is_data_pending(void);
uint8_t imsa_get_ebi_by_netif_num(const uint8_t *data, uint8_t netif_num);
void uapi_set_ul_max_speed_by_temp_protect(bool enable_flag, uint32_t max_ul_rate);
soc_ret taf_get_mtu_size_by_cid(uint8_t cid, uint16_t *ip_mtu, uint16_t *non_ip_mtu);
void taf_ppp_uart_usb_rx_callback(const uint8_t *buf, uint32_t buflen);
uint32_t taf_get_ul_data_rate(void);
uint32_t taf_get_dl_data_rate(void);
bool taf_cds_get_ul_send_data_state(void);
bool taf_cds_ul_data_suspend_flag_get(void);
ndis_dial_mode taf_ndis_get_dial_mode(void);
uint8_t taf_ndis_get_e5_cid(void);
void taf_ndis_set_e5_cid(uint8_t cid);
bool taf_check_e5_ipv6_cid(uint8_t cid);
bool taf_e5_cache_lwip_used_port(uint16_t port);
void taf_e5_free_lwip_used_port(uint16_t port);
uint16_t taf_e5_get_new_port(void);
int taf_e5_port_dl_convert(uint8_t *ptr, uint16_t len, esm_pdn_trigger_type trigger);
void uapi_set_e5_type_aging_time(e5_map_type type, uint16_t aging_time);
void uapi_set_e5_max_port_map_num(uint16_t max_port_map_num);
void uapi_set_ndis_e5_ipv6_prefix_addr(uint8_t *ipv6_prefix_addr, uint16_t prefix_addr_len);
void uapi_set_ppp_e5_ipv6_prefix_addr(uint8_t *ipv6_prefix_addr, uint16_t prefix_addr_len);
void uapi_set_e5_ipv4_mask(uint8_t *ipv4_mask, uint16_t addr_len);
void uapi_set_e5_ipv4_gate_way(uint8_t *ipv4_gate_way, uint16_t addr_len);
void uapi_set_ndis_e5_ipv4_addr(uint8_t *ipv4_addr, uint16_t addr_len);
void uapi_set_ppp_e5_ipv4_addr(uint8_t *ipv4_addr, uint16_t addr_len);
void uapi_set_e5_max_frag_map_num(uint16_t max_frag_map_num);
void uapi_set_e5_frag_aging_time(uint16_t aging_time);
soc_ret uapi_get_ul_and_dl_thp(uint8_t cid, uint64_t *ul_data, uint64_t *dl_data);
soc_ret uapi_init_ul_and_dl_thp(uint8_t cid);
bool taf_cds_set_shrpd_mem_size(uint8_t byte);
bool taf_cds_get_shrpd_mem_size(uint8_t *byte);
bool taf_cds_check_shr_pd_mem_pool_used(void);
bool taf_get_ppp_dial_state(uint8_t cid, taf_ppp_dial_state *state);
void taf_set_ppp_dial_state(uint8_t cid, taf_ppp_dial_state state);
bool taf_is_other_cid_in_ppp_dialing(uint8_t cid);
bool taf_is_other_cid_ppp_succ_dialed(uint8_t cid);
bool taf_is_other_cid_in_ndis_dialing(uint8_t cid);
bool taf_is_other_cid_ndis_succ_dialed(uint8_t cid);
uint8_t taf_is_ndis_cid(uint8_t cid);
uint8_t taf_is_ppp_cid(uint8_t cid);
#ifdef SUPPORT_PPP
ppp_dial_mode taf_ppp_get_dial_mode(void);
#endif
void uapi_taf_set_ndis_switch(bool flag);
bool uapi_taf_get_ndis_switch(void);
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif


#endif
