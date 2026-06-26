#ifndef __UM_PING_H__
#define __UM_PING_H__

#include "lwip_public.h"

typedef void (*um_ping_callback)(const char *host, ip_addr_t *ip_addr, icmp_ping_callback type,
    soc_ping_result *ping_result);

/**
 * @brief 发送ping请求
 *
 * @param [in] host 主机地址
 * @param [in] count 请求次数
 * @param [in] callback 回调函数
 *
 * @return 操作结果，参见 @ref um_err_code_e
 */
int32_t um_do_ping(const char *host, uint8_t count, um_ping_callback callback);

#endif
