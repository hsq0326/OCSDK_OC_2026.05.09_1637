/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Author:
 * Create: 2023-3-1
 */

#ifndef USIM_BASE_APDU_COMMON_H
#define USIM_BASE_APDU_COMMON_H

#include <stdint.h>
#include <stdbool.h>
#include "lte_timer.h"
#include "usim_interface.h"
#include "usim_base_apdu.h"
#include "sms_messages.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

/************************* 宏定义 *************************************/

#define USIM_RESUME_TOKEN_LEN           8

#define USIM_AID_LEN_MAX               (16)

#define USIM_PATHSTR_MAX_LEN           (12) // 文件路径最大长度，以字符个数为单位：最长路径为:3F007FFF6Fxx 12个
#define USIM_MAX_PATH_LEN_U8_NUM       (USIM_PATHSTR_MAX_LEN / 2) // USIMM模块支持的最大路径长度,UINT8为单位
#define USIM_MAX_PATH_LEN_U16_NUM       (USIM_PATHSTR_MAX_LEN / 4) // USIMM模块支持的最大路径长度,UINT16为单位

#define USIM_NULL_ID                   0xFFFF

/* EFDIR tag */
#define USIM_APP_TMP_TAG                     0x61
#define USIM_APP_IND_TAG                     0x4F

#define USIM_APP_TMP_TAG_OFFSET              (0)
#define USIM_APP_IND_TAG_OFFSET              (2)
#define USIM_APP_AID_LEN_OFFSET              (3)
#define USIM_APP_AID_VALUE_OFFSET            (4)
#define USIM_STATUS_RSP_AID_DATA_OFFSET      (2)

#define USIM_RID_LEN                   (5)
#define USIM_APP_CODE_LEN              (2)

/* fcp tag */
#define USIM_FCP_TAG                   0x62
#define USIM_FCP_FILE_DES_TAG          0x82
#define USIM_FCP_FID_TAG               0x83
#define USIM_FCP_NAME_TAG              0x84
#define USIM_FCP_PRIVITE_TAG           0xA5
#define USIM_FCP_CHARA_TAG             0x80
#define USIM_FCP_SA_CF_TAG             0x8C
#define USIM_FCP_SA_EF_TAG             0xAB
#define USIM_FCP_SA_REF_TAG            0x8B
#define USIM_FCP_PIN_TO_TAG            0xC6
#define USIM_FCP_FILESIZE_TAG          0x80
#define USIM_FCP_SFI_TAG               0x88
#define USIM_FCP_PRO_INFO_TAG          0xA5
#define USIM_FCP_LCSI_TAG              0x8A
#define USIM_FCP_TOTAL_SIZE_TAG        0x81
#define USIM_FCP_PINMAP_TAG            0x90
#define USIM_FCP_PINRER_TAG            0x83
#define USIM_FCP_PINQUALIFER_TAG       0x95
#define USIM_FCP_SUPSYSCMD_TAG         0x87

// File Descriptor
#define USIM_FCP_FILE_TYPE_MASK         0x07
#define USIM_FCP_FILE_TYPE_TRANSPARENT  0x01
#define USIM_FCP_FILE_TYPE_LINEAR_FIXED 0x02
#define USIM_FCP_FILE_TYPE_CYCLE        0x06
#define USIM_FCP_RECORD_LENGTH_OFFSET   4
#define USIM_FCP_RECORD_NUMBER_OFFSET   5
#define USIM_FCP_DF_FILE_NOT_SHAREABLE_MASK 0x38 // DF文件不可共享

// File Referenced to expanded format
#define USIM_FCP_EFARR_RECORED_NUM_OFFSET 2

// life cycle status integer
#define USIM_FCP_OPER_ACTIVED_BITS1_MASK  0x01
#define USIM_FCP_OPER_ACTIVED_BITS1_VALUE 0x00
#define USIM_FCP_OPER_ACTIVED_BITS2_MASK  0x04
#define USIM_FCP_OPER_ACTIVED_BITS2_VALUE 0x04

#define USIM_TLV_MIN_SIZE               2
#define USIM_TLV_MAX_SIZE               3

#define USIM_USAGE_QUAL_DO_SIZE         3
#define USIM_KEY_REF_DO_SIZE            3
#define USIM_PS_DO_START_OFFSET         USIM_TLV_MIN_SIZE // PS_DO的起始索引 从跳过TL后的INDX开始

