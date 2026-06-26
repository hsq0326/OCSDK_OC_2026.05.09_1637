/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Author:
 * Create: 2023-4-3
 */

#ifndef USIM_BASE_APDU_CMD_API_H
#define USIM_BASE_APDU_CMD_API_H

#include "usim_base_apdu_common.h"
#include "usim_interface.h"
#include "usim_messages.h"
#include "soc_radio_types.h"
#include "usim_pin_handle.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif
/************************* 宏定义 *************************************/

/* 定义卡密码长度 */
#define USIM_PINNUMBER_LEN                     (8)

/* 二进制文件池最大文件空间 */
#define USIM_MAX_FILE_SIZE             (0x2400)

/* 读取文件 */
#define USIM_READ_ALLRECORD        (0)

/* USIM模块LeValue最大值 */
#define USIM_APDU_MAX_LE_VALUE     (0xFF)

/* EF under MF */
#define USIM_MF_STR                         "3F00"

#define USIM_MF_ID_VALUE                         (0x3F00)
#define USIM_DIR_ID_VALUE                        (0x2F00)
#define USIM_ICCID_ID_VALUE                      (0x2FE2)
#define USIM_PL_ID_VALUE                         (0x2F05)
#define USIM_ARR_ID_VALUE                        (0x2F06)
#define USIM_UMPC_ID_VALUE                       (0x2F08)
#define USIM_USIM_ID_VALUE                       (0x7FFF)
#define USIM_USIM_EFLI_ID_VALUE                  (0x6F05)
#define USIM_USIM_EFARR_ID_VALUE                 (0x6F06)
#define USIM_USIM_EFIMSI_ID_VALUE                (0x6F07)
#define USIM_USIM_EFHPPLMN_ID_VALUE              (0x6F31)
#define USIM_USIM_EFUST_ID_VALUE                 (0x6F38)
#define USIM_USIM_EFSMS_ID_VALUE                 (0x6F3C)
#define USIM_USIM_EFMSISDN_ID_VALUE              (0x6F40)
#define USIM_USIM_EFSMSP_ID_VALUE                (0x6F42)
#define USIM_USIM_EFSMSS_ID_VALUE                (0x6F43)
#define USIM_USIM_EFEST_ID_VALUE                 (0x6F56)
#define USIM_USIM_EFACL_ID_VALUE                 (0x6F57)
#define USIM_USIM_EFPLMNWACT_ID_VALUE            (0x6F60)
#define USIM_USIM_EFOPLMNWACT_ID_VALUE           (0x6F61)
#define USIM_USIM_EFHPLMNWACT_ID_VALUE           (0x6F62)
#define USIM_USIM_EFPSLOCI_ID_VALUE              (0x6F73)
#define USIM_USIM_EFACC_ID_VALUE                 (0x6F78)
#define USIM_USIM_EFFPLMN_ID_VALUE               (0x6F7B)
#define USIM_USIM_EFLOCI_ID_VALUE                (0x6F7E)
#define USIM_USIM_EFAD_ID_VALUE                  (0x6FAD)
#define USIM_USIM_EFEHPLMN_ID_VALUE              (0x6FD9)
#define USIM_USIM_EFLRPLMNSI_ID_VALUE            (0x6FDC)
#define USIM_USIM_EFEPSLOCI_ID_VALUE             (0x6FE3)
#define USIM_USIM_EFEPSNSC_ID_VALUE              (0x6FE4)
#define USIM_USIM_EFNASCONFIG_ID_VALUE           (0x6FE8)
#define USIM_USIM_EARFCNLIST_ID_VALUE            (0x6FFD)
#define USIM_USIM_PSDO_ID_VALUE                  (0x6FF9)
#define USIM_USIM_EFIMPI_ID_VALUE                (0x6F02) // 新增
#define USIM_USIM_EFDOMAIN_ID_VALUE              (0x6F03) // 新增
#define USIM_USIM_EFIMPU_ID_VALUE                (0x6F04) // 新增
#define USIM_USIM_EFECC_ID_VALUE                 (0x6FB7) // 新增


// SUSPEND UICC SEND DATA 和 RSP DATA 长度 单位：BYTE
#define USIM_SUSPEND_UICC_LC_LEN            (0x0A)
#define USIM_SUSPEND_UICC_LE_LEN            (0x04)
#define USIM_RESUME_UICC_LE_LEN             (0x08)

/*
 * Card Application Toolkit (CAT) and
 * USIM Application Toolkit (USAT) type definitions
 */
#define MAX_TERMINAL_PROFILE_BYTES  36
/* Terminal Profile array offsets */
#define USAT_TP_BYTE_DOWNLOAD       0
#define USAT_TP_BYTE_OTHER          1
#define USAT_TP_BYTE_PRO_UICC1      2
#define USAT_TP_BYTE_PRO_UICC2      3
#define USAT_TP_BYTE_EVENT          4
#define USAT_TP_BYTE_EVENT_EXT1     5
#define USAT_TP_BYTE_PRO_UICC3      7
#define USAT_TP_BYTE_PRO_UICC4      8
#define USAT_TP_BYTE_BIP1           11
#define USAT_TP_BYTE_BIP2           12
#define USAT_TP_BYTE_SCRN_HGHT      13
#define USAT_TP_BYTE_BIP3           16
#define USAT_TP_BYTE_PRO_UICC5      17
#define USAT_TP_BYTE_PRO_UICC6      22
#define USAT_TP_BYTE_EVENT_EXT2     24
#define USAT_TP_BYTE_PRO_UICC7      29
#define USAT_TP_BYTE_PRO_UICC8      31
#define USAT_TP_BYTE_PRO_UICC9      33
#define USAT_TP_BYTE_PRO_UICC10     34
#define USAT_TP_BYTE_PRO_UICC11     35

#define USIM_PROFILE_DEFAULT            {0x33, 0x01, 0xE8, 0x42, 0x11, 0x90, 0x00, 0x07, 0x80, 0x00, \
                                         0x00, 0x00, 0x00, 0x60, 0x00, 0x00, 0x00, 0xC0, 0x00, 0x00, \
                                         0x00, 0x00, 0x40, 0x00, 0x40, 0x00, 0x00, 0x00, 0x00, 0x08, \
                                         0x00, 0x80, 0x00, 0x10, 0x00, 0x00}

/* 鉴权模式定义，对应APDU中的P2参数 */
#define USIM_USIM_3G_AUTH_MODE             (0x81)

/* 鉴权数据中使用的TAG标示 */
#define USIM_AUTH_SUCCESS_TAG              (0xDB)
#define USIM_AUTH_SYNC_FAIL_TAG            (0xDC)

/* Authentication types */
#define USIM_RES_MIN_LENGTH_IN_BYTES 4
#define USIM_RES_MAX_LENGTH_IN_BYTES 16

#define USIM_SUSPEND_RSP_TIME_DATA_LEN      2

#define USIM_SUSPEND_RSP_DATA_LEN           10

/************************* 枚举定义 *************************************/

