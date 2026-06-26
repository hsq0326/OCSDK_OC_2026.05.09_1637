/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_LOG_H
#define HI2131_L3_NAS_LOG_H

#include "log_protocol.h"


#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

/* NAS中的事件名的枚举 */
typedef enum {
    NAS_EVENT_NAME = 0,
    NAS_EVENT_NAME1
} nas_event_name_t;

/* NAS构造的维测结构体 */
typedef struct {
    stack_message_header_t       header;
    nas_event_name_t         event_log;
    uint32_t             line_no;
    uint32_t             para_num;
    uint32_t             data[INFO_PARA_MAX];
} nas_mt_src;

void NasLogHelper(nas_event_name_t event_log, uint32_t line_no, msg_id_t msg_id,
                  soc_log_level option, uint32_t para_num, ...);

/* 供外部调用的Nas接口函数 */
#define NAS_ERROR_LOG(eventName, para_num, ...)         NasLogHelper((nas_event_name_t)(eventName), __LINE__, \
    NAS_ERROR_MSG_ID, SOC_LOG_LEVEL_ERROR, para_num, __VA_ARGS__)

#define NAS_WARNING_LOG(eventName, para_num, ...)       NasLogHelper((nas_event_name_t)(eventName), __LINE__, \
    NAS_WARNING_MSG_ID, SOC_LOG_LEVEL_WARNING, para_num, __VA_ARGS__)

#define NAS_NOTICE_LOG(eventName, para_num, ...)        NasLogHelper((nas_event_name_t)(eventName), __LINE__, \
    NAS_NOTICE_MSG_ID, SOC_LOG_LEVEL_NOTICE, para_num, __VA_ARGS__)

#define NAS_INFO_LOG(eventName, para_num, ...)          NasLogHelper((nas_event_name_t)(eventName), __LINE__, \
    NAS_INFO_MSG_ID, SOC_LOG_LEVEL_INFO, para_num, __VA_ARGS__)

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif


#endif