/* EF EPSNSC TAG */
#define USIM_SECU_CONTEXT_TAG      0xa0
#define USIM_SEC_KASME_LEN         32
#define USIM_SEC_MSG_LEN           0x34

#define USIM_SEC_KSI_TAG           0x80
#define USIM_SEC_KASME_TAG         0x81
#define USIM_SEC_UPNASCOUNT_TAG    0x82
#define USIM_SEC_DNNASCOUNT_TAG    0x83
#define USIM_SEC_ALG_TAG           0x84

/* 数据定位 */
#define USIM_TAGNOTFOUND                       (0xFFFFFFFF)
#define USIM_BITNOFOUNE                        (0xFFFFFFFF)
/* FID宏定义 */
#define USIM_MFTAG                                   (0x3F)

#define USIM_TLV_NORMAL_LENGTH_VALUE    (0x7F)
#define USIM_TLV_NORMAL_VALUE_LEN_OFFSET   1 // 长度字段占1字节时 VALUE 长的偏移
#define USIM_TLV_NORMAL_VALUE_OFFSET       2 // 长度字段占1字节时 VALUE 的偏移
#define USIM_TLV_SPECIAL_LENGTH_VALUE   (0x81)
#define USIM_TLV_SPECIAL_VALUE_LEN_OFFSET   2 // 长度字段占两字节时 VALUE 长的偏移
#define USIM_TLV_SPECIAL_VALUE_OFFSET       3 // 长度字段占两字节时 VALUE 的偏移

#define USAT_CR_FLAG                0x80
#define USAT_DEVICE_ID_UICC         0x81
#define USAT_DEVICE_ID_NETWORK      0x83
#define USAT_MAX_RP_ADDR_LEN        11

// sms pp download
#define USAT_DEVICE_IDS_LEN               2
#define USIM_SMS_DEVICE_ID_TLV_LEN        4
#define USAT_SMS_PP_DOWNLOAD_TAG         0xD1
#define USAT_DEVICE_IDENTITY_DO_TAG      0x02
#define USAT_ADDRESS_DO_TAG              0x06
#define USAT_SMS_TPDU_DO_TAG             0x0B

/* USIM卡select命令P2参数含义，协议TS102221 11.1.1.2 */
#define    USIM_SELECT_ACTIVATE_AID          0x00   /* Application session control,激活应用，仅当P1参数为04时，这个值才有意义 */
#define    USIM_SELECT_TERMINATION_AID       0x40   /* Application session control,终止应用，仅当P1参数为04时，这个值才有意义 */
#define    USIM_SELECT_RETURN_FCP_TEMPLATE   0x04   /* 需要带回FCP */
#define    USIM_SELECT_NO_DATA_RETURNED      0x0C   /* 没有数据带回 */

/************************* 枚举定义 *************************************/
typedef enum {
    USIM_REFRESH_NONE = 0,
    USIM_REFRESH_SESSION_RESET,
    USIM_REFRESH_APP_RESET,
    USIM_REFRESH_UICC_RESET
} usim_refresh_ind;

typedef enum {
    USIM_PRES_DISABLED = 0,
    USIM_PRES_INACTIVE,
    USIM_PRES_ENABLED,
    USIM_PRES_ENABLED_DATA,
    USIM_PRES_CHECK_ACTIVE
} usim_pres_status;

typedef enum {
    USIM_DEACT_CAUSE_INIT = 0, /* 初始化值表示没有去激活 */
    USIM_DEACT_CAUSE_NAS_SIM_PSM,
    USIM_DEACT_CAUSE_3GPP_PSM,
    USIM_DEACT_CAUSE_EDRX
} usim_deact_cause;

typedef enum {
    USIM_UNINITIALISED = 0, /* 未初始化 */
    USIM_INITIALISED_AND_NO_ACTIVATE, /* 已初始化但未激活 */
    USIM_ACTIVATED /* 已激活 */
} usim_running_status;

typedef enum {
    USIM_NO_NEED_FCP           = 0,
    USIM_NEED_FCP              = 1,
    USIM_NEED_FCP_BUTT
} usim_file_need_fcp_enum;

