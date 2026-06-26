/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: xxx
 * Author:
 * Create:
 */

#ifndef LWIP_PRIVATE_H_
#define LWIP_PRIVATE_H_

#include <string.h>
#include "soc_types.h"
#include "panic.h"
#include "arch/sys_arch.h"
#include "lwip/netifapi.h"
#include "lwip/err.h"
#include "lwip/api.h"
#include "lwip_messages.h"

/** arrrgh panic codes for PANIC_LWIP */
enum LWIP_PANIC_CODES {
    /** The MAC address for an Ethernet port has gone missing */
    PANIC_LWIP_MISSING_MAC_ADDRESS = 0,

    /** Failed to create a queue for getting data from the Ethernet port */
    PANIC_LWIP_FAILED_TO_CREATE_QUEUE = 1,

    /** Failed to allocate memory for an NETIF structre */
    PANIC_LWIP_NETIF_ALLOCATION_FAILURE = 2,

    /** Failed to unregister a MAC address from the Ethernet driver */
    PANIC_LWIP_FAILED_TO_UNREGISTER = 3,

    /** The state type that a function expected was incorrect, eg an Eth function for a handle for es. */
    PANIC_LWIP_INCORRECT_STATE_TYPE = 4,

    /** Attempt to call PDH initialise function when it is already initialised */
    PANIC_LWIP_PDH_ALREADY_INITIALISED = 5,

    /** Failed to allocate netif state structure */
    PANIC_LWIP_STATE_ALLOCATION_FAILURE = 6,

    /** Failed to remove a port from the ethernet switch */
    PANIC_LWIP_FAILED_TO_REMOVE_ES_PORT = 7,

    /** Failed to start the TCPIP Stack Helper (multithread support) */
    PANIC_LWIP_FAILED_TO_START_HELPER_THREAD = 8,

    /** Failed to create semaphore for ipv6 prefix timerouts */
    PANIC_LWIP_PREFIX_TIMEOUTS_FAILED_TO_CREATE_SEMAPHORE = 9,

    /** Failed to take semaphore for ipv6 prefix timerouts */
    PANIC_LWIP_PREFIX_TIMEOUTS_FAILED_TO_TAKE_SEMAPHORE = 10,

    /** Failed to give semaphore for ipv6 prefix timerouts */
    PANIC_LWIP_PREFIX_TIMEOUTS_FAILED_TO_GIVE_SEMAPHORE = 11,

    PANIC_LWIP_FAILED_TO_CREATE_SEMAPHORE = 12,
};

/** PDH specific state information */
typedef struct netif_pdh_state {
    /** Port in the vSwitch we are using */
    uint8_t context;

    /** PDN type - IPv4, IPv6, IPv4v6  */
    uint8_t pdn_type;

    /** Call back used to send frame from IP stack */
    bool (*from_stack_frame)(u8_t context, u8_t *frame, u32_t frame_length, u32_t flags);
} netif_pdh_state;


/** List of functions to call on network interface status changes. */
typedef struct lwip_status_change_callback {
    /** Pointer to next function in the list */
    struct lwip_status_change_callback *next;

    /** Function to call back */
    void (*callback)(void*);

    /** Context to pass back in callback function */
    void* callback_context;
} lwip_status_change_callback_s;


/** Structure to hold additional information about the netif being managed. */
typedef struct netif_state {
    /** Whether DHCP has been started on this connection */
    bool dhcp_start;

    /** List of user callbacks for this netif */
    lwip_status_change_callback_s *status_change_callbacks;

    /** List of user callbacks for this netif */
    lwip_status_change_callback_s *status_link_callbacks;

#if LWIP_NETIF_HOSTNAME
    /** Hostname, or NULL if not set */
    char *hostname;
#endif

    /** Whether to start the stack and bring the interface up when created */
    bool start_stack_init;

    union {
        netif_pdh_state pdh;
    } t;
} netif_state;


/**
 * Maximum number of TCP segments for a single ethernet frame from LwIP
 * we will pass to the Ethernet driver
 */
#define MAX_TX_SEGMENTS         20


/**
 * Control whether the LwIP integration layer should output logging for
 * ethernet / IP changes.
 */
#undef LWIP_STATUS_CHANGE_LOGGING


/**
 * Function called by LwIP when there is a status change on the netif
 * @param netif the struct netif that has had a status change.
 */
void lwip_status_callback(struct netif *netif);

/**
 * Support function to register a callback in a specific netif
 * @param netif netif to add callback to
 * @param callback the call back to add
 * @param context Context to pass back to callback
 * @return true if successfully added
 */
bool lwip_register_status_callback(struct netif *netif, void (*callback)(void*), void *context);

/**
 * This function return the status of the PDH network interface.
 *
 * @param  netif_p  Pointer to PDH network interface
 * @return bool with link status as up (TRUE) or down (FALSE).
 */
