#ifndef __UM_SOCKET_H__
#define __UM_SOCKET_H__

#include <stdint.h>
#include <stdio.h>
#include <securec.h>
#include "lwip/inet.h"

#define MEMP_NUM_NETCONN                20

#define SEND_MAX_LEN          1460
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

#define TCP_LOCAL_PORT_RANGE_START        0xc000
#define TCP_LOCAL_PORT_RANGE_END          0xf000

#define UDP_LOCAL_PORT_RANGE_START        0xc000
#define UDP_LOCAL_PORT_RANGE_END          0xf000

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


#ifndef SOCK_STREAM
#define SOCK_STREAM 1
#endif

#ifndef SOCK_DGRAM
#define SOCK_DGRAM 2
#endif

#ifndef AI_PASSIVE
#define AI_PASSIVE      0x01
#endif

#ifndef MSG_PEEK
#define MSG_PEEK       0x00002
#endif


#define AF_UNSPEC       0
#define AF_INET         2
#if LWIP_IPV6
#define AF_INET6        10
#else /* LWIP_IPV6 */
#define AF_INET6        AF_UNSPEC
#endif /* LWIP_IPV6 */
#define PF_INET         AF_INET
#define PF_INET6        AF_INET6
#define PF_UNSPEC       AF_UNSPEC

#define IPPROTO_IP      0
#define IPPROTO_ICMP    1
#define IPPROTO_TCP     6
#define IPPROTO_UDP     17
#if LWIP_IPV6
#define IPPROTO_IPV6    41
#define IPPROTO_ICMPV6  58
#endif /* LWIP_IPV6 */
#define IPPROTO_UDPLITE 136
#define IPPROTO_RAW     255


typedef enum {
    UM_TCP_CONNECTED,
    UM_TCP_SENT,
    UM_TCP_RECV,
    UM_TCP_ERR,
    UM_TCP_CONNECTION_CLOSED,         /* Close by protocol stack when server close the connection */
    UM_SOCKET_CLOSE_PASSIVE,          /* Close by protocol stack when error happened */
    UM_SOCKET_CLOSE_PROACTIVE,        /* Close by user */
    UM_SOCKET_DATA_DROPPED            /* Apps cache full, DL data dropped */
} um_socket_status;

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

/** @brief socket sent notify callback type
 * @param socket that has send data
 * @param seq_num data sequence number
 * @param status boolean indicating success or failure
 * @param sent len
*/
typedef void (*socket_sent_notify_fn)(int socket, uint8_t seq_num, bool status, uint16_t data_len);
/** @brief socket status notify callback type
 * @param socket that status need report
 * @param status to report
 * @param arg socket send/recv/drop data len, or errno
*/
typedef void (*socket_status_notify_fn)(int socket, um_socket_status status, int arg);

/**
 * standard sockaddr for casting
 */
struct sockaddr {
    uint8_t              sa_len;
    sa_family_t          sa_family;         /* address family, e.g. AF_INET, AF_INET6 */
    char                 sa_data[14];              /* sockadder specific data 23: data size */
};

