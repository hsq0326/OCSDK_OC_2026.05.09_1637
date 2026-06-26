/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: xxx
 * Author:
 * Create:
 */

#ifndef EXT_SOCKET_H
#define EXT_SOCKET_H

#include "soc_ret.h"
#include "soc_radio_types.h"
#include "lwipopts_shared.h"
#include "lwip/ip_addr.h"
#include "lwip/inet.h"
#include "nv_common.h"
#include "key_id.h"

#ifdef CFG_WHDY_ENABLE
#define SEND_MAX_LEN          1500
#else
#define SEND_MAX_LEN          1460
#endif
#define IPV6_SEND_MAX_LEN     1440

#define SOCKET_MAX_CLOSE_TIME            65535
#define SOCKET_DEFAULT_CLOSE_TIME        10
#define AF_UNSPEC       0
/**
 * Maximum number of sockets supported
 */
#define NUM_SOCKETS 7

#define EXT_SOCKET_APPLIACTION_CORE_SOCEKET_BEGIN_NUM 0
#define EXT_SOCKET_APPLIACTION_CORE_SOCEKET_END_NUM 6

#ifndef SHUT_RD
#define SHUT_RD   0
#define SHUT_WR   1
#define SHUT_RDWR 2
#endif

#define IPPROTO_IP      0
#define IPPROTO_ICMP    1
#define IPPROTO_TCP     6
#define IPPROTO_UDP     17
#define IPPROTO_IPV6    41
#define IPPROTO_ICMPV6  58

#ifndef FIONREAD
#define FIONREAD 0 /* get # bytes to read */
#endif
#ifndef FIONBIO
#define FIONBIO 1 /* set/clear non-blocking i/o */
#endif

/* commands for fnctl */
#ifndef F_GETFL
#define F_GETFL 0
#endif
#ifndef F_SETFL
#define F_SETFL 1
#endif

/* File status flags and file access modes for fnctl,
   these are bits in an int. */
#ifndef O_BLOCK_LWIP
#define O_BLOCK_LWIP  0 /* blocking I/O */
#endif
#ifndef O_NONBLOCK_LWIP
#define O_NONBLOCK_LWIP  1 /* nonblocking I/O */
#endif
#ifndef O_NDELAY_LWIP
#define O_NDELAY_LWIP    O_NONBLOCK_LWIP /* same as O_NONBLOCK, for compatibility */
#endif
#ifndef O_RDONLY_LWIP
#define O_RDONLY_LWIP    2
#endif
#ifndef O_WRONLY_LWIP
#define O_WRONLY_LWIP    4
#endif
#ifndef O_RDWR_LWIP
#define O_RDWR_LWIP      (O_RDONLY_LWIP|O_WRONLY_LWIP)
#endif

#if LWIP_TCP
/*
 * Options for level IPPROTO_TCP
 */
#define TCP_NODELAY         0x01 /* don't delay send to coalesce packets */
#define TCP_KEEPALIVE       0x02 /* send KEEPALIVE probes when idle for pcb->keep_idle milliseconds */
#define TCP_KEEPIDLE        0x03 /* set pcb->keep_idle  - Same as TCP_KEEPALIVE, but use seconds for get/setsockopt */
#define TCP_KEEPINTVL       0x04 /* set pcb->keep_intvl - Use seconds for get/setsockopt */
#define TCP_KEEPCNT         0x05 /* set pcb->keep_cnt   - Use number of probes sent for get/setsockopt */
#define TCP_TIMEROUT        0x06 /* set pcb->TCP_TIMEROUT   - Use number of probes sent for get/setsockopt */
#define TCP_MSS_VALUE       0x07 /* set pcb->mss   - Use number of probes only for get/setsockopt */
#define TCP_RTO_VALUE       0x08 /* set pcb->rto   - Use number of probes only for get/setsockopt */
#define TCP_TXB_UNACK       0x09 /* set (pcb->snd_lbb - pcb->lastack) - how much byte remaind in buffer for unacked */
#define TCP_TXB_REST        0x0A /* set (pcb->snd_buf) - how much byte remaind in tx buffer can writen by app */
#define TCP_TXB_ACKED       0x0B /* set (pcb->acked_sum) - the number of accumulation of acked */
#define TCP_CLOSE_TIMEROUT  0x0C /* set (pcb->close_timeout) - the timerout set of tcp close all */
#define TCP_RST_TRIGGER     0x0D /* set reset man trigger - call tcp_reset_man_trigger() */
#define TCP_INFO            0x0E /* get tcp_info */
#define TCP_MAX_NRTX        0x0F /* set (pcb->nrtx_max) - max nrtx for tcp */
#define TCP_MAX_SYN_NRTX    0x10 /* set (pcb->nrtx_syn_max) - max syn nrtx for tcp */
#endif /* LWIP_TCP */

