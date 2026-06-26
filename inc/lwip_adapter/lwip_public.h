/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: xxx
 * Author:
 * Create:
 */

#ifndef LWIP_PUBLIC_H
#define LWIP_PUBLIC_H

#include "soc_ret.h"
#include "soc_types.h"
#include "soc_radio_types.h"
#include "lwip/ip_addr.h"
#include "lwip_messages.h"
#include "lwip/dns.h"

/* -------------------------------------------------getifaddrs----------------------------------------------------- */
#define NET_IF_NAME_SIZE                  3

struct ifaddrs {
    struct ifaddrs *ifa_next;           /* Next item in list */
    char ifa_name[NET_IF_NAME_SIZE];    /* Name of interface */
    int16_t cid;                        /* context number of the interface - increased
                                            to int16_t to allow for non-radio IPs (-1) */
    uint32_t ifa_flags;                 /* Flags from SIOCGIFFLAGS */
    ip_addr_t ifa_addr;                 /* Address of interface */
    ip_addr_t ifa_netmask;              /* Netmask of interface */
};

struct dnsaddrs {
    struct dnsaddrs *dnsa_next;         /* Next item in list */
    int16_t cid;                        /* context number of the interface - increased
                                            to int16_t to allow for non-radio IPs (-1) */
    ip_addr_t dns_addr;                 /* Address of interface */
};

void uapi_free_if_addrs(struct ifaddrs *ifa);
void uapi_free_dns_addrs(struct dnsaddrs *dnsa);
soc_ret uapi_get_dns_addr(uint8_t cid, struct dnsaddrs **dnsap);
soc_ret uapi_get_if_addrs(struct ifaddrs **ifap);
soc_ret uapi_get_ip_addr(uint8_t cid, soc_pdn_type ip_type, ip_addr_t *addr);
soc_ret uapi_get_pdn_type(uint8_t cid, soc_pdn_type *ip_type);

/* -------------------------------------------------lwip_dns----------------------------------------------------- */
#define AT_STRING_MDNS "+NDNS: "
#define DNS_MAX_NAME_LEN 256
#define DNS_SERVERS_NUM_EVERY_TYPE (2)
#define DNS_RETRY_TIMES (20)
#define DNS_RETRY_TIMEOUT_S (2)
#define DNS_WAIT_RSP_TIMEOUT_S 2
#define EAI_OK (0)
#define EAI_FAIL (202)
#define EAI_INPROGRESS (1)
#define EAI_TIMEOUT (2)

#define AT_MAX_MDNS_RSP_LEN 73
#define DNS_MAIN_MSG_QUEUE_LEN (4)
#define MICROSECOND_TO_SECOND_UNIT 1000
#define DNS_PARSE_TYPE_LEN 5

#define DECI_NUM_TEN 10
#define MAX_IPV4_ADDR_VALUE 255
#define MAX_IPV4_ADDR_NUM 4
#define MIN_IP_ADDR_CHAR_NUM 7
#define MAX_IP_ADDR_CHAR_NUM 15
#define MAX_IPV6_ADDR_CHAR_NUM 39

#define INET6_ADDR6_ERR 0
#define INET6_ADDR6_OK 1
#define NS_IN6ADDR10SZ       0
#define NS_IN6ADDR8SZ        8
#define NS_IN6ADDRSZ        16

#define INET6_ADDR6_MAX_SEG_STR 5
#define INET6_ADDR6_WITH_ADDR4_SEG 2
#define INET6_ADDR6_BLOCK_VALUE_MAX 0xffff

#define MAX_DNS_ADDRS 20
#define DEFAULT_DNS_CID 0xff
typedef struct {
    uint32_t seg_ch_cnt;
    uint32_t twin_colon_num;
    uint32_t seg_num;
    uint32_t colon_num;
} ating_inet6_punc_info;

/* DNS table entry states */
typedef enum {
    DNS_STATE_UNUSED = 0,
    DNS_STATE_NEW = 1,
    DNS_STATE_ASKING = 2,
    DNS_STATE_DONE = 3
} dns_state_enum;

typedef struct {
    uint8_t max_attempts;
    uint32_t wait_timeout;
} dns_attempts_cfg_t;

