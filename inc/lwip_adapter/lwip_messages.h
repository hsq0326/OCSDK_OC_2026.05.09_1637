/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: xxx
 * Author:
 * Create:
 */
#ifndef LWIP_MESSAGES_H
#define LWIP_MESSAGES_H

#include "soc_types.h"
#include "stack_message.h"
#include "cmsis_os2.h"
#include "lwip/ip_addr.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

/****************************  SIGNALS  ************************************/
/**
 * Enum defining all INTER-THREAD (signalling) primitives exported.
 */
typedef enum {
    LWIP_DL_DATA_IND = msg_base(LWIP) | msg_verbosity(NORMAL), /* !< setup UDP */
    LWIP_TCP_TIMER_IND,
    LWIP_TCP_CLOSE_REQ,
    LWIP_NETIF_INIT_IND,
    LWIP_NETIF_DISCONNECT_IND,
    LWIP_NETIF_SET_IP_IND,
    LWIP_NETIF_REMOVE_ALL_IND,
    LWIP_NO_DL_IND,
    LWIP_IP_INFO_IND,
    LWIP_SOCKET_SEND,
    LWIP_SOCKET_SENDTO,
    LWIP_DNS_RESOLVE_REQ,
    LWIP_TCP_DATA_IND,
    LWIP_PING_TIMEOUT_IND,
    LWIP_TCP_CONNECT_IND,
    LWIP_TCP_BIND_IND,
    LWIP_TCP_RECVED_DATA_IND,
} lwip_message_id_t;

typedef enum {
    /* VERBOSE */
    LWIP_LOG_VERBOSE = msg_base(LWIP) | MSG_LOG | msg_verbosity(VERBOSE),
    /* NORMAL */
    LWIP_LOG_NORMAL = msg_base(LWIP) | MSG_LOG | msg_verbosity(NORMAL),
    LWIP_LOG_MSG,
    /* WARNING */
    LWIP_LOG_WARNING = msg_base(LWIP) | MSG_LOG | msg_verbosity(WARNING),

    /* ERROR */
    LWIP_LOG_ERROR = msg_base(LWIP) | MSG_LOG | msg_verbosity(ERROR),
} lwip_log_id_t;

/****************************  DEFINITIONS  ************************************/
#define LWIP_DATA_MAX_LEN 50

typedef struct {
    uint8_t  type;
    uint32_t ip_addr[4]; /* 4:ip address format */
} ipaddress_t;

typedef struct {
    uint32_t msg_id;
    uint16_t msg_len;
} lwip_msg_header_t;

typedef struct {
    uint8_t   cntx_id;
    uint16_t  packet_buf_len;
    uint8_t*  packet_buf;
    uint16_t  ptr_buf_len;
    uint8_t*  ptr_free;
} lwip_dl_data_ind_t;

typedef struct {
    uint8_t   cntx_id;
    uint8_t   pdn_type;
    uint16_t  data_ip_length;
    bool      new_ipv4_link_mtu;
    uint16_t  ipv4_link_mtu;
    uint8_t*  data_ip;
} lwip_netif_set_ip_ind_t;

typedef struct {
    stack_message_header_t header;
    uint8_t cid;
    uint8_t current_ip_type;
    uint8_t requested_ip_type;
    uint8_t failure_cause;
} lwip_ip_info_ind_t;

typedef struct {
    int     sock_num;
    uint8_t close_mode;
} lwip_tcp_close_req_t;

typedef struct {
    uint16_t    sock_num;
    uint16_t    message_length;
    uint8_t     *message;
    uint16_t    flags;
} lwip_socket_send_t;

typedef struct {
    uint16_t    sock_num;
    uint16_t    message_length;
    uint8_t     *message;
    uint16_t    flags;
    uint16_t    dest_addr_length;
    uint8_t     *dest_addr;
} lwip_socket_sendto_t;

typedef void (*dns_result_callback)(int result, ip_addr_t *addr, void *args);

typedef enum {
    DNS_REQUEST,
    DNS_RESEND,
    DNS_RESULT,
} dns_opcode;

typedef struct {
    char                    *hostname;
    uint8_t                 cid;
    uint8_t                 dns_addr_type;
    uint8_t                 server_num;
    uint8_t                 attempt_cnt;
    uint8_t                 max_attempts;
    uint32_t                wait_timeout;
    osTimerId_t             resend_timer;
    ip_addr_t               parse_result;
    void                    *callback_arg;
    dns_result_callback     callback;
} dns_params_t;

typedef struct {
    dns_opcode              opcode;
    dns_params_t            *params;
} dns_resolve_req_t;

typedef struct {
    int          sock_num;
    const void   *message;
    uint16_t     length;
    uint8_t      seq_num;
} lwip_tcp_data_ind_t;

typedef struct {
    int              sock_num;
    ip_addr_t        dest_ip_addr;
    uint16_t         dest_port;
    void             *connected_callback;
} lwip_tcp_connect_ind_t;

typedef struct {
    int              sock_num;
    ip_addr_t        ip_addr;
    uint16_t         port;
} lwip_tcp_bind_ind_t;

typedef struct {
    int          sock_num;
    uint16_t     length;
} lwip_tcp_recved_data_ind_t;

typedef struct {
    stack_message_header_t      header;
    lwip_message_id_t           msg_id;
    bool                        result;
} lwip_log_msg_t;

typedef struct {
    lwip_msg_header_t msg_header;
    union {
        lwip_dl_data_ind_t          lwip_dl_data_ind;
        lwip_tcp_close_req_t        lwip_tcp_close_req;
        uint8_t                     cntx_id;
        lwip_netif_set_ip_ind_t     lwip_netif_set_ip_ind;
        bool                        in_psm;
        lwip_ip_info_ind_t          lwip_ip_info_ind;
        lwip_socket_send_t          socket_send;
        lwip_socket_sendto_t        socket_sendto;
        dns_resolve_req_t           dns_resolve_req;
        lwip_tcp_data_ind_t         lwip_tcp_data_ind;
        uint32_t                    ping_timeout_arg;
        lwip_tcp_connect_ind_t      lwip_tcp_connect_ind;
        lwip_tcp_bind_ind_t         lwip_tcp_bind_ind;
        lwip_tcp_recved_data_ind_t  lwip_tcp_recved_data_ind;
    } u;
} lwip_message_t;

void lwip_create_queue(void);

void lwip_main(void* unused);

bool lwip_send_message(lwip_message_t *message);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif
