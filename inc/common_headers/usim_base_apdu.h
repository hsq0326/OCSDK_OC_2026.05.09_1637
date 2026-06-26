/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Author:
 * Create: 2023-3-1
 */

#ifndef USIM_BASE_APDU_H
#define USIM_BASE_APDU_H

#include <stdint.h>
#include "usim_stk_comm_type.h"
#include "soc_radio_types.h"
#include "uicc.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

#define USIM_APDU_3GPP_CLA         (0x80)

#define USIM_APDU_SUPPORT_MAX_RSP_LEN          (256)
#define USIM_APDU_SUPPORT_MAX_DATA_LEN         (255)
#define USIM_APDU_SW_LEN                       (2)
#define USIM_APDU_HEAD_LEN                     (5)
#define USIM_APDU_MIN_LEN                      (4) /* 最短命令长度为case1 4 byte */

/* APDU数据CLA的定义 */
#define USIM_USIM_CLA                          (0x00)
#define USIM_SIM_CLA                           (0xA0)
#define USIM_CAT_CLA                           (0X80)

/* APDU HEAD定义 */
#define CLA                                     (0)
#define INS                                     (1)
#define USIM_P1                                 (2)
#define USIM_P2                                 (3)
#define USIM_P3                                 (4)

/* INS字节定义 */
#define CMD_INS_END                             (0x00)
#define CMD_INS_ANY                             (0xFF)
#define CMD_INS_DEACTIVATE_FILE                 (0x04)
#define CMD_INS_TERMINAL_PROFILE                (0x10)
#define CMD_INS_FETCH                           (0x12)
#define CMD_INS_TERMINAL_RESPONSE               (0x14)
#define CMD_INS_VERIFY                          (0x20)
#define CMD_INS_CHANGE_PIN                      (0x24)
#define CMD_INS_DISABLE_PIN                     (0x26)
#define CMD_INS_ENABLE_PIN                      (0x28)
#define CMD_INS_UNBLOCK_PIN                     (0x2C)
#define CMD_INS_INCREASE                        (0x32)
#define CMD_INS_ACTIVATE_FILE                   (0x44)
#define CMD_INS_MANAGE_CHANNEL                  (0x70)
#define CMD_INS_MANAGE_SECURE_CHANNEL           (0x72)
#define CMD_INS_TRANSACT_DATA                   (0x75)
#define CMD_INS_SUSPEND_UICC                    (0x76)
#define CMD_INS_GET_CHALLENGE                   (0x84)
#define CMD_INS_AUTHENTICATE                    (0x88)
#define CMD_INS_SEARCH_RECORD                   (0xA2)
#define CMD_INS_SELECT                          (0xA4)
#define CMD_INS_READ_BINARY                     (0xB0)
#define CMD_INS_READ_RECORD                     (0xB2)
#define CMD_INS_UPDATE_BINARY                   (0xD6)
#define CMD_INS_UPDATE_RECORD                   (0xDC)
#define CMD_INS_GET_RESPONSE                    (0xC0)
#define CMD_INS_ENVELOPE                        (0xC2)
#define CMD_INS_RETRIEVE_DATA                   (0xCB)
#define CMD_INS_SET_DATA                        (0xDB)
#define CMD_INS_TERMINAL_CAPABILITY             (0xAA)
#define CMD_INS_STATUS                          (0xF2)
#define CMD_INS_SLEEP                           (0xFA)

typedef enum {
    /* UICC STATUS BYTE的映射（在驱动返回成功时才有效） */
    USIM_SW_OK                 = 0,   /* 命令执行正常 */
    USIM_SW_ERR,                      /* 命令执行错误 */
    USIM_SW_OK_WITH_RESOPNSE,         /* 命令执行正常，有数据返回 */
    USIM_SW_CARD_BUSY,                /* 当前卡忙 */
    USIM_SW_AUTN_ERROR,               /* 鉴权错误 */
    USIM_SW_NOFILE_FOUND,             /* 文件找不到 */
    USIM_SW_PIN_BLOCK,                /* 密码被锁 */
    USIM_SW_SECURITY_NOT_SATISFIED,   /* 不满足安全条件 */
    USIM_SW_CONDITIONS_NOT_SATISFIED, /* 文件条件不满足 */
    USIM_SW_LEN_ERROR,                /* 长度错误 */
    USIM_SW_CMD_REMAINTIME,           /* 当前命令的剩余次数 */
    USIM_SW_OK_WITH_SAT,              /* 命令执行正常，有SAT数据返回 */
    USIM_SW_OK_WITH_EXTRA_INFO,       /* 命令执行正常，并携带额外信息 */
    USIM_SW_WARNING,                  /* 13 命令执行告警, 需要获取信息 */

    /* 驱动返回值的映射 */
    USIM_NOT_PRESENT,               /* 14 */
    USIM_NOT_SUPPORTED,
    USIM_UNRECOVERABLE_ERROR,
    USIM_NOT_INITIALISED,
    USIM_NOT_ACTIVATED,
    USIM_ACTIVATION_IN_PROGRESS,
    USIM_COMMAND_IN_PROGRESS,
    USIM_COMMAND_ERROR,
    USIM_UICC_RESPONSE_ERROR,
    USIM_UICC_RESPONSE_ERROR1,
    USIM_UICC_RESPONSE_ERROR2,
    USIM_UICC_PARAM_INVALID,
    USIM_ERR,               /* 未知卡错误 */

    /* 其他错误码 */
    USIM_DECODE_ERR,         /* 卡解码错误 */
    USIM_FILE_PATH_ERR,      /* 卡文件路径错误 */
    USIM_SW_OUTOF_RANGE,    /* 越界 */
    USIM_SIM_LOCK,              /* USIM lock功能 sim卡锁mode */
    USIM_SIM_LOCK_CONFIG_FAILED, /* USIM lock功能配置失败 */
    USIM_PIN_STATUS_DISABLED,
    USIM_PIN_STATUS_ALREADY_ENABLED,
    USIM_PIN_CODE_WRONG,
    USIM_PUK_CODE_WRONG,
    USIM_PUK_NEEDED,
    USIM_CARD_PUK_BLOCKED,
    USIM_INCORRECT_SELECTION,
    USIM_SVR_NOT_SUPPORT,
    USIM_UICC_CHANGE,
    USIM_AT_SEND_ERR,
    USIM_BUTT
} usim_sw_and_ret_check_enum;

typedef enum {
    USIM_CMD_CASE1             = 1,
    USIM_CMD_CASE2             = 2,
    USIM_CMD_CASE3             = 3,
    USIM_CMD_CASE4             = 4,
    USIM_CMD_CASE_BUTT
} usim_case_type_enum;

typedef struct {
    uint8_t                 sw1;
    uint8_t                 sw2;
    usim_sw_and_ret_check_enum   usim_sw_check;
} usim_sw_check_st;

typedef struct {
    uicc_return_code          uicc_ret_code;
    usim_sw_and_ret_check_enum   usim_ret_check;
} usim_ret_check_st;

typedef struct {
    uint8_t                   channel;
    uint8_t                   ins;
    uint8_t                   p1;
    uint8_t                   p2;
    uint8_t                   le_value; /* case2 case4 有效 */
    usim_case_type_enum          case_type;
} usim_apdu_head_stru;

typedef struct {
    uint8_t                   sw1;
    uint8_t                   sw2;
    uint16_t                  rsp_len; /* usRspLen长度 默认约束是不包括SW1+SW2的 即MinLen = 0 byte */
    uint8_t                  *rsp; /* 小型化复用g_usimApdu.aucRecvBuf内存 */
} usim_apdu_rsp_stru;

typedef struct {
    uint32_t                  le_value;                          /* 期望的接收数据长度 */
    uint32_t                  lc_value;                          /* 发送数据长度 */
    uint8_t                   apdu_head[USIM_APDU_HEAD_LEN];         /* 命令的APDU */
    uint8_t                   send_buff[USIM_APDU_HEAD_LEN + USIM_APDU_SUPPORT_MAX_RSP_LEN];      /* 发送数据内容 */
    uint8_t                   sw1;                              /* 命令结束后的SW1 */
    uint8_t                   sw2;                              /* 命令结束后的SW2 */
    uint16_t                  recv_buff_len;                    /* R-APDU长度 只包括：DATA 不包括 SW1 + SW2 即MINlen = 0 */
                                       /* 接收的R-APDU响应，包括：DATA + SW1 + SW2 */
    uint8_t                   recv_buff[USIM_APDU_SUPPORT_MAX_RSP_LEN + USIM_APDU_SW_LEN];
    usim_case_type_enum          case_type;                         /* 发送C-APDU使用CASE类型 */
} usim_apdu_st;

typedef uicc_return_code (*pf_apdu_func)(usim_apdu_st *apdu_info);

typedef struct {
    uint8_t                         ins;
    uint8_t                         cla_bit;
    pf_apdu_func                    proc_fun;
} usim_apdu_func_list;
extern uicc_return_code usim_uicc_deactivate(void);
extern uicc_return_code usim_uicc_activate(void);
usim_sw_and_ret_check_enum usim_translate_ret_from_driver_to_usim(uicc_return_code driver_ret);
usim_sw_and_ret_check_enum usim_send_apdu_handle(const usim_apdu_head_stru *apdu_head,
    const stk_u8_lvdata_stru *apdu_data, usim_apdu_rsp_stru *rsp_data);
usim_sw_and_ret_check_enum usim_generic_uicc_logical_channel_access(const uint8_t *cmd, uint16_t cmd_len,
    uint8_t *rsp, uint16_t *rsp_len);
usim_sw_and_ret_check_enum usim_basic_handle_for_crsm_cmd(soc_crsm_command *cmd, uint8_t *rsp, uint16_t *rsp_len);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif


#endif