void dns_main_init(void);
void dns_msg_handle(dns_resolve_req_t *msg);
void set_dns_resolve_at_flag(bool flag);
bool get_dns_resolve_at_flag(void);
void dns_table_delete(const char *hostname);
void dns_table_find(void);
bool dns_table_lookup(const char *hostname, ip_addr_t *ip_addr);
bool dns_check_ip(const char *ip_addr);
bool dns_check_uri(const char *uri);
bool dns_send_to_lwip_msg(dns_opcode opcode, dns_params_t* params);
bool inet6_is_hex(char x);
bool inet6_is_digit(char x);

/* add by unionman start. */
bool um_dns_validate_ipv4_addr(const char *ip_addr);
bool um_dns_validate_ipv6_addr(const char *ip_addr);
uint8_t um_get_lwip_dns_addrinfo_attempt(void);
uint8_t um_get_lwip_dns_addrinfo_wait_timeout(void);
uint8_t um_get_lwip_dns_addrinfo_cid(void);
/* add by unionman end.*/

/* -------------------------------------------------ping----------------------------------------------------- */
#define EXT_NPING_DEFAULT_CID_ANY         255
#define EXT_NPING_MIN_COUNT               1
#define EXT_NPING_MAX_COUNT               65535
#define TIMEOUT_MIN_VAL                   1000
#define TIMEOUT_MAX_VAL                   600000
#define PING_IP_MIN_VAL                   1
#define PING_IPV4_MAX_VAL                 1400
#define PING_IPV6_MAX_VAL                 1456
#define MAX_DOMAIN_LEN                    255
#define IP_FLAG                           1
#define DOMAIN_FLAG                       2
// ping identifier - must fit on a uint16_t
#ifndef PING_ID
#define PING_ID                           0xAFAF
#endif

#define PING_MIN_SIZE  (sizeof(struct icmp_echo_hdr) + sizeof(uint32_t)) // ICMP header + 32 bit timestamp

#define CHKSUM_ENABLE                     1
#define CHKSUM_OFFSET                     2
#define DNS_RESOLUTION_COUNT              1
#define DNS_RESOLUTION_TIME               2
#define IPPROTO_ICMPV6                    58
#define DATA_PING_FLAG_OFFSET             13

typedef enum {
    SOC_PING_CALLBACK_OK,
    SOC_PING_CALLBACK_NO_RESPONSE,
    SOC_PING_CALLBACK_FAILURE,
    SOC_PING_CALLBACK_AVERAGE,
} soc_ping_callback;

typedef enum {
    PANIC_PING_NO_CAUSE              = 0,
    PANIC_PING_TO_CREATE_SEMAPHORE,
    PANIC_PING_TO_LOCK_SEMAPHORE,
    PANIC_PING_TO_UNLOCK_SEMAPHORE,
} ping_panic_id;

typedef struct {
    uint8_t                   ttl;
    uint32_t                  rtt;
    //add by um
    uint16_t                  p_size;
    //end
} soc_ping_result_ok;

typedef struct {
    uint32_t                  ping_count;
    uint32_t                  ping_response_count;
    uint32_t                  average_rtt;
    uint32_t                  min_rtt;
    uint32_t                  max_rtt;
} soc_ping_result_average;

typedef union {
    soc_ping_result_ok        ping_result_ok;
    soc_ping_result_average   ping_result_average;
    soc_ret                   ping_fail_cause;
} soc_ping_result;

typedef void (*icmp_ping_callback)(const char *host, ip_addr_t *ip_addr, soc_ping_callback type,
    soc_ping_result *ping_result);
typedef struct {
    char                      *host;
    ip_addr_t                 remote_addr;
    uint16_t                  count;
    uint16_t                  p_size;
    uint32_t                  timeout;
    uint8_t                   cid;
    uint32_t                  min_rtt;
    uint32_t                  max_rtt;
} ping_args;

void uapi_ip_info(uint8_t cid, uint8_t current_ip_type, uint8_t requested_ip_type, uint8_t failure_cause);
// send icmp ping packet, and register callback to receive response
soc_ret uapi_icmp_ping_send(const char *host, uint16_t p_size, uint32_t timeout, uint8_t cid, uint16_t count,
    icmp_ping_callback callback);

void lwip_ul_data_call_back_proc(uint16_t data_seq, bool send_result);
void set_lwip_dns_addrinfo_cid(uint8_t cid);
void set_lwip_dns_addrinfo_type(uint8_t dns_addr_type);
uint8_t get_lwip_dns_addrinfo_type(void);
void set_lwip_dns_addrinfo_attempt(uint8_t dns_attempt);
void set_lwip_dns_addrinfo_wait_timeout(uint32_t dns_wait_timeout);
#endif