/*
 * Additional options, not kept in so_options.
 */
#define SO_DEBUG        0x0001 /* Unimplemented: turn on debugging info recording */
#define SO_ACCEPTCONN   0x0002 /* socket has had listen() */
#define SO_DONTROUTE    0x0010 /* Unimplemented: just use interface addresses */
#define SO_USELOOPBACK  0x0040 /* Unimplemented: bypass hardware when possible */
#define SO_LINGER       0x0080 /* linger on close if data present */
#define SO_DONTLINGER   ((int)(~SO_LINGER))
#define SO_OOBINLINE    0x0100 /* Unimplemented: leave received OOB data in line */
#define SO_REUSEPORT    0x0200 /* Unimplemented: allow local address & port reuse */
#define SO_SNDBUF       0x1001 /* Unimplemented: send buffer size */
#define SO_RCVBUF       0x1002 /* receive buffer size */
#define SO_SNDLOWAT     0x1003 /* Unimplemented: send low-water mark */
#define SO_RCVLOWAT     0x1004 /* Unimplemented: receive low-water mark */
#define SO_SNDTIMEO     0x1005 /* send timeout */
#define SO_RCVTIMEO     0x1006 /* receive timeout */
#define SO_ERROR        0x1007 /* get error status and clear */
#define SO_TYPE         0x1008 /* get socket type */
#define SO_CONTIMEO     0x1009 /* Unimplemented: connect timeout */
#define SO_NO_CHECK     0x100a /* don't create UDP checksum */
#define SO_BINDTODEVICE 0x100b /* bind to device */
#define SO_NOSACK       0x100c /* disable SACK option */
#define SO_NOSCALE      0x100d /* disable Window Zoom */
#define SO_CLOSETIMEO   0x100e /* close block time */
/*
 * Level number for (get/set)sockopt() to apply to socket itself.
 */
#define  SOL_SOCKET  0xfff    /* options for socket level */
/*
 * Option flags per-socket. These must match the SOF_ flags in ip.h (checked in init.c)
 */
#define SO_REUSEADDR   0x0004 /* Allow local address reuse */
#define SO_KEEPALIVE   0x0008 /* keep connections alive */
#define SO_BROADCAST   0x0020 /* permit to send and to receive broadcast messages (see IP_SOF_BROADCAST option) */

#if !(defined ST_TEST || defined IT_TEST || defined UT_TEST)
/* Make FD_SETSIZE match NUM_SOCKETS in socket.c */
#ifdef FD_SETSIZE
#undef FD_SETSIZE
#endif
#define FD_SETSIZE    MEMP_NUM_NETCONN

#define LWIP_SELECT_MAXNFDS (FD_SETSIZE + LWIP_SOCKET_OFFSET)
#define FDSETSAFESET(n, code) do { \
    if (((n) - LWIP_SOCKET_OFFSET < MEMP_NUM_NETCONN) && (((int)(n) - LWIP_SOCKET_OFFSET) >= 0)) { \
    code; }} while (0)
#define FDSETSAFEGET(n, code) (((n) - LWIP_SOCKET_OFFSET < MEMP_NUM_NETCONN) && \
    (((int)(n) - LWIP_SOCKET_OFFSET) >= 0) ? (code) : 0)
#define FD_SET(n, p)  FDSETSAFESET(n, (p)->fd_bits[((n)-LWIP_SOCKET_OFFSET)/8] = \
    (u8_t)((p)->fd_bits[((n)-LWIP_SOCKET_OFFSET)/8] | (1 << (((n)-LWIP_SOCKET_OFFSET) & 7))))
#define FD_CLR(n, p)  FDSETSAFESET(n, (p)->fd_bits[((n)-LWIP_SOCKET_OFFSET)/8] = \
    (u8_t)((p)->fd_bits[((n)-LWIP_SOCKET_OFFSET)/8] & ~(1 << (((n)-LWIP_SOCKET_OFFSET) & 7))))
