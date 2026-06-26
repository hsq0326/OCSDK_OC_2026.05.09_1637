#ifndef _UM_DNS_H_
#define _UM_DNS_H_

#include "lwip_messages.h"
#include "lwip_public.h"

#define MAX_IP_ADDR_LEN 64

int um_ip_dns_request_block(int cid, char* host, char* ip_addr_ptr, uint8_t timeout);
int um_ip_dns_request(int cid, char* host, uint8_t timeout, uint8_t retries, dns_result_callback callback ,uint8_t dns_addr_type);
#endif
