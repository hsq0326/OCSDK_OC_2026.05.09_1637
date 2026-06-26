/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: xxx
 * Author:
 * Create:
 */

#ifndef TAF_NDIS_CDS_H
#define TAF_NDIS_CDS_H

#include "stack_message.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

/* 定义网络字节与主机字节序转换 */
/* _BYTE_ORDER==_LITTLE_ENDIAN */
#define ip_ntohl(x)                  ((((x) & 0x000000ff) << 24) | \
                                       (((x) & 0x0000ff00) <<  8) | \
                                       (((x) & 0x00ff0000) >>  8) | \
                                       (((x) & 0xff000000) >> 24))

#define ip_htonl(x)                  ((((x) & 0x000000ff) << 24) | \
                                       (((x) & 0x0000ff00) <<  8) | \
                                       (((x) & 0x00ff0000) >>  8) | \
                                       (((x) & 0xff000000) >> 24))

#define ip_ntohs(x)                  ((((x) & 0x00ff) << 8) | (((x) & 0xff00) >> 8))

#define ip_htons(x)                  ((((x) & 0x00ff) << 8) | (((x) & 0xff00) >> 8))

#define ip_get_version(ip_pkt)               ((ip_pkt)[0] >> 4)
#define ip_get_ihl(ip_pkt)                   ((ip_pkt)[0] & 0xF)

#define IP_HDR_OFFSET                        2

/* IPv4 */
#define IP_IPV4_VERSION                      4        /* IPv4版本号     */
#define IP_IPV4_HDR_LEN                      20       /* IPV4固定头长度 */
#define IP_IPV4_ADDR_LEN                     4        /* IPV4地址长度 */
#define IP_IPV4_HDR_TTL                      128      /* IPV4 头中的TTL字段默认值 */
#define IPV4_ADDR_LENGTH                     4        /* IPV4地址长度 */
#define IPV4_TAF_HDR_MIN_LEN                 0x5      /* IPV4头最小长度，即4*5=20字节 */
#define IPV4_TAF_HDR_MAX_LEN                 0xF      /* IPV4头最大长度，即4*F=60字节 */
#define IPV4_TAF_TCP_HDR_LEN_UNIT            4        /* HDR单位长度，即4*F=60字节 */
#define IPV4_TAF_TCP_OPTS_CHECK_TIMES        10       /* 最大遍历检查tcp-option字段的个数 */
#define IP_IPV4_ADDR_U16_LEN                 2

/* IPv6 */
#define IP_IPV6_VERSION                      6        /* IPv6版本号     */
#define IP_IPV6_HEAD_LEN                     40       /* IPV6固定头长度 */
#define IP_IPV6_BASIC_HEAD_PAYLOAD_OFFSET    4        /* IPV6从首地址偏移到Payload Length字段的长度 */
#define IP_IPV6_BASIC_HEAD_NEXT_HEAD_OFFSET  6        /* IPV6从首地址偏移到Next Header字段的长度 */
#define IP_IPV6_EXT_HEAD_NEXT_HEAD_OFFSET    0
#define IP_IPV6_EXT_HEAD_LEN_OFFSET          1
#define IP_IPV6_ADDR_LEN                     16       /* IPV6地址长度 */
#define IP_IPV6_ADDR_U16_LEN                 8
#define IP_IPV6_ADDR_U32_LEN                 4
#define IP_IPV6_IFID_LENGTH                  8        /* IPV6 interface id长度 */

#define ip_ipv6_get_extension_len(ext_header_len)   (((ext_header_len) + 1) * 8)

/* protocol */
#define IP_PROTOCOL_ICMPV4                   0x01     /* IP承载协议是ICMP    */
#define IP_PROTOCOL_TCP                      0x06     /* IP承载协议是TCP     */
#define IP_PROTOCOL_UDP                      0x11     /* IP承载协议是UDP     */
#define IP_PROTOCOL_ESP                      50       /* IPSec ESP */
#define IP_PROTOCOL_AUTH                     51       /* IPSec AH */
#define IP_PROTOCOL_ICMPV6                   0x3A     /* IP承载协议是ICMP    */

/* udp */
#define IP_UDP_HDR_LEN                       8        /* UDP 协议头长度 */
#define IP_UDP_DHCPV6_HDR_SIZE               4        /* DHCPV6报文头长度 */

/* Ethenet */
#define ETH_MAC_ADDR_LEN                6        /* 以太网帧MAC地址长度 */
#define ETH_MIN_FRAME_SIZE              60       /* 以太网帧最小长度 */
#define ETH_MAX_FRAME_SIZE              1514     /* 以太网最大长度 */

/* DHCP报文目的端口67,定义为网络字节序 */
#define UDP_DHCP_SERVICE_PORT           0x4300   /* DHCP服务的端口号 */
#define UDP_DHCP_CLIENT_PORT            0x4400   /* DHCP Client的端口号 */

