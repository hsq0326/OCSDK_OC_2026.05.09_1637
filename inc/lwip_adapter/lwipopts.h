/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: xxx
 * Author:
 * Create:
 */
#ifndef LWIPOPTS_H_
#define LWIPOPTS_H_

#include "lwipopts_shared.h"

/**
 * TCP_SND_BUF: TCP sender buffer space (bytes).
 */
#define TCP_SND_BUF                     (10 * TCP_MSS)

/**
 * TCP_WND: The size of a TCP window.  This must be at least
 * (3 * TCP_MSS) for things to work well
 *
 */
#define TCP_WND                         (3 * TCP_MSS)

#define TCP_LOCAL_PORT_RANGE_START        0xc000
#define TCP_LOCAL_PORT_RANGE_END          0xf000

#define UDP_LOCAL_PORT_RANGE_START        0xc000
#define UDP_LOCAL_PORT_RANGE_END          0xf000

#ifdef SUPPORT_SPI_NIC
#define DNS_PORT_ALLOWED(port) ((port) > 0xc000 && (port) < 0xf000)
#else
#define DNS_PORT_ALLOWED(port) ((port) >= 0x400 && (port) <= 0xc000)
#endif

#define LWIP_ND6_NUM_PREFIXES           11

/**
 * LWIP_ND6_NUM_NEIGHBORS: Number of entries in IPv6 neighbor cache
 */
#define LWIP_ND6_NUM_NEIGHBORS          2

/**
 * LWIP_ND6_NUM_DESTINATIONS: number of entries in IPv6 destination cache
 */
#define LWIP_ND6_NUM_DESTINATIONS       2

/**
 * LWIP_ND6_NUM_ROUTERS: number of entries in IPv6 default router cache
 */
#define LWIP_ND6_NUM_ROUTERS            2

/** DNS maximum host name length supported in the name table, contains the end of '\0'. */
#define DNS_MAX_NAME_LENGTH             256

/* set default retransmission timeout to 3 secs, same as open source */
#define LWIP_TCP_RTO_DEFAULT_SECS       3
/* set minimum configured keepidle time to 15 mins */
#define LWIP_TCP_MIN_IDLE_TIME_SECS     900
/* set maximum segment lifetime to 60 secs */
#define LWIP_TCP_MSL_DEFAULT_SECS       60

/* The TCP timer interval in milliseconds. */
#define TCP_TMR_INTERVAL       1000

/* Disable support VJ header compression. */
#define VJ_SUPPORT                      0

#ifdef LOSCFG_FS_VFS
#undef LOSCFG_FS_VFS
#endif

#endif /* LWIPOPTS_H_ */