struct hostent {
    char  *h_name;      /* Official name of the host. */
    char **h_aliases;   /* A pointer to an array of pointers to alternative host names,
                           terminated by a null pointer. */
    int    h_addrtype;  /* Address type. */
    int    h_length;    /* The length, in bytes, of the address. */
    char **h_addr_list; /* A pointer to an array of pointers to network addresses (in
                           network byte order) for the host, terminated by a null pointer. */
#define h_addr h_addr_list[0] /* for backward compatibility */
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

struct sockaddr_storage {
	sa_family_t ss_family;
	char __ss_padding[128-sizeof(long)-sizeof(sa_family_t)];
	unsigned long __ss_align;
};

int um_socket_open(int domain, int type, int protocol);
int um_socket_connect(int s, const struct sockaddr *name, socklen_t namelen);
int um_socket_sendto(int s, const void *dataptr, size_t size, int flags,
    const struct sockaddr *to, socklen_t tolen);
int um_socket_send(int s, const void *dataptr, size_t size, int flags);
int um_socket_recv(int s, void *mem, size_t len, int flags);
int um_socket_recvfrom(int s, void *mem, size_t len, int flags,
      struct sockaddr *from, socklen_t *fromlen);
int um_socket_close(int s);
int um_socket_select(int maxfdp1, fd_set *readset, fd_set *writeset, fd_set *exceptset,
                struct timeval *timeout);
int um_socket_getpeername(int s, struct sockaddr *name, socklen_t *namelen);
int um_socket_ioctl(int s, long cmd, void *argp);
int um_socket_setsockopt (int s, int level, int optname, const void *optval, socklen_t optlen);
int um_socket_getsockname (int s, struct sockaddr *name, socklen_t *namelen);
int um_socket_get_addr_info(const char *nodename, const char *servname, const struct addrinfo *hints, struct addrinfo **res);
int um_socket_callback_set(int sock_num, socket_sent_notify_fn socket_sent_notify_callback, socket_status_notify_fn socket_status_notify_callback);
int um_socket_getsockopt(int s, int level, int optname, void *optval, socklen_t *optlen);
void um_socket_freeaddrinfo(struct addrinfo *ai);
int um_socket_inet_pton(int af, const char *src, void *dst);
int um_socket_bind(int sock_num, const struct sockaddr *sock_address, socklen_t sock_len);
int um_socket_listen(int sock_num, int backlog);
int um_socket_accept(int sock_num, struct sockaddr *addr, socklen_t *addrlen);
int um_socket_getopt(int s, int level, int optname, void *optval, socklen_t *optlen);
int um_socket_fcntl(int s, int cmd, int val);
int getaddrinfowithtype(uint8_t cid, const char *nodename, const char *servname, const struct addrinfo *hints, struct addrinfo **res);
int um_socket_shutdown(int s, int how);

#define getpeername(s,name,namelen)               um_socket_getpeername(s,name,namelen)
#define getsockname(s,name,namelen)               um_socket_getsockname(s,name,namelen)
#define getaddrinfo(nodename, servname, hints, res)     um_socket_get_addr_info(nodename, servname, hints, res)
#define setsockopt(s,level,optname,opval,optlen)  um_socket_setsockopt(s,level,optname,opval,optlen)
#define closesocket(s)                            um_socket_close(s)
#define connect(s,name,namelen)                   um_socket_connect(s,name,namelen)
#define recv(s,mem,len,flags)                     um_socket_recv(s,mem,len,flags)
#define recvfrom(s,mem,len,flags,from,fromlen)    um_socket_recvfrom(s,mem,len,flags,from,fromlen)
#define send(s,dataptr,size,flags)                um_socket_send(s,dataptr,size,flags)
#define sendto(s,dataptr,size,flags,to,tolen)     um_socket_sendto(s,dataptr,size,flags,to,tolen)
#define socket(domain,type,protocol)              um_socket_open(domain,type,protocol)
#define select(maxfdp1,readset,writeset,exceptset,timeout)     um_socket_select(maxfdp1,readset,writeset,exceptset,timeout)
#define ioctlsocket(s,cmd,argp)                   um_socket_ioctl(s,cmd,argp)
#define freeaddrinfo(addrinfo)                    um_socket_freeaddrinfo(addrinfo)
#define bind(s,name,namelen)                      um_socket_bind(s,name,namelen)
#define listen(s,backlog)                         um_socket_listen(s,backlog)
#define accept(s,addr,addrlen)                    um_socket_accept(s,addr,addrlen)
#define getsockopt(s,level,optname,optval,optlen) um_socket_getopt(s,level,optname,optval,optlen)
#define fcntl(s,cmd,val)                          um_socket_fcntl(s,cmd,val)
#define shutdown(s,how)                           um_socket_shutdown(s,how)

#endif