typedef enum {
    USIM_EF_FILE               = 0,
    USIM_DF_FILE               = 1,
    USIM_FILE_TYPE_BUTT
} usim_file_type;

typedef enum {
    USIM_EFSTRUCTURE_NONE          = 0,
    USIM_EFSTRUCTURE_TRANSPARENT   = 1,
    USIM_EFSTRUCTURE_FIXED         = 2,
    USIM_EFSTRUCTURE_CYCLE         = 3,
    USIM_EFSTRUCTURE_ENUM_BUTT
} usim_ef_type_enum;

typedef enum {
    USIM_SC_ATTRIB_NO          = 0,
    USIM_SC_ATTRIB_COMPACT     = 1,
    USIM_SC_ATTRIB_EXPANDED    = 2,
    USIM_SC_ATTRIB_REFERENCE   = 3,
    USIM_SC_ATTRIB_BUTT
} usim_sc_attrib_mode_enum;

typedef enum {
    USIM_EF_RW_NOT     = 0,
    USIM_EF_RW_OK      = 1,
    USIM_EF_BUTT
} usim_ef_rw_flag_enum;

typedef enum {
    USIM_EFSTATUS_DEACTIVE     = 0,
    USIM_EFSTATUS_ACTIVE       = 1,
    USIM_EFSTATUS_BUTT
} usim_ef_status_enum;

/* USIM卡select命令P1参数含义，协议TS102221 11.1.1.2 */
typedef enum {
    USIM_SELECT_BY_FILE_ID         = 0x00,   /* select DF,EF or MF by file id */
    USIM_SELECT_CHILD_DF           = 0X01,   /* select child DF of the current DF */
    USIM_SELECT_PARENT_DF          = 0X03,   /* select parent DF of the current DF */
    USIM_SELECT_BY_DF_NAME         = 0x04,   /* selection by DF name,this is selection by AID */
    USIM_SELECT_BY_PATH_FROM_MF    = 0x08,   /* select by path from MF */
    USIM_SELECT_BY_PATH_FROM_CURDF = 0x09,   /* select by path from current DF */
    USIM_SELECT_P1_PARA_BUTT
} usim_select_p1_para;

/************************* 结构体定义 *************************************/
typedef struct {
    usim_pin_enable_status_enum       pin1_enable;           /* PIN1激活状态       */
    usim_pin_enable_status_enum       pin2_enable;           /* PIN2激活状态       */
    usim_pin_enable_status_enum       adm_enable;            /* ADM激活状态        */
} usim_pin_info;

/* effcp信息记录结构 */
typedef struct {
    uint16_t                       file_len;                /* 当前文件长度 */
    uint8_t                        record_num;              /* 当前记录文件的记录数 */
    uint8_t                        record_len;              /* 当前记录文件的记录长度 */
    uint8_t                        sfi;                    /* 当前文件的SFI */
    uint8_t                        arr_no;                  /* EFARR的记录号 */
    uint16_t                       ef_arr_id;                /* 记录安全条件的EFARR的SFI */
    usim_ef_type_enum                 file_type;               /* 当前文件类型 */
    uint8_t                        file_status;             /* 当前文件状态 */
    uint8_t                        file_read_update_flag;     /* 当前文件无效时，文件可读与可更新标志 */
    usim_sc_attrib_mode_enum           sc_mode;                 /* 当前文件的安全标识方法 */
}usim_effcp_st;

/* dffcp信息记录结构 */
typedef struct {
    uint16_t                          df_id;            /* 当前选中DFID */
    uint8_t                           pin1_ref_num;     /* 当前DF的PIN1索引 */
    uint8_t                           pin2_ref_num;     /* 当前DF的PIN2索引 */
    uint8_t                           adm_ref_num;      /* 当前DF的adm索引 */
    uint8_t                           chara_byte;
    uint8_t                           sup_sys_cmd;       /* 支持terminal capability */
    usim_sc_attrib_mode_enum          sc_mode;              /* 当前DF的安全标识方式 */
    usim_pin_info                   pin_info;
} usim_dffcp_st;

/* 当前文件信息记录结构 */
typedef struct {
    uint16_t                              cur_df_id;      /* 当前选中DFID */
    uint16_t                              cur_ef_id;      /* 当前选中EFID */
    union {
        usim_dffcp_st                         df_info;       /* 当前DF信息 */
        usim_effcp_st                         ef_info;       /* 当前EF信息 */
    } usim_fcp_info;
} usim_curfile_info_st;