#define IP_IPV6_DHCP6_PC_PORT             546
#define IP_IPV6_DHCP6_UE_PORT             547

/* 两步交互 client发送req消息，server回应reply消息 */
#define IP_IPV6_DHCP6_INFOR_REQ           11
#define IP_IPV6_DHCP6_TYPE_REPLY          7

#define IP_ICMPV6_NA_FLAG_OFFSET        4
#define IP_ICMPV6_TARGET_ADDR_OFFSET    8

#define IP_ICMPV6_RS_HEADER_LEN         8
#define IP_ICMPV6_RA_HEADER_LEN         16
#define IP_ICMPV6_NS_HEADER_LEN         24
#define IP_ICMPV6_NA_HEADER_LEN         24

#define IP_ICMPV6_TYPE_OFFSET           0
#define IP_ICMPV6_CODE_OFFSET           1
#define IP_ICMPV6_CHECKSUM_OFFSET       2
#define IP_ICMPV6_HOP_LIMIT_OFFSET      4

#define IP_ND_OPT_UNIT_LEN              8

#define IP_IPV6_OP_TRUE                 1

#define IP_IPV6_LINK_LOCAL_PREFIX       0xfe80
#define IP_IPV6_ND_VALID_CODE           0

#define IP_MOVEMENT_4_BITS              4
#define IP_IPDATA_HIGH_4_BIT_MASK       0xF0
#define IP_IPDATA_LOW_4_BIT_MASK        0x0F

#define IP_IPV6_ND_HOP_LIMIT            0xff

#define IP_IPV6_SRC_ADDR_OFFSET         8
#define IP_IPV6_DST_ADDR_OFFSET         24

#define ND_IPV6_PREFIX_LENGTH           8

#define IP_IPV6_MAX_DNS_NUM             2

#define IP_IPV6_DHCP_OPT_LINKADDR_SIZE  6
#define IP_IPV6_DHCP_OPT_CLIENT_ID_LEN  14
#define IP_IPV6_DHCP_OPT_CLIEND_ID      1
#define IP_IPV6_DHCP_OPT_REQUEST        6

#define IP_IPV6_DHCP6_OPT_DNS_SERVERS   23
#define IP_IPV6_DHCP6_TRANS_ID_LEN      3

#define IP_IPV6_DHCP_DUID_LL_OPT_TYPE   3
#define IP_IPV6_HW_TYPE                 1
#define IP_IPV6_DHCP_OPT_SERVER_ID      2
#define IP_IPV6_DHCP_DUID_LL_OPT_LEN    10
#define IP_IPV6_DHCP6_REPLY_HDR_LEN     8                // DHCP REPLY 头四字节 + Option头四字节

#define IP_IPV6_BASIC_HOP_LIMIT_OFFSET  7

#define OFFSET_SEVEN                    7
#define OFFSET_SIX                      6
#define OFFSET_FIVE                     5

#define CFG_FLAG_VALIDITY               0x1
#define CHECK_SUM_LEN                   2
#define ROUTE_LIFETIME_FIELD_LEN        2
#define REACHABLE_TIME_FIELD_LEN        4
#define RETRANS_TIMER_FIELD_LEN         4
#define OP_MTU_RSV_LEN                  2
#define MTU_LEN                         4
#define OPT_PREFIX_INFO_LEN             4
#define VALID_LIFETIME_FIELD_LEN        4
#define SELECT_LIFETIME_FIELD_LEN       4
#define OPT_PREFIX_RSV_LEN              4
#define PREFIX_LIST_LEN                 4
#define TRANSPORT_TYPE_AND_FLOW_LABEL   3
#define PAYLOAD_LENGTH                  2
#define CHECK_SUM_BUFF_LEN              2
#define CHECK_SUM_VALID_BIT             0xffff
#define BIT_8_PREFIX_LEN                8
#define TOT_OPT_LEN                     4
#define NS_HEADER_RSV                   4
#define NA_HEADER_RSV                   3
#define NA_HEADER_FLAG                  0xa0
#define NA_FLAG_VALID_BIT               0x01
#define NWORDS_VALID_BIT                0x1f
#define CHECK_SUM_BUFF_CALC             0xff00
#define CHECK_SUM_TYPE                  0x01
#define IP_MSG_OFFSET_ONE               1
#define IP_MSG_OFFSET_TWO               2
#define OTHER_HEADER_TYPE_LEN           2
#define DHCP_OPT_LEN                    4
#define OPT_CODE_LEN                    2
#define PORT_LEN                        2

