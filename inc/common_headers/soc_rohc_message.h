/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef SOC_ROHC_MESSAGE_H
#define SOC_ROHC_MESSAGE_H

#include "stack_message.h"
#include "lrohc_adapter.h"
#include "l2_common.h"

#define RESERVED_BYTE_SIZE_2 2

#if !defined(ROBOT_TEST) && !defined(ST_TEST)
#define ROHC_PROFILE_P0X0002_SUPPORTED     EXT_TRUE
#define ROHC_PROFILE_P0X0003_SUPPORTED     EXT_FALSE
#define ROHC_PROFILE_P0X0004_SUPPORTED     EXT_TRUE
#define ROHC_PROFILE_P0X0006_SUPPORTED     EXT_FALSE
#define ROHC_PROFILE_P0X0102_SUPPORTED     EXT_FALSE
#define ROHC_PROFILE_P0X0103_SUPPORTED     EXT_FALSE
#define ROHC_PROFILE_P0X0104_SUPPORTED     EXT_FALSE
#else
#define ROHC_PROFILE_P0X0002_SUPPORTED     EXT_TRUE
#define ROHC_PROFILE_P0X0003_SUPPORTED     EXT_TRUE
#define ROHC_PROFILE_P0X0004_SUPPORTED     EXT_TRUE
#define ROHC_PROFILE_P0X0006_SUPPORTED     EXT_TRUE
#define ROHC_PROFILE_P0X0102_SUPPORTED     EXT_TRUE
#define ROHC_PROFILE_P0X0103_SUPPORTED     EXT_TRUE
#define ROHC_PROFILE_P0X0104_SUPPORTED     EXT_TRUE
#endif

#define ROHC_PROTECT_HLEN            10
#define ROHC_HEADER_LEN              128
#define ROHC_HEADER_PROTECT_LENGTH   10

/* nominal max size of log - memory allocated dynamically based on log size */
#define ROHC_LOG_SIZE                1500

typedef enum {
    ROHC_DBG_SHOW_BEFORE_COMP_DATA = 0,
    ROHC_DBG_SHOW_AFTER_COMP_DATA,
    ROHC_DBG_SHOW_AFTER_COMP_FULL_DATA,
    ROHC_DBG_SHOW_BEFORE_DECOMP_DATA,
    ROHC_DBG_SHOW_AFTER_DECOMP_DATA,
    ROHC_DBG_SHOW_AFTER_DECOMP_FULL_DATA,
    ROHC_DBG_BUTT
} rohc_msg_type;

typedef enum {
    ROHC_DBG_NORMAL_LOG             =  msg_base(ROHC) | MSG_LOG | msg_verbosity(NORMAL),
    ROHC_DBG_NORMAL_SHOW_STR,

    ROHC_DBG_ROHC_MSG,
    ROHC_DBG_FEEDBACK_SENT,
    ROHC_DBG_FEEDBACK_RECEIVED,

    ROHC_DBG_WARNING_LOG            =  msg_base(ROHC) | MSG_LOG | msg_verbosity(WARNING),
    ROHC_DBG_WARNING_SHOW_STR,
    ROHC_DBG_COMPRESSED_HDR_NEEDS_ALLOC,

    ROHC_DBG_ERROR_LOG              =  msg_base(ROHC) | MSG_LOG | msg_verbosity(ERROR),
    ROHC_DBG_ERROR_SHOW_STR,
    ROHC_DBG_FEEDBACK_ERROR,
    ROHC_DBG_COMPRESS_FAILED,
    ROHC_DBG_DECOMPRESS_FAILED,
    ROHC_DBG_MAX_CID_TOO_BIG,
    ROHC_DBG_PDCP_INVALID_L2_RB_ID,
    ROHC_DBG_FEEDBACK_MALLOC_ERROR,
} rohc_log_id_t;