typedef struct {
    /* eDRX */
    bool usim_edrx_cycle_support;
    bool edrx_enabled;
    bool edrx_info_valid;
    uint16_t  nw_ptw_ms;    /* network provided Paging Time Window, in milliseconds. Value 0 indicates disabled */
    uint32_t  edrx_val_ms;  /* time (ms) to next paging occasion from end of PTW, as indicated by LL1 */
    nb_iot_timer edrx_deact_timer;
} usim_edrx_psm_cfg;

typedef struct {
    usim_running_status usim_cur_state;
    bool test_sim;
    bool sim_power_saving_enabled; /* GCF测试使用时配置为false（USIM一直不下电 即USIM模块不会进入PSM模式），业务中默认true（表示USIM支持进入PSM模式） */
    bool usim_auth_in_progress;
    bool psm_active;  /* indicates if 3GPP PSM active    sim_power_saving_enabled 为true下才有效 */
    bool eps_loci_snsc_available; /* ust文件对应的85号服务存在且EFepsloci、EFepssnsc文件读取成功表示可用 */
    bool rpm_available; /* 未实现 默认为false */
    bool continue_read_eps_nsc;
    bool imsi_change_flag;
    bool usim_check_pres_in_progress; /* 当前是否正在进行在位检测，如果是 则屏蔽发送apdu重启status timer的流程 */
    bool active_pin_verify;

    usim_deact_cause deact_cause;

    usim_nsimsrp_type usim_ind_status; /* 上报nsimsrp使用 */

    /* file len */
    uint8_t eps_nsc_len;
    uint8_t fplmn_file_size;
    uint8_t uplmn_file_size;
    /* timer */
    usim_pres_status pres_timer_status;
    nb_iot_timer     status_timer; // pres timer

    /* feature cfg info */
    usim_edrx_psm_cfg       usim_edrx_psm_info;

    /* USAT information */
    bool     to_fetch_proactive_cmd;
    uint8_t  length_of_proactive_cmd;
    bool     send_terminal_rsp_after_restart;
    usim_refresh_ind refresh_ind;  /* refresh cmd */
} usim_base_info_st;

typedef struct {
    uint32_t                 path_len;
    char                     path[USIM_PATHSTR_MAX_LEN + 1];  /* 加 1 表示存储结束符 格式化输出要求目的缓冲区长度 + 1 */
} usim_filepath_info_stru;

typedef struct {
    uint32_t                          aid_len;       /* 当前的AID长度 */
    uint8_t                           aid[USIM_AID_LEN_MAX];     /* 当前AID内容 */
} usim_aid_info_stru;

typedef struct {
    uint32_t                  data_len;
    uint16_t                  *data;
} usim_u16_lvdata_stru;

/************************* 函数API声明 *************************************/

uint32_t usim_str_to_file_path(const usim_filepath_info_stru *file_path_info, uint16_t *file_path,
    uint32_t max_file_path_len, uint32_t *file_path_len);
void usim_clear_cur_df_info(usim_curfile_info_st *cur_file_info);
void usim_clear_cur_ef_info(usim_curfile_info_st *cur_file_info);
void usim_update_file_path(const usim_u16_lvdata_stru *file_path, usim_curfile_info_st *cur_file_info);
usim_sw_and_ret_check_enum usim_select_file_with_path(const usim_u16_lvdata_stru *file_path,
    usim_curfile_info_st *cur_file_info, uint32_t *cur_path_len, usim_apdu_rsp_stru *apdu_rsp_data);
uint32_t usim_decode_df_fcp(const usim_apdu_rsp_stru *apdu_rsp_data, usim_curfile_info_st *cur_file_info);
void usim_encode_nsc_info(const stk_u8_lvdata_stru *data_info, const usim_eps_nas_security_ctx *file_info);

void usim_encode_sms_pp_download_tlv_info(const usim_sms_pp_download_req_t *sms_msg,
    uint16_t data_len, const stk_u8_lvdata_stru *data);
usim_sms_pp_dnload_cause usim_get_sms_cause(uint8_t sw1);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif


#endif