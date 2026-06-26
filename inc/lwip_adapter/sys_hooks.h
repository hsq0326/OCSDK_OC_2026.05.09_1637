/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: xxx
 * Author:
 * Create:
 */

#ifndef SRC_LIB_LWIP_PLATFORM_INCLUDE_SYS_HOOKS_H_
#define SRC_LIB_LWIP_PLATFORM_INCLUDE_SYS_HOOKS_H_

#include "lwip/netif.h"
#include "lwip/ip4_addr.h"

/* Implementation for the IP4_ROUTE_SRC macro. */
struct netif *sys_hooks_ip4_route_src(const ip4_addr_t *dest, const ip4_addr_t *src);

struct netif *sys_hooks_ip6_route_src(const ip6_addr_t *dest, const ip6_addr_t *src);
#endif /* SRC_LIB_LWIP_PLATFORM_INCLUDE_SYS_HOOKS_H_ */
