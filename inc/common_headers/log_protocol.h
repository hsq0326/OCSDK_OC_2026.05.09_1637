/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: logging mechanism with knowledge of the layers in the stack
 */
#ifndef LOG_PROTOCOL_H
#define LOG_PROTOCOL_H

#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include "stack_message.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

typedef enum {
    SOC_LOG_LEVEL_ERROR = 2,
    SOC_LOG_LEVEL_WARNING,
    SOC_LOG_LEVEL_NOTICE,
    SOC_LOG_LEVEL_INFO
} soc_log_level;

/* 维测结构体头（工具组提供） */
typedef struct {
    uint32_t id;
    uint32_t src_id;
    uint32_t dest_id;
} ext_diag_report_sys_id;

/* 维测提供的接口声明 */
uint32_t uapi_diag_report_sys_message(ext_diag_report_sys_id *layer_msg, void *packet,
    uint16_t packet_size, uint32_t option);

#define INFO_PARA_MAX  4

/* 层间消息封装的日志 */
#define LAYER_LOG(msg) do { \
    ext_diag_report_sys_id layer_msg; \
    layer_msg.id = (msg)->header.message_id; \
    layer_msg.src_id = (msg)->header.src; \
    layer_msg.dest_id = (msg)->header.dest; \
    void *packet = (uint8_t *)(msg) + sizeof(stack_message_header_t); \
    uapi_diag_report_sys_message(&layer_msg, packet, (((msg)->header.length) - sizeof(stack_message_header_t)), \
        SOC_LOG_LEVEL_WARNING); \
} while (0)

/* 封装级别的日志 */
#define BUILD_LOG(msg, option) do { \
    ext_diag_report_sys_id layer_msg; \
    layer_msg.id = (msg)->header.message_id; \
    layer_msg.src_id = (msg)->header.src; \
    layer_msg.dest_id = (msg)->header.dest; \
    void *packet = (uint8_t *)(msg) + sizeof(stack_message_header_t); \
    uapi_diag_report_sys_message(&layer_msg, packet, (((msg)->header.length) - sizeof(stack_message_header_t)), \
        option); \
} while (0)

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif


#endif