bool lwip_pdh_link_status(struct netif *netif_p);

/**
 * This function is invoked  by LWIP stack for transmitting UL data on the PDH network interface.
 *
 * @param context          This parameter is currently not used.
 * @param frame            Pointer to the frame to be transmitted. This will be freed after use.
 * @param frame_length     Length of the frame to be transmitted.
 *
 * @return true on success.
 */
bool lwip_uplink_packet_ready(u8_t context, uint8_t *frame, uint32_t frame_length, uint32_t flags);

/**
 * Function called by LwIP when there is a link change on the netif
 * @param netif the struct netif that has had a status change.
 */
void lwip_link_callback(struct netif *netif);

/**
 * Support function to register a callback in a specific netif
 * @param netif netif to add callback to
 * @param callback the call back to add
 * @param context Context to pass back to callback
 * @return true if successfully added
 */
bool lwip_register_link_callback(struct netif *netif, void (*callback)(void*), void *context);

/**
 * Common status change logging callback function
 * @param context The context - which will really be the netif.
 */
#ifdef LWIP_STATUS_CHANGE_LOGGING
void lwip_tcpip_common_netif_status_log(void *context);
#endif

void lwip_ipv6_get_prefix_timer_start(struct netif *netif_p);
void lwip_ipv6_get_prefix_timer_delete(struct netif *netif_p);
void lwip_ipv6_info_callback(struct netif *netif_p);
void lwip_ipv6_get_prefix_timer_disconnect(struct netif *netif_p);

bool lwip_pdh_to_stack_frame(struct netif *netif_p, uint8_t *frame, uint32_t frame_length);

/**
 * This function creates and initialises the PDH network interface point
 * on establishing EPS bearer context
 *
 * @param num Reference to PDH network interface point
 */
void lwip_netif_init(uint8_t num);

/**
 * This function sets the address, netmask and gateway on successful EPS bearer context establishment
 *
 * @param set_ip_para: Pointer to lwip_netif_set_ip_ind_t.
 */
void lwip_set_ip(lwip_netif_set_ip_ind_t *set_ip_para);

/**
 * This function sets link status as down on EPS bearer deactivation
 *
 * @param num Reference to PDH network interface point
 */
void lwip_disconnect(uint8_t num);

/**
 * High level function to handle DL data received on the PDH network interface to LWIP stack.
 *
 * @param lwip_dl_data_ind: Pointer to lwip_dl_data_ind_t.
 */
void lwip_ip_recv(lwip_dl_data_ind_t *lwip_dl_data_ind);

/**
 * This function deletes the network interface
 *
 * @param num Reference to PDH network interface point
 */
void lwip_remove(uint8_t num);
/**
 * @ingroup sys_mbox
 * get mbox counter.
 * Returns the mbox counter.
 * @param mbox mbox to posts the message
 */
uint32_t sys_mbox_get_count(sys_mbox_t *mbox);

/**
 * This function deletes all the network interfaces on power off
 *
 */
void lwip_remove_all(void);
void lwip_ipv6_get_prefix_helper_create_semaphore(void);
struct netif *netif_find_num(const uint8_t num);
struct netif *lwip_pdh_init(char *hostname, uint8_t num);
bool lwip_pdh_setup(struct netif *netif_p,
    bool (*from_stack_frame)(uint8_t context, uint8_t *frame, uint32_t frame_length, uint32_t flags));

u32_t sys_now(void);
void sys_mutex_lock(sys_mutex_t *mutex);
void sys_mutex_unlock(sys_mutex_t *mutex);
err_t sys_mutex_new(sys_mutex_t *mutex);
int dns_block_parse(const char* host, ip_addr_t* addr, uint8_t max_addr_num, uint8_t dns_addr_type);
void ping_create_mutex(void);
struct tcp_pcb *get_tcp_pcb_point(int sock_num);
err_t lwip_send_tcp_data(int sock_num, const void *message, uint16_t length, uint8_t seq_num);
err_t lwip_get_tcp_send_result(int socket_num);
bool tcp_pcb_in_lwip_lists(struct tcp_pcb *pcb);
void add_tcp_seq_to_queue(int sock_num, uint8_t seq, uint16_t send_len);
void ping_timeout_handle(uint32_t ping_timeout_arg);
err_t lwip_send_tcp_connect(int sock_num, ip_addr_t *dest_ip_addr, uint16_t dest_port, void *callback);
err_t lwip_send_tcp_bind(int sock_num, const ip_addr_t *ip_addr, uint16_t port);
void free_listen_tcp_socket(int sock_num);
err_t lwip_send_tcp_recved_data(int sock_num, uint16_t length);
#endif /* LWIP_PRIVATE_H_ */