#define FD_ISSET(n, p) FDSETSAFEGET(n, (p)->fd_bits[((n)-LWIP_SOCKET_OFFSET)/8] & (1 << (((n)-LWIP_SOCKET_OFFSET) & 7)))
#define FD_ZERO(p)    memset_s((void*)(p), sizeof(*(p)), 0, sizeof(*(p)))

typedef struct fd_set {
    unsigned char fd_bits [(FD_SETSIZE+7)/8];
} fd_set;

#ifndef LWIP_TIMEVAL_PRIVATE
#define LWIP_TIMEVAL_PRIVATE 1
#endif

#if LWIP_TIMEVAL_PRIVATE
struct timeval {
    long    tv_sec;         /* seconds */
    long    tv_usec;        /* and microseconds */
};
#endif /* LWIP_TIMEVAL_PRIVATE */
#endif
/**
 * Protocol family. Will always be one of these two
 */
typedef enum {
    AF_INET = 2,
    AF_INET6 = 10
} soc_protocol_family;

/**
 * Protocol. UDP/TCP supported.
 */
typedef enum {
    ICMP = 1,
    TCP = 6,
    UDP = 17,
    RAW = 255
} soc_protocol_type;

/**
 * Socket type.
 */
typedef enum {
    SOCK_NONE = 0,
    SOCK_STREAM = 1,
    SOCK_DGRAM = 2,
    SOCK_RAW = 3
} soc_socket_type;

/**
 * Socket close type.
 */
typedef enum {
    SOCK_CLOSE_NORMAL_MODE = 0,
    SOCK_CLOSE_FORCE_MODE = 1,
} soc_socket_close_type;

/**
 * Message Flags
 * Forced enumeration values to enable or of multiple flags.
 */
typedef enum {
    SOC_MSG_NORMAL      = 0,
    SOC_MSG_NEXCEPTION  = 0x100,
    SOC_MSG_NRELEASE    = 0x200,
    SOC_MSG_NEXCEPTION_AND_RELEASE  = 0x300,
    SOC_MSG_NRELEASE_AFTER_REPLY    = 0x400,
    SOC_MSG_NEXCEPTION_AND_RELEASE_AFTER_REPLY  = 0x500,
    SOC_MSG_NBIP_DATA   = 0x800,
} soc_sock_msg_flag;

/**
 * Socket status
 * Indicate the socket status updated
 */
typedef enum {
    SOC_TCP_CONNECTED,
    SOC_TCP_SENT,
    SOC_TCP_RECV,
    SOC_TCP_ERR,
    SOC_TCP_CONNECTION_CLOSED,         /* Close by protocol stack when server close the connection */
    SOC_SOCKET_CLOSE_PASSIVE,          /* Close by protocol stack when error happened */
    SOC_SOCKET_CLOSE_PROACTIVE,        /* Close by user */
    SOC_SOCKET_DATA_DROPPED            /* Apps cache full, DL data dropped */
} soc_socket_status;

typedef enum {
    SOCKET_INITIAL,
    SOCKET_OPENING,
    SOCKET_CONNECTED,
    SOCKET_CLOSING,
    SOCKET_BUTT,
} soc_socket_state;

typedef enum {
    BUFFER_ACCESS_MODE = 0,
    DIRECT_PUSH_ACCESS_MODE,
    TRANSPARENT_ACCESS_MODE,
} soc_data_access_mode;

typedef struct {
    soc_protocol_family     family;
    soc_protocol_type       proto;
    ip_addr_t               remote_ipaddr;
    uint16_t                remote_port;
    uint16_t                local_port;
    soc_socket_state        state;
    soc_data_access_mode    mode;
} soc_socket_info;

typedef struct {
    int l_onoff;         /* Indicates whether linger option is enabled. */
    int l_linger;        /* Linger time, in seconds. */
} linger_t;

/**
 * length of socket. IPv4 & IPv6 sockaddr have different lengths,
 * so is always passed in as sizeof() the sockadd passed in.
 */
typedef uint32_t   socklen_t;

/* If your port already typedef's sa_family_t, define SA_FAMILY_T_DEFINED
   to prevent this code from redefining it. */
typedef uint8_t    sa_family_t;

/* If your port already typedef's in_port_t, define IN_PORT_T_DEFINED
   to prevent this code from redefining it. */
typedef uint16_t   in_port_t;

/**
 * standard sockaddr for casting
 */
struct sockaddr {
    uint8_t              sa_len;
    sa_family_t          sa_family;         /* address family, e.g. AF_INET, AF_INET6 */
    char                 sa_data[14];              /* sockadder specific data 23: data size */
};

