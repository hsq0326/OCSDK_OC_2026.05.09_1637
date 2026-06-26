/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef INCLUDE_L2_COMMON_MESSAGES_H
#define INCLUDE_L2_COMMON_MESSAGES_H

#include "rlc_common_messages.h"
#include "mac_common_messages.h"

/**
 *  Structure to encapsulate the L2_DL_CONFIG_REQ primitive.
 *  This message shall be used by L3 for (re)-configuring L2 sub-layers.
 */
typedef struct {
    stack_message_header_t  header;
    rlc_config_req_t        rlc_cfg;
    mac_config_req_t        mac_cfg;

    bool                    rlc_cfg_present;
    bool                    mac_cfg_present;
    bool                    special_sm;
} l2_config_req_t;

typedef struct {
    stack_message_header_t header;
    bool rlc_rel;   /*!< Flag indicating whether RLC release is required or not in this combined message. */
    bool mac_rel;   /*!< Flag indicating whether MAC release is required or not in this combined message. */
    uint16_t  bearers;  /*!< Bitmap indicating the bearers to be released. BIT0 -> SRB0, BIT1 -> SRB1BIS and so on. */
} l2_release_req_t;

typedef struct {
    stack_message_header_t header;
    bool rlc_rel;   /*!< Flag indicating whether RLC deactivate is required or not in this combined message. */
    bool mac_rel;   /*!< Flag indicating whether MAC deactivate is required or not in this combined message. */
} l2_common_deactivate_req_t;

#endif
