/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef SOC_UE_MESSAGE_H
#define SOC_UE_MESSAGE_H

#include "stack_message.h"
#include "errcode.h"

typedef enum {
    /* NORMAL */
    SOC_UE_NORMAL = msg_base(UE) | MSG_LOG | msg_verbosity(NORMAL),
    SOC_UE_SET_KV_NVRAM,
#ifdef  DEBUG_KV_CACHE
    SOC_UE_GET_KV_RECORD,
#endif

    /* WARNING */
    SOC_UE_WARNING = msg_base(UE) | MSG_LOG | msg_verbosity(WARNING),

    /* ERROR */
    SOC_UE_ERROR = msg_base(UE) | MSG_LOG | msg_verbosity(ERROR),
    SOC_UE_GET_KV_NVRAM_ERROR,
    SOC_UE_SET_KV_NVRAM_ERROR,
} soc_ue_log_id_t;

#define SOC_MAX_KV_LEN  236

typedef struct {
    stack_message_header_t    header;

    uint16_t                  key;
    uint16_t                  len;
    uint8_t                   data[SOC_MAX_KV_LEN];
} soc_ue_set_kv_nvram_t;

#ifdef  DEBUG_KV_CACHE
typedef soc_ue_set_kv_nvram_t soc_ue_get_kv_record_t;
#endif

typedef struct {
    stack_message_header_t       header;
    uint16_t                     key;
    errcode_t                    error_code;
} soc_ue_get_kv_nvram_error_t;

typedef soc_ue_get_kv_nvram_error_t soc_ue_set_kv_nvram_error_t;

#endif