#if LWIP_IPV4
/* members are in network byte order */
struct sockaddr_in {
    u8_t            sin_len;
    sa_family_t     sin_family;
    in_port_t       sin_port;
    struct in_addr  sin_addr;
#define SIN_ZERO_LEN 8
    char            sin_zero[SIN_ZERO_LEN];
};
#endif /* LWIP_IPV4 */

#if LWIP_IPV6
struct sockaddr_in6 {
    u8_t            sin6_len;      /* length of this structure    */
    sa_family_t     sin6_family;   /* AF_INET6                    */
    in_port_t       sin6_port;     /* Transport layer port #      */
    u32_t           sin6_flowinfo; /* IPv6 flow information       */
    struct in6_addr sin6_addr;     /* IPv6 address                */
    u32_t           sin6_scope_id; /* Set of interfaces for scope */
};
#endif /* LWIP_IPV6 */

union sockaddr_aligned {
    struct sockaddr sa;
#if LWIP_IPV6
    struct sockaddr_in6 sin6;
#endif /* LWIP_IPV6 */
#if LWIP_IPV4
    struct sockaddr_in sin;
#endif /* LWIP_IPV4 */
};

struct addrinfo {
    int               ai_flags;      /* Input flags. */
    int               ai_family;     /* Address family of socket. */
    int               ai_socktype;   /* Socket type. */
    int               ai_protocol;   /* Protocol of socket. */
    socklen_t         ai_addrlen;    /* Length of socket address. */
    struct sockaddr  *ai_addr;       /* Socket address of socket. */
    char             *ai_canonname;  /* Canonical name of service location. */
    struct addrinfo  *ai_next;       /* Pointer to next in list. */
};

struct tcp_info {
    uint8_t tcpi_state;      /* tcp_pcb state: SYN_SENT, ESTABLISHED, etc, see tcp_state enum define in tcp.h */
    uint8_t tcpi_nrtx;       /* tcp_pcb nrtx: number of retransmissions */
    uint8_t tcpi_dupacks;    /* tcp_pcb dupacks: number of dupacks */
    uint8_t tcpi_last_timer; /* tcp_pcb last_timer */
};

#define SOCKADDR_TO_IPADDR_PORT_INNER(sockaddr, ipaddr, port) sockaddr_to_ipaddr_port_inner(sockaddr, ipaddr, &(port))

#define IP6ADDR_PORT_TO_SOCKADDR_INNER(sin6, ipaddr, port) do { \
    (sin6)->sin6_len = sizeof(struct sockaddr_in6); \
    (sin6)->sin6_family = AF_INET6; \
    (sin6)->sin6_port = lwip_htons((port)); \
    (sin6)->sin6_flowinfo = 0; \
    inet6_addr_from_ip6addr(&(sin6)->sin6_addr, ipaddr); \
    (sin6)->sin6_scope_id = ip6_addr_zone(ipaddr); } while (0)

#define IP4ADDR_PORT_TO_SOCKADDR_INNER(sin, ipaddr, port) do { \
    (sin)->sin_len = sizeof(struct sockaddr_in); \
    (sin)->sin_family = AF_INET; \
    (sin)->sin_port = lwip_htons((port)); \
    inet_addr_from_ip4addr(&(sin)->sin_addr, ipaddr); \
    memset_s((sin)->sin_zero, SIN_ZERO_LEN, 0, SIN_ZERO_LEN); } while (0)

#define IPADDR_PORT_TO_SOCKADDR_INNER(sockaddr, ipaddr, port) do { \
    if (IP_IS_ANY_TYPE_VAL(*(ipaddr)) || IP_IS_V6_VAL(*(ipaddr))) { \
        IP6ADDR_PORT_TO_SOCKADDR_INNER((struct sockaddr_in6*)(void*)(sockaddr), ip_2_ip6(ipaddr), port); \
    } else { \
        IP4ADDR_PORT_TO_SOCKADDR_INNER((struct sockaddr_in*)(void*)(sockaddr), ip_2_ip4(ipaddr), port); \
    }} while (0)

void sockaddr_to_ipaddr_port_inner(const struct sockaddr *sockaddr, ip_addr_t *ipaddr, uint16_t *port);

/** @brief socket recv notify callback type
 * @param socket that has received data
 * @param length amount of data to be read
 * @param addr passed into callback
 * @param addr_len length of sockaddr
*/
typedef void (*socket_recv_notify_fn)(int socket, ssize_t length, uint8_t *data, soc_data_access_mode access_mode);

/** @brief socket sent notify callback type
 * @param socket that has send data
 * @param seq_num data sequence number
 * @param status boolean indicating success or failure
*/
//modify by unionman
typedef void (*socket_sent_notify_fn)(int socket, uint8_t seq_num, bool status, uint16_t data_len);
//end
/** @brief socket status notify callback type
 * @param socket that status need report
 * @param status to report
 * @param arg socket send/recv/drop data len, or errno
*/
typedef void (*socket_status_notify_fn)(int socket, soc_socket_status status, int arg);

/** @defgroup libSOC_SOCKET libSOC Network Socket
 * libSoc Socket API
 * @ingroup LIBSOC
 * @{
 * */
/** @brief initialise sockets
  */
void uapi_socket_init(void);

/**
 * @brief Create a socket. If all available sockets are in use, this will return an error
 * @param domain Protocol family. AF_INET for IPv4, AF_INET6 for IPv6
 * @param socket socket_type.
 * @param protocol protcol numbr. UDP/17, TCP/6 supported.
 * @return socket number or error value if a socket can't be allocated.
 */
int socket(soc_protocol_family domain, soc_socket_type type, soc_protocol_type protocol);
int uapi_lwip_socket(soc_protocol_family domain, soc_socket_type type, soc_protocol_type protocol);

/** @brief Bind a socket to a port. The notify callback can be null, or a pointer to a callback
 * that will be called when there is data to receive.
 * @param sock_num socket number from socket()
 * @param sock_address   address structure, needs to set IP_ADDR_ANY and the local port
 * @param sock_len    lenght of socket address
 * @param socket_notify function to be called on packet receive, or null
 * @return ERR_OK or other err_t value for error
 */
int bind(int sock_num, const struct sockaddr *sock_address, socklen_t sock_len,
    socket_recv_notify_fn socket_notify_callback);
/** @brief initiate a connection on a socket.
 * @param sock_num socket number from socket()
 * @param dest_addr remote ip address to connect
 * @param dest_addr_length The lenght of socket address
 * @return ERR_OK or other err_t value for error
 */
ssize_t connect(int sock_num, const struct sockaddr *dest_addr, uint16_t dest_addr_length);

/** @brief send data to a specified remote host/port
 * @param sock_num socket number from socket()
 * @param message data to be sent
 * @param length length of data to be sent
 * @param dest_addr   address to send datagram
 * @param dest_len    length of destination socket
 * @param flags       controls aspects of operation. no flags specified so far
 * @return number of bytes of data transmitted in buffer,
 * ERR_OK if no data is available, and other err_t value if there is an error
 */
ssize_t sendto(int sock_num, uint8_t seq_num, const void *message,
    size_t length, const struct sockaddr *dest_addr, socklen_t dest_len);

/** @brief send data on a socket with indication, it indicates if the message reach base station.
 * @param sock_num socket number from socket()
 * @param seq_num data sequence number
 * @param message data to be sent
 * @param length length of data to be sent
 * @param flags       controls aspects of operation. no flags specified so far
 * @return number of bytes of data transmitted in buffer,
 * ERR_OK if no data is available, and other err_t value if there is an error
 */
ssize_t send(int sock_num, uint8_t seq_num, const void *message, size_t length);

/** @brief Receive data. Can be called in blocking or non-blocking mode. Notify callback will trigger
 * when recvfrom() would return data.
 * @param sock_num socket number from socket()
 * @param buffer buffer of length length
 * @param length length of buffer
 * @param flags  controls aspects of operation. e.g. Block/Non-Block operation
 * @param src_addr  address datagram recevied from, can be NULL
 * @param src_len   length of destination socket.
 * Needs to be set to size of buffer passed in to dest_addr, returns with actual length.
 * @return number of bytes of data returned in buffer,
 * ERR_OK if no data is available, and other err_t value if there is an error
 */
ssize_t recv(int sock_num, void *buffer, size_t length, struct sockaddr *src_addr, socklen_t src_len);

 /** @brief Close a socket.
  * @param sock_num socket number from socket()
  * @return ERR_OK or other err_t value for error
  */
int closesocket(int sock_num, uint32_t timeout);
int closesock(int sock_num);

 /** @brief remaining data to be read from a socket.
  * @param sock_num socket number from socket()
  * @return length >= 0 or err_t value < 0 if there is an error.
  */