#define IPV6_ONE_OFFSET                 1
#define IPV6_TWO_OFFSET                 2
#define IPV6_THREE_OFFSET               3
#define IPV6_FOUR_OFFSET                4
#define IPV6_FIVE_OFFSET                5
#define IPV6_SIX_OFFSET                 6
#define IPV6_SEVEN_OFFSET               7
#define IPV6_EIGTH_OFFSET               8
#define IPV6_NINE_OFFSET                9
#define IPV6_TEN_OFFSET                 10
#define IPV6_ELEVEN_OFFSET              11
#define IPV6_TWELVE_OFFSET              12
#define IPV6_THIRTEEN_OFFSET            13
#define IPV6_FOURTEEN_OFFSET            14
#define IPV6_FIFTEEN_OFFSET             15
#define IPV6_SIXTEEN_OFFSET             16
#define ICMPV6_FIX_SIZE                 4
#define MULTICAST_MAC_ADDR_HEADER       0x33
#define ADDR_PADDING                    0xff
#define IPV6_MULTICAST_ADDR_FLGS        0x02
#define IPV6_MULTICAST_ADDR_SCOPE       0x01
#define IP_ADDR_PADDING                 0xfe
#define CONVERT_MAC_TO_IP               0x2

#define ND_IP_MAX_PREFIX_NUM_IN_RA      6

#define ND_IPV6_IF_OFFSET               8
#define IP_IPV6_LINK_LOCAL_MASK         0xffc0
#define IP_ICMPV6_RS_MAX_LENGTH         200
#define IP_ICMPV6_INIT_CHECKSUM         0
#define IP_PACKAGE_HEADER_RESERVE       2
#define IP_MAX_PREFIX_NUM_IN_RA         6
#define IP_ICMPV6_HEAD_LEN              8

// DHCP协议option的起始偏移
#define IPV4_DHCP_OPTION_OFFSET                       240

// dhcp msg type类型长度
#define IPV4_DHCP_OPTION_MSG_TYPE_LEN                 1

// DHCP Option 每一项头所占的长度
#define IP_DHCPV4_OPTION_ITEM_HDR_LEN                 2

// DHCP 报文中Your IP Addr Offset
#define IPV4_DHCP_HEAD_YIADDR_OFFSET                  16

// IP Address Lease Time 单位为s
#define IPV4_DHCP_LEASE_TIME                          (g_dhcp_lease_time)

// Renewal (T1) Time Value
#define IPV4_DHCP_T1                                  (IPV4_DHCP_LEASE_TIME / 2)

// Rebinding (T2) Time Value
#define IPV4_DHCP_T2                                  ((IPV4_DHCP_LEASE_TIME * 7) / 8)

// DHCP协议单元中硬件地址长度
#define IPV4_DHCP_HARDWARE_LEN                        16

// IPV4 DHCP Pkt Hostname Length
#define IPV4_DHCP_SERVER_HOST_NAME_LEN                64

// IPV4 DHCP Pkt Filename Length
#define IPV4_DHCP_FILE_NAME_LEN                       128

// dhcp 报文头cookie字段长度
#define IPV4_DHCP_HEAD_COOKIE_LEN                     4

// 以太网硬件类型
#define IPV4_DHCP_ETHERNET_HTYPE                      1

// dhcp 报文IP Address Lease Time 长度
#define IPV4_DHCP_OPTION_LEASE_TIME_LEN               4

// DHCP 报文类型
#define IPV4_DHCP_OPERATION_REQUEST                   1
#define IPV4_DHCP_OPERATION_REPLY                     2

#define DHCP_LEASE_DAY                                3
#define DHCP_LEASE_HOURS                              24
#define DHCP_LEASE_MINUTE                             60
#define DHCP_LEASE_SECONDS                            60
#define CHECK_SUM_OFFSET                              16
#define OPTION_OFFSET                                 2
#define PACKET_TYPE_OFFSET                            3

#define IP_BITMOVE_24                        24
#define IP_BITMOVE_16                        16
#define IP_BITMOVE_8                         8
#define IP_BIT_8                             8

#define PDCP_RSV_BYTES                       2

#define IP_OFFSET_ONE                     1
#define IP_OFFSET_TWO                     2
#define IP_OFFSET_THREE                   3
#define INIT_MASK                         0xfffffffe
#define FIRST_BIT                         0x00000001
#define INIT_IP_UINIT32                   0xffffffffU
#define INIT_IP_UINIT8                    0xff
#define IP_THREE_BYTES                    3
#define MAX_PREFIX_LEN                    128
#define MAC_ADDR_AND_FRM_HDR_LEN          (2 * ETH_MAC_ADDR_LEN)
#define DNS_SERVICE_PORT                  0x3500
#define FRAG_AGING_TIME_S                 1
#define ICMP_AGING_TIME_S                 10
#define DNS_AGING_TIME_S                  10
#define UDP_AGING_TIME_S                  240
#define TCP_AGING_TIME_S                  300
#define TCP_FLAG_OFFSET      13
#define TCP_SYN_FLAG         0x02
#define TCP_ACK_FLAG         0x10
#define TCP_FIN_FLAG         0x1
#define TCP_RST_FLAG         0x4
#define TCP_PUSH_FLAG        0x8
#define IPV4_UDP_FRAG_FISRT_FLAG  0x20
#define IPV6_UDP_FRAG_FISRT_FLAG  0x100
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif


#endif
