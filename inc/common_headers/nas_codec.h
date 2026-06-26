/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef PROTOCOL_LTE_NAS_COMM_PUBLIC_NAS_CODEC_H
#define PROTOCOL_LTE_NAS_COMM_PUBLIC_NAS_CODEC_H

#include "common_types.h"

typedef enum {
    DECODE_OK = 0,
    DECODE_IGNORE_IEI,
    DECODE_LACK_OF_MEMORY,
    DECODE_INVALID_MSG_HEAD,
    DECODE_SEMANTICALLY_INCORRECT,
    DECODE_INVALID_MANDATORY         = EMM_CAUSE_INVALID_MANDATORY_INFORMATION,
    DECODE_MESSAGE_TYPE_NON_EXIST    = EMM_CAUSE_MSG_TYPE_NON_EXISTENT_OR_NOT_IMPLEMENTED,
    DECODE_IE_TYPE_NON_EXISTENT      = EMM_CAUSE_IE_TYPE_NON_EXISTENT_OR_NOT_IMPLEMENTED,
    DECODE_PROTOCOL_ERR              = EMM_CAUSE_PROTOCOL_ERROR_UNSPECIFIED,
}nas_decode_result;

#define NAS_MANDATORY_IEI  0x00
#define NAS_INVALID_IEI_LEN  0xffff

#define NAS_MSG_IEI_V_LEN                 0
#define NAS_MSG_IEI_LV_LEN                1
#define NAS_MSG_IEI_LV_E_LEN              2
#define NAS_MSG_IEI_TV_LEN                1
#define NAS_MSG_IEI_TLV_LEN               2
#define NAS_MSG_IEI_TLV_E_LEN             3

#define NAS_ESM_CAUSE_IE_LEN            2
#define NAS_ENCODE_OPTIONAL_IE_NUM_MAX        12
#define NAS_MANDATORY_TYPE6_IE_LEN_POS    1
#define NAS_TYPE6_IE_LEN_LOW_POS          2
#define NAS_TYPE6_IE_LEN_HIGH_POS         1
#define NAS_TYPE4_IE_LEN_POS              1

#define NAS_TYPE_4_IEI_COMPREHENSION_REQUIRED_MASK    0xF0 /* bit 8, 7, 6, 5  must be 0 for comp req */
#define NAS_TYPE_4_IEI_COMPREHENSION_REQUIRED_VALUE   0    /* MSB nibble should be 0  */

/* bit 8 should be 0, Bit  7, 6, 5, 3  must be 1 for comp req */
#define NAS_TYPE_6_IEI_COMPREHENSION_REQUIRED_MASK    0xFC
#define NAS_TYPE_6_IEI_COMPREHENSION_REQUIRED_VALUE   0x7C
typedef struct {
    uint8_t num;
    uint8_t iei[NAS_ENCODE_OPTIONAL_IE_NUM_MAX];
} nas_tx_optional_ie_list;

typedef struct {
    uint8_t     iei;
    uint16_t    ie_len;
} nas_type_3_ie_len_stru;

typedef nas_decode_result (*nas_decode_ie_fun) (uint32_t msg_len, const uint8_t *msg, uint8_t *msg_ie);

typedef struct {
    uint8_t             iei;
    bool                mandatory;
    uint8_t             format_len;
    uint8_t             min_len;
    uint16_t            max_len;
    uint16_t            offset;
    nas_decode_ie_fun   decode_fun;
} nas_decode_msg_ie_t;

typedef struct {
    nas_msg_type      msg_type;
    uint8_t           table_size;
    const nas_decode_msg_ie_t   *decode_msg_ie;
}nas_codec_table_t;

typedef struct {
    nas_msg_type        msg_type;
    uint8_t             codec_table_size;
    uint8_t             type3_table_size;
    const nas_codec_table_t   *codec_table;
    const nas_type_3_ie_len_stru  *type3_table;
    nas_data_pdu        data_pdu;
}nas_codec_entry;

uint32_t nas_decode_nw_msg(uint8_t *decode_buffer, nas_codec_entry *codec_entry);
#endif
