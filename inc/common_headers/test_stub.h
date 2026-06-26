/*
 * Copyright (c) CompanyNameMagicTag
 * Copyright (c) CompanyNameMagicTag
 * Description: Stub Test Code Declaration.
 */

#ifndef TEST_STUB_H
#define TEST_STUB_H

#ifdef TEST_VERITY_STUB
#include <stdlib.h>
#include "soc_types.h"
#include "ctype.h"
#include "soc_ret.h"
#include "at_cmd_stub_test.h"

#define NAS_INFO_STRING_MAX        200
#define RRC_REJ_NAS_UL             0
#define CHG_RLC_DL_LAYER           1
#define ELEMENT_NUM_STUB           3    /* 用于计算数组元素个数 */
#define ROHC_PACKET_EX1_STUB       1
#define ROHC_PACKET_EX2_STUB       2

#define DROP_RRC_DL_LAYER          0
#define DROP_NAS_DL_LAYER          2
#define DROP_NAS_UL_LAYER          3
#define DROP_NAS_UL_UP_LAYER       4

#define CFUN_STATE_STUB            1
#define CFUN_STATE_AUTH_STUB       2
#define CFUN_STATE_NSLPI_STUB      3

#define CHG_RRC_DL_LAYER           1
#define CHG_NAS_DL_LAYER           2
#define CHG_PAGING_LAYER           4
#define CHG_EMM_ESM_LAYER          5

#define ADD_NAS_DL_LAYER           2
#define DELAY_RRC_LAYER_STUB       1
#define DELAY_SIB1_MSG_STUB        70
#define DELAY_CELL_SELECT_STUB     19

#define CRC_MIB_STUB               0
#define CRC_SIB1_STUB              1
#define CRC_SIB14_STUB             2


typedef struct {
    bool sw; /* 桩开关 */
    uint16_t msg_layer; /* 消息层 */
    uint32_t msg_id; /* 消息id */
    uint32_t delay_time; /* delay时长 */
} delay_msg_stub_t;

extern delay_msg_stub_t delay_msg_stub_test;

typedef struct {
    bool sw;
    uint16_t ext; /* ext类型 */
} rohc_stub_t;

extern rohc_stub_t rohc_stub_test;

typedef struct {
    bool sw;
    uint16_t layer;
    uint16_t sn; /* sn号 */
} rlc_sn_stub_t;

extern rlc_sn_stub_t rlc_sn_stub_test;

typedef struct {
    bool sw;
    uint16_t state; /* 完保是否失败 */
} cp_up_stub_t;

extern cp_up_stub_t cp_up_stub_test;

typedef struct {
    bool sw;
    uint16_t stub_point; /* crc打桩点 */
} crc_stub_t;

extern crc_stub_t crc_stub_test;

typedef struct {
    bool sw;
    uint16_t plmn; /* plmn类型 */
} plmn_stub_t;

extern plmn_stub_t plmn_stub_test;

typedef struct {
    bool sw;
} mask_stub_t;

extern mask_stub_t mask_stub_test;

typedef struct {
    bool sw;
    uint16_t layer;
    uint32_t msg_id; /* 拒绝的消息id */
} rej_msg_stub_t;

extern rej_msg_stub_t msg_rej_stub_test;

typedef struct {
    bool sw;
    uint16_t layer;
    uint32_t msg_id; /* 丢弃的消息id */
} drop_msg_stub_t;

extern drop_msg_stub_t drop_msg_stub_test;

typedef struct {
    bool sw;
    uint16_t layer;
    uint32_t old_id; /* 被替换消息id */
    uint32_t new_id; /* 替换的消息id */
    char bit_stream[500]; /* 新增消息的码流 */
} chg_msg_stub_t;
extern chg_msg_stub_t chg_msg_stub_test;

typedef struct {
    bool sw;
    uint16_t layer;
    uint32_t msg_id; /* 在哪个消息id后新增消息 */
    uint32_t new_id; /* 新增的消息 */
    char bit_stream[500];
} add_msg_stub_t;

extern add_msg_stub_t add_msg_stub_test;

typedef struct {
    bool sw;
    uint16_t state; /* plmn类型 */
} cfun_stub_t;
extern cfun_stub_t cfun_stub_test;

#endif
#endif