typedef struct {
    stack_message_header_t header;
    rohc_msg_type msg_type;
    uint8_t  pseudo_eps_id;
    uint32_t data_count;
    uint16_t len;     /* Length of #data[] */
    uint8_t data[ROHC_LOG_SIZE];  /* non-security protected msg */
} rohc_dbg_rohc_msg_t;

#define DEBUG_MAX_LOG_DATA_LENGTH  20

typedef struct {
    stack_message_header_t  header;
    l2_rb_identity          rb_id;        /*!< Radio Bearer id of feedback */
    uint16_t                  length;       /*!< Length of feedback packet */
    uint8_t                   data[DEBUG_MAX_LOG_DATA_LENGTH]; /* Packet contents */
} rohc_dbg_feedback_sent_t;

typedef struct {
    stack_message_header_t  header;
    l2_rb_identity          rb_id;        /*!< Radio Bearer id of feedback */
    uint16_t                length;       /*!< Length of feedback packet */
    uint8_t                 data[DEBUG_MAX_LOG_DATA_LENGTH]; /* Packet contents */
} rohc_dbg_feedback_received_t;

typedef struct {
    stack_message_header_t  header;
    l2_rb_identity          rb_id;        /*!< Radio Bearer id of feedback */
    uint16_t                  length;       /*!< Length of feedback packet */
    uint8_t                   *data;        /*!< Pointer to data, allows EXT_NULL pointer to be seen */
} rohc_dbg_feedback_error_t;

typedef struct {
    stack_message_header_t  header;
    l2_rb_identity          rb_id;        /*!< Radio Bearer id of feedback */
} rohc_dbg_feedback_malloc_error_t;

typedef struct {
    stack_message_header_t  header;
    uint32_t                  rohc_error;
} rohc_dbg_compress_failed_t, rohc_dbg_decompress_failed_t;

typedef struct {
    stack_message_header_t  header;
    uint8_t                   max_allowed_max_cid;
    uint16_t                  requested_max_cid;
} rohc_dbg_max_cid_too_big_t;

typedef struct {
    stack_message_header_t  header;
    l2_rb_identity          rb_id;
} rohc_dbg_pdcp_invalid_l2_rb_id_t;

typedef struct {
    stack_message_header_t  header;
    uint16_t                total_len;    /*!< Length of original PDU length after Ethernet padding has been removed */
    uint16_t                orig_hdr_len; /*!< Length of original header before compression */
    uint16_t                comp_hdr_len; /*!< Length of header after compression */
    uint16_t                pdu_len;      /*!< Original PDU length */
} rohc_dbg_compressed_hdr_needs_alloc_t;

typedef struct {
    uint8_t *msg; /* Buffer for output header */
    uint16_t msg_len;  /* Original header length */
    uint16_t msg_len_max;   /* Output header length */
    uint32_t data_count;   /* Length of PDU */
    uint8_t  pseudo_eps_id;
} rohc_dbg_info;

void rohc_log_msg(rohc_msg_type msg_type, const stack_layer_t layer, const rohc_dbg_info *info);

void rohc_log_compression_failed(const stack_layer_t layer, uint32_t result);
void rohc_log_decompress_failure(const stack_layer_t layer, uint32_t result);
void rohc_log_feedback_error(const stack_layer_t layer, l2_rb_identity rb_id, uint16_t length, uint8_t *data);
void rohc_log_feedback_malloc_error(const stack_layer_t layer, l2_rb_identity rb_id);
void rohc_log_feedback_sent(const stack_layer_t layer, l2_rb_identity rb_id, uint16_t length, const uint8_t *data);
void rohc_log_feedback_received(const stack_layer_t layer, l2_rb_identity rb_id, uint16_t length, const uint8_t *data);
void rohc_log_pdcp_invalid_l2_rb_id(const stack_layer_t layer, l2_rb_identity rb_id);
void rohc_log_max_cid_too_big(const stack_layer_t layer, uint8_t max_allowed_max_cid, uint16_t requested_max_cid);
void rohc_log_compressed_hdr_needs_alloc(const stack_layer_t layer, const rohc_param *param, uint16_t sdu_len);
#endif