typedef enum {
    /* EF under MF */
    USIM_MF_ID                         = 0,
    USIM_DIR_ID,
    USIM_ICCID_ID,
    USIM_PL_ID,
    USIM_ARR_ID,
    USIM_UMPC_ID,
    USIM_USIM_ID,
    USIM_USIM_EFLI_ID,
    USIM_USIM_EFARR_ID,
    USIM_USIM_EFIMSI_ID,
    USIM_USIM_EFHPPLMN_ID,
    USIM_USIM_EFUST_ID,
    USIM_USIM_EFSMS_ID,     // 新增
    USIM_USIM_EFMSISDN_ID,  // 新增
    USIM_USIM_EFSMSP_ID,
    USIM_USIM_EFSMSS_ID,
    USIM_USIM_EFEST_ID,
    USIM_USIM_EFACL_ID,
    USIM_USIM_EFPLMNWACT_ID,
    USIM_USIM_EFOPLMNWACT_ID,
    USIM_USIM_EFHPLMNWACT_ID, // 新增
    USIM_USIM_EFPSLOCI_ID,
    USIM_USIM_EFACC_ID,
    USIM_USIM_EFFPLMN_ID,
    USIM_USIM_EFLOCI_ID,
    USIM_USIM_EFAD_ID,
    USIM_USIM_EFEHPLMN_ID,
    USIM_USIM_EFLRPLMNSI_ID,
    USIM_USIM_EFEPSLOCI_ID,
    USIM_USIM_EFEPSNSC_ID,
    USIM_USIM_EFNASCONFIG_ID,
    USIM_USIM_EFEARFCNLIST_ID,
    USIM_USIM_EFPSDO_ID,
    USIM_USIM_EFIMPI_ID, // 新增
    USIM_USIM_EFDOMAIN_ID, // 新增
    USIM_USIM_EFIMPU_ID, // 新增
    USIM_USIM_EFECC_ID, // 新增
    USIM_DEF_FILEID_BUTT
} usim_file_id_enum;


typedef enum {
    USIM_RECORD_NEXT                 = 0x02,
    USIM_RECORD_PREVIOUS             = 0x03,
    USIM_RECORD_ABSOLTE              = 0x04,
    USIM_RECORD_P2_BUTT
} usim_record_p2para_enum;

/* MANAGE CHANNEL 命令枚举 即下发数据单元的p1参数，参见协议102.221第11.1.17 */
typedef enum {
    USIM_OPEN_CHANNEL         = 0x00,
    USIM_CLOSE_CHANNEL        = 0x80,
    USIM_MANAGE_CHANNEL_BUTT
} usim_manage_channel_enum;

typedef enum {
    USIM_MANAGECH_ASSIGNED_CARD      = 0x00,
    USIM_MANAGECH_CH1                = 0x01,
    USIM_MANAGECH_CH2                = 0x02,
    USIM_MANAGECH_CH3                = 0x03,
    USIM_MANAGECH_CH4                = 0x04,
    USIM_MANAGECH_P2_BUTT
} usim_manage_ch_p2para_enum;

typedef enum {
    USIM_SUSPEND_P1         = 0x00,
    USIM_RESUME_P1          = 0x01,
    USIM_SUSPEND_UICC_BUTT
} usim_suspend_uicc_enum;

/* STATUS命令枚举 即下发数据单元的p1参数，参见协议102.221第11.1.2 */
typedef enum {
    USIM_STATUS_NO_INDICATION        = 0x00, /* No indication */
    USIM_STATUS_CURAPP_INITIALIZED   = 0x01, /* Current application is initialized in the terminal */
    USIM_STATUS_TERMINATION_CURAPP   = 0x02, /* the terminal will initiate the termination of the current application */
    USIM_STATUS_P1_PARA_BUTT
} usim_status_p1_para;

/* STATUS命令枚举 即下发数据单元的p2参数，参见协议102.221第11.1.2 */
typedef enum {
    USIM_STATUS_FCP_RETURNED       = 0x00,  /* response paremeters and data identical to the response
                                               paremeters and data of the select command */
    USIM_STATUS_DF_NAME_RETURNED   = 0x01,  /* the DF name TLV-object of the currently selected
                                               application is returned */
    USIM_STATUS_NO_DATA_RETURNED   = 0x0C,  /* No data returned */
    USIM_STATUS_P2_PARA_BUTT
} usim_status_p2para;

/************************* 结构体定义 *************************************/
typedef struct {
    uint16_t                          file_id;
    usim_access_rule                    file_read_conditions; // 读权限
    usim_access_rule                    file_update_conditions; // 写权限
} usim_fileid_path_table_stru;

typedef struct {
    uint8_t                          record_num; // 默认填1 读取一个记录 为0表示一次读取全部记录
    usim_file_id_enum                   def_file_id;
} usim_get_comm_file_stru;

