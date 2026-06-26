/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef INCLUDE_L2_UL_MESSAGES_H
#define INCLUDE_L2_UL_MESSAGES_H

#include "l2_common_messages.h"

/* Enum defining all INTER-THREAD (signalling) primitives exported by the L2_UL interface. */
typedef enum {
    L2_UL_CONFIG_REQ = msg_base(L2_UL)  | msg_verbosity(NORMAL),
    L2_UL_CONFIG_CNF,
    L2_UL_RELEASE_REQ,
    L2_UL_RELEASE_CNF,
    L2_UL_ACTIVATE_REQ,
    L2_UL_ACTIVATE_CNF,
    L2_UL_DEACTIVATE_REQ,
    L2_UL_DEACTIVATE_CNF,
} l2_ul_message_id_t;

typedef enum {
    /* ERROR */
    L2_UL_INVALID_MSG = msg_base(L2_UL) | MSG_LOG | msg_verbosity(ERROR),
} L2_ul_log_id_t;

/**
 *  Structure to encapsulate the L2_UL_CONFIG_REQ primitive.
 *  This message shall be used by L3 for (re)-configuring L2 sub-layers.
 */
typedef l2_config_req_t l2_ul_config_req_t;

/**
 *  Structure to encapsulate the L2_UL_CONFIG_cnf primitive.
 */
typedef struct {
    stack_message_header_t  header;
    bool                    success;
} l2_ul_config_cnf_t;

/**
 * This message shall be used by L3 for releasing L2 sub-layer configuration.
 * This is a combined message to release configuration for all the sub-layers.
 */
typedef l2_release_req_t l2_ul_release_req_t;

typedef struct {
    stack_message_header_t header;
} l2_ul_release_cnf_t;

typedef struct {
    stack_message_header_t header;
    uint32_t               msg_id;
} l2_ul_invalid_msg_t;

typedef l2_common_deactivate_req_t l2_ul_deactivate_req_t;
typedef stack_empty_message_t l2_ul_deactivate_cnf_t;

typedef stack_empty_message_t l2_ul_activate_req_t;
typedef stack_empty_message_t l2_ul_activate_cnf_t;


#endif
