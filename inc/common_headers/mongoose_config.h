#ifndef MONGOOSE_CONFIG_H
#define MONGOOSE_CONFIG_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <errno.h>
#include "lwip/ip_addr.h"
#include "soc_socket.h"
#include "cmsis_os2.h"
//#include "fcntl.h"


#define MG_ARCH MG_ARCH_CMSIS_RTOS2
#define MG_ENABLE_IPV6      1   // 启用 IPv6 支持（默认 0）
#define MG_ENABLE_LOG       1   // 启用日志输出（需实现 mg_log()）
#define MG_ENABLE_PACKED_FS 1   // 启用嵌入式文件系统（需绑定 .c 文件）

#define MG_ENABLE_MD5       1

#define MG_ENABLE_TCPIP     0   // 使用内置 TCP/IP 协议栈（需实现驱动）
#define MG_ENABLE_LWIP      0   // 禁用 LWIP 协议栈（LWIP 接口，海思自己封装的）
#ifdef  CFG_SSL_ENABLE
#define MG_TLS              MG_TLS_MBED  //启用mbedtls加密库
#endif
#define MG_ENABLE_PROFILE   0

#ifdef CFG_QI_POS_ENABLE
#define MG_IO_SIZE          (4096 + 128)    // 单次 I/O 操作缓冲区大小
#define MG_MAX_RECV_SIZE    (4096 + 128 + 128)
#else
#define MG_IO_SIZE          4096    // 单次 I/O 操作缓冲区大小
#define MG_MAX_RECV_SIZE    (4096 + 128)
#endif

#define MG_MAX_CONNS        32      // 最大并发连接数（嵌入式场景建议调小）
#define MG_MAX_HTTP_HEADERS 30      // HTTP 请求头最大数量

#define MG_ENABLE_RL         0
#define MG_ENABLE_CUSTOM_LOG 1

#define MG_MBEDTLS_DEBUG_LEVEL 2

#define UM_HI2131
#define MG_DEFAULT_CID_ANY (255)

#define closesocket(x) hal_close(x)

#ifndef lwip_setsockopt
#define lwip_setsockopt(s,level,optname,opval,optlen) uapi_lwip_setsockopt(s,level,optname,opval,optlen)
#endif


#define IPPROTO_IP      0
#define IPPROTO_ICMP    1
#define IPPROTO_TCP     6
#define IPPROTO_UDP     17

#define TCP_NODELAY    0x01    /* don't delay send to coalesce packets */
#define TCP_KEEPALIVE  0x02    /* send KEEPALIVE probes when idle for pcb->keep_idle milliseconds */
#define TCP_KEEPIDLE   0x03    /* set pcb->keep_idle  - Same as TCP_KEEPALIVE, but use seconds for get/setsockopt */
#define TCP_KEEPINTVL  0x04    /* set pcb->keep_intvl - Use seconds for get/setsockopt */
#define TCP_KEEPCNT    0x05    /* set pcb->keep_cnt   - Use number of probes sent for get/setsockopt */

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


/* IPv6 Internet address */
typedef u8_t sa_family_t;
typedef u16_t in_port_t;

#if 0
struct in6_addr
{
  union
  {
    uint8_t       u6_addr8[16];
    uint16_t      u6_addr16[8];
    uint32_t      u6_addr32[4];
  } in6_u;
};

struct sockaddr_in6
{
  sa_family_t     sin6_family;      /* Address family: AF_INET6 */
  in_port_t       sin6_port;        /* Port in network byte order */
  uint32_t        sin6_flowinfo;    /* IPv6 traffic class and flow information */
  struct in6_addr sin6_addr;        /* IPv6 Internet address */
  uint32_t        sin6_scope_id;    /* Set of interfaces for a scope */
};
#endif

int listen(int s, int backlog);

ssize_t recvfrom(int s, void *mem, size_t len, int flags,
              struct sockaddr *from, socklen_t *fromlen);
int select(int maxfdp1, fd_set *readset, fd_set *writeset, fd_set *exceptset,
            struct timeval *timeout);

int hal_socket(uint8_t cid, int domain, int type, int protocol, void* mg_connect);

ssize_t hal_send(int s, const void *data, size_t size, int flags);

ssize_t hal_sendto(int s, const void *data, size_t size, int flags,
            const struct sockaddr *to, socklen_t tolen);
int hal_recv(int sock_num, void *buffer, size_t length, struct sockaddr *src_addr, socklen_t src_len);
int hal_close(int s);
void uart_log_char(char ch, void *param);
int hal_select(int s);

/* select */
void um_mg_poll_osSemNew(void);
void um_mg_poll_osSemAcquire(void);
void um_mg_poll_osSemRelease(void);
#endif