typedef struct {
    uint16_t                      ef_len; // 线性、循环文件下表示 每个记录的长度，透明文件下就是文件长度和data_len一样
    uint8_t                       record_num; // 线性或循环文件下有效
    bool                          inquire_sms_capacity;
    uint16_t                      data_len; // 文件的总长 当读取的的recordnum是USIM_READ_ALLRECORD时 表示文件总长 否则为每个记录的长度
    uint8_t                      *ef_data;
} usim_get_cnf_info_stru;

typedef void (*usim_inquire_sms_capacity_func)(uint8_t index, uint8_t efsms_stat);

/************************* 函数API声明 *************************************/
extern usim_inquire_sms_capacity_func g_inquire_sms_cap_func;

usim_sw_and_ret_check_enum usim_send_status_apdu(uint8_t p1, uint8_t p2, uint8_t le_value,
    usim_apdu_rsp_stru *rsp_data); // status cmd
usim_sw_and_ret_check_enum usim_get_file_from_card(usim_get_comm_file_stru *file_info,
    usim_get_cnf_info_stru *cnf_info); // read cmd
usim_sw_and_ret_check_enum usim_set_file_comm_handle(const stk_u8_lvdata_stru *data, uint16_t ef_id,
    uint8_t record_num);
// verify enable disable pin cmd
usim_sw_and_ret_check_enum usim_send_verify_pin_apdu(uint8_t channel, uint8_t cmd_type, uint8_t pin_type,
    const uint8_t *pin_data, usim_apdu_rsp_stru *apdu_rsp_data);
usim_sw_and_ret_check_enum usim_send_change_pin_apdu(uint8_t channel, uint8_t pin_type, const uint8_t *old_pin_data,
    const uint8_t *new_pin_data, usim_apdu_rsp_stru *apdu_rsp_data);
usim_sw_and_ret_check_enum usim_send_unblock_pin_apdu(uint8_t channel, uint8_t pin_type, const uint8_t *puk_data,
    const uint8_t *new_pin_data, usim_apdu_rsp_stru *apdu_rsp_data);
usim_sw_and_ret_check_enum usim_send_terminal_profile_download_apdu(uint8_t len, uint8_t *data); // terminal profile cmd
usim_sw_and_ret_check_enum usim_send_close_channel_apdu(uint8_t p2); // close channel cmd
usim_sw_and_ret_check_enum usim_send_open_channel_apdu(uint8_t *channel_id); // open channel cmd
usim_sw_and_ret_check_enum usim_send_fetch_apdu(uint8_t le_value, usim_apdu_rsp_stru *apdu_rsp_data); // fetch cmd
usim_sw_and_ret_check_enum usim_send_envelope_apdu(uint8_t data_len, uint8_t *data,
    usim_apdu_rsp_stru *apdu_rsp_data); // envelope cmd
usim_sw_and_ret_check_enum usim_send_terminal_response_apdu(uint8_t data_len, uint8_t *data); // terminal response cmd
usim_sw_and_ret_check_enum usim_select_aid_file(uint8_t channel, uint8_t p2, usim_aid_info_stru *aid_info,
    usim_apdu_rsp_stru *apdu_rsp_data);
usim_sw_and_ret_check_enum usim_auth_send(const usim_u8_auth_data_stru *rand_data, const usim_u8_auth_data_stru *autn,
    usim_apdu_rsp_stru *apdu_rsp_data); // 组装发送auth命令
// 根据aid选中文件 得到df fcp 主要是保存当前应用的pin码信息
usim_sw_and_ret_check_enum usim_select_file_by_aid(usim_curfile_info_st *cur_file_info);
bool usim_is_update_cmd(uint8_t cla, uint8_t ins);
usim_sw_and_ret_check_enum usim_restricted_access_cmd(soc_crsm_command *cmd, uint8_t *rsp, uint16_t *rsp_len);
void usim_send_proact_info_ntf(uint8_t type, uint16_t len, const uint8_t *data);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif /* end of UsimmAPDU.h */