int uapi_get_sock_remain_len(int sock_num);
int uapi_get_sock_total_len(int sock_num);
/**
 * set callbacks for socket
 * @param sock_num Socket been set callbacks
 * @param socket_sent_notify_callback Function to call to return sent result
 * @param socket_status_notify_callback Function to call to report socket status
 */
soc_ret uapi_sock_callback_set(int sock_num, socket_sent_notify_fn socket_sent_notify_callback,
    socket_status_notify_fn socket_status_notify_callback);

/**
* @brief get list of data seqs
* @param sock_num socket number
* @param seqs_max_length size of seqs buffer in bytes
* @param seqs_num number of pending data items returned
* @param seqs a pointer to a buffer of seqs_max_length bytes
*/
soc_ret uapi_get_pending_data_seqs(uint16_t sock_num, uint16_t seqs_max_length, uint16_t *seqs_num, uint8_t *data_seqs);

soc_ret uapi_sock_access_mode_set(int sock_num, soc_data_access_mode access_mode);

soc_ret uapi_get_socket_status(int sock_num, soc_socket_info *info);

void socket_stop_tcp_close_timer(int sock_num);

void socket_data_sent_callback(uint16_t data_seq, bool status);

soc_socket_type get_sock_type(int sock_num);

soc_socket_state get_sock_state(int sock_num);

ssize_t check_connect(int sock_num, const struct sockaddr *dest_addr, uint16_t dest_addr_length);

int setsockopt(int s, int level, int optname, const void *optval, socklen_t optlen);

int getsockname(int s, struct sockaddr *name, socklen_t *namelen);
int uapi_lwip_getsockname(int s, struct sockaddr *name, socklen_t *namelen);

int getpeername(int s, struct sockaddr *name, socklen_t *namelen);
int uapi_lwip_getpeername(int s, struct sockaddr *name, socklen_t *namelen);

int ioctlsocket(int s, long cmd, void *argp);

int getaddrinfo(const char *nodename, const char *servname, const struct addrinfo *hints, struct addrinfo **res);

//um add
int getaddrinfowithtype(uint8_t cid, const char *nodename, const char *servname, const struct addrinfo *hints, struct addrinfo **res);

const char* sockaddr_to_ipstr(const struct sockaddr* sa);
//um add end

void freeaddrinfo(struct addrinfo *ai);

int lwip_select(int maxfdp1, fd_set *readset, fd_set *writeset, fd_set *exceptset,
    const struct timeval *time);
int uapi_lwip_select(int maxfdp1, fd_set *readset, fd_set *writeset, fd_set *exceptset, const struct timeval *time);

ssize_t lwip_recv(int s, void *mem, size_t len, int flags);

ssize_t lwip_recvfrom(int s, void *mem, size_t len, int flags, struct sockaddr *from, socklen_t *fromlen);

ssize_t lwip_send(int s, const void *data, size_t size, int flags);

ssize_t lwip_sendto(int s, const void *data, size_t size, int flags, const struct sockaddr *to, socklen_t tolen);
ssize_t uapi_lwip_sendto(int s, const void *data, size_t size, int flags, const struct sockaddr *to, socklen_t tolen);

int uapi_lwip_getsockopt(int s, int level, int optname, void *optval, socklen_t *optlen);

int uapi_lwip_setsockopt(int s, int level, int optname, const void *optval, socklen_t optlen);

int uapi_lwip_fcntl(int s, int cmd, int val);
int uapi_lwip_ioctl(int s, long cmd, void *argp);
ssize_t uapi_lwip_connect(int sock_num, const struct sockaddr *dest_addr, uint16_t dest_addr_length);
ssize_t uapi_lwip_send(int sock_num, const void *message, size_t length, int flags);
ssize_t uapi_lwip_recvfrom(int s, void *mem, size_t len, int flags, struct sockaddr *from, socklen_t *fromlen);
ssize_t uapi_lwip_recv(int s, void *mem, size_t len, int flags);
int uapi_lwip_shutdown(int s, int how);
int uapi_lwip_close(int sock_num);
int uapi_lwip_bind(int sock_num, const struct sockaddr *sock_address, socklen_t sock_len);


int uapi_lwip_listen(int s, int backlog);
int uapi_lwip_accept(int s, struct sockaddr *addr, socklen_t *addrlen);

lwip_socket_nv *get_lwip_socket_nv(void);
/** @} end of group libSOC_SOCKET */

// unionman add start
void remove_message_header(int sock_num);
// unionman add end
#endif /*  EXT_LIB_SOCKET_H */
