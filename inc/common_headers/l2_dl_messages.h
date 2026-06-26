/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef INCLUDE_L2_DL_MESSAGES_H
#define INCLUDE_L2_DL_MESSAGES_H

#include "soc_ue_etypes.h"
#include "stack_message.h"
#include "rlc_dl_messages.h"
#include "mac_dl_messages.h"
#include "l2_common_messages.h"

/* Enum defining all INTER-THREAD (signalling) primitives exported by the L2_DL interface. */
typedef enum {
    L2_DL_CONFIG_REQ = msg_base(L2_DL)  | msg_verbosity(NORMAL),
    L2_DL_CONFIG_CNF,
    L2_DL_RELEASE_REQ,
    L2_DL_RELEASE_CNF,
    L2_DL_ACTIVATE_REQ,
    L2_DL_ACTIVATE_CNF,
    L2_DL_DEACTIVATE_REQ,
    L2_DL_DEACTIVATE_CNF,
}
l2_dl_message_id_t;

typedef enum {
    /* ERROR */
    L2_DL_INVALID_MSG = msg_base(L2_DL) | MSG_LOG | msg_verbosity(ERROR),
} l2_dl_log_id_t;

/**
*  Structure to encapsulate the L2_DL_CONFIG_REQ primitive.
*  This message shall be used by L3 for (re)-configuring L2 sub-layers.
*/
typedef l2_config_req_t l2_dl_config_req_t;

/**
 *  Structure to encapsulate the L2_DL_CONFIG_CNF primitive.
 */
typedef struct {
    stack_message_header_t  header;
    bool                    success;
} l2_dl_config_cnf_t;

typedef l2_release_req_t l2_dl_release_req_t;

typedef struct {
    stack_message_header_t header;
} l2_dl_release_cnf_t;

typedef struct {
    stack_message_header_t header;
    uint32_t               msg_id;
} l2_dl_invalid_msg_t;

typedef l2_common_deactivate_req_t l2_dl_deactivate_req_t;
typedef stack_empty_message_t l2_dl_deactivate_cnf_t;

typedef stack_empty_message_t l2_dl_activate_req_t;
typedef stack_empty_message_t l2_dl_activate_cnf_t;

#endif
