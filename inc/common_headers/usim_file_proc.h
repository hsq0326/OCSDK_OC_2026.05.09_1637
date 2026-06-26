 /*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Author:
 * Create: 2023-6-21
 */

#ifndef USIM_FILE_PROC_H
#define USIM_FILE_PROC_H

#include "usim_base_apdu_common.h"
#include "usim_base_apdu_cmd_api.h"
#include "usim_interface.h"
#include "soc_utils.h"
#include "usim_messages.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

#define USIM_FILE_READ_NUM                12
#define USIM_IMSI_ASCII_LEN               16
#define USIM_ECC_MAX_RECORDS              16
#define USIM_ECC_NUM_LEN                  3
#define USIM_MCC_MNC_MAX_LEN              3
#define USIM_MNC_THREE_BYTES_LEN          3
#define USIM_MNC_TWO_BYTES_LEN            2
#define USIM_AD_MNC_LEN_POS               3             /* AD文件中MNC长度字段所在位置 */
#define USIM_EF_ISIM_MIN_LEN              2   /* EF IMPI IMPU DOMAIN文件内容最小长度 单位：BYTE */
#define USIM_DELAY_UPDATE_FILE_NUM        4

// umpc
#define USIM_UMPC_ADDIT_INFO_BYTE_OFFSET 2
#define USIM_UMPC_UICC_SUSPENSION_SUPPORT_BIT 2

#define USIM_SERVICE_PER_BYTE  8

// UST SERVICE NO
#define USIM_UST_SMSS_SERVICE                  10
#define USIM_UST_SMSP_SERVICE                  12
#define USIM_UST_PLMNWACT_SERVICE              20
#define USIM_UST_MSISDN_SERVICE                21
#define USIM_UST_SMS_PP_DATA_DOWNLOAD_SERVICE  28
#define USIM_UST_APN_CONTROL_LIST_SERVICE      35
#define USIM_UST_OPLMNWACT_SERVICE             42
#define USIM_UST_HPLMNWACT_SERVICE             43
#define USIM_UST_EHPLMN_SERVICE                71
#define USIM_UST_LAST_RPLMN_SEL_IND_SERVICE    74
#define USIM_UST_EPS_MM_INFORMATION_SERVICE    85
#define USIM_UST_NASCONFIG_SERVICE             96
#define USIM_UST_PSDO_SERVICE                  117
#define USIM_UST_PSDO_SERVICE_LIST_SERVICE     118
#define USIM_UST_EARFCN_LIST_SERVICE           121
#define USIM_UST_PSDO_SEPARATE_LISTS_SERVICE   131

// EST SERVICE NO
#define USIM_EST_APN_CONTROL_LIST_SERVICE   3

#define USIM_SERVICE_NOT_AVAILIABLE          (0)
#define USIM_SERVICE_AVAILIABLE              (1)

/* tag and size definitions in EF EARFCNList file */
#define USIM_EARFCN_LIST_TAG  0xA0
#define USIM_EARFCN_TAG       0x80
#define USIM_EARFCN_LEN       4
#define USIM_GA_POLY_TAG      0x81
#define USIM_EARFCN_LIST_FILE_MIN_SIZE  28 /* Min file size for one EARFCN with a single three-point GA Polygon */

#define USIM_BER_LEN_SF_MAX_LEN    0x7F  /* Max value of first length octet when using Short Form */
#define USIM_BER_LEN_LF_BIT        0x80  /* Bit-8 set if length using Long Form */
#define USIM_BER_LEN_LF_NUM_LEN_BYTES_MASK  0x7F

#define USIM_MINIMUM_TLV_LEN    (3)

/* tag values in EF NASCONFIG file */
#define USIM_NASCONFIG_NSLPI_CONFIG_TAG         0x80
#define USIM_NASCONFIG_NMO1_BEHAVIOUR_TAG       0x81
#define USIM_NASCONFIG_ATTACH_IMSI_TAG          0x82
#define USIM_NASCONFIG_MIN_SEARCH_TIME_TAG      0x83
#define USIM_NASCONFIG_EAB_CONFIG_TAG           0x84
#define USIM_NASCONFIG_T3245_BEHAVIOUR_TAG      0x85
#define USIM_NASCONFIG_NSLPI_OVERRIDE_TAG       0x86
#define USIM_NASCONFIG_EAB_OVERRIDE_TAG         0x87
#define USIM_NASCONFIG_FAST_HPPLMN_SEARCH_TAG   0x88
#define USIM_NASCONFIG_EUTRA_DISABLE_TAG        0x89
#define USIM_NASCONFIG_SM_RETRY_WAIT_TIME_TAG   0x8A
#define USIM_NASCONFIG_SM_RETRY_RAT_CHANGE_TAG  0x8B
#define USIM_NASCONFIG_DCN_ID_TAG               0x8C
#define USIM_NASCONFIG_EXCEPTION_DATA_TAG       0X8D
// nasconfig
#define USIM_DCN_ID_DO_MIN_LEN                  2

// snsc
#define USIM_EPSNSC_MIN_LEN_BYTE                54
#define USIM_EPSNSC_EKSI_VALUE_INDEX            4
#define USIM_TLV_MIN_TAG_LEN_SIZE               2

// smsp
#define USIM_SMSP_MIN_LENGTH_IN_BYTES           28
#define USIM_SMSP_SCA_OFFSET_FROM_BACK          15 // 从后往前计算服务中心地址索引偏移
#define USIM_SMSP_MAX_RSP_DATA_LEN              255 // NB当前限制最大的读取smsp文件的数据大小为255

// acl
#define USIM_ACL_MIN_RSP_DATA_LEN               1
#define USIM_ACL_TAG                            (0xDD)

// psdo
#define USIM_PSDO_MIN_RSP_DATA_LEN              1
typedef usim_sw_and_ret_check_enum (*usim_file_read_func)(usim_get_comm_file_stru* fileInfo,
                                                          usim_get_cnf_info_stru* cnfInfo,
                                                          usim_file_id_enum file_id);

typedef usim_sw_and_ret_check_enum (*usim_file_read_result)(usim_part1_data_cnf_t* part1_data_cnf,
                                                            usim_get_cnf_info_stru* cnfInfo);

// ad
#define TYPEAPPROVAL_OPERATIONS          0x80 // test sim 标记
#define EXTENDED_DRX_CYCLE_BIT_NO        0x08
#define ADDITIONAL_INFO_SEC_BYTE_OFFSET  2 // addition info 第2个byte的偏移

// epsloci
#define LAST_VISITED_REGISTERED_TAC_OFFSET 3
#define LAST_VISITED_REGISTERED_TAC_CONTINUE_OFFSET 4
#define GUTI_INVALID 0xFF
#define TAI_TAC_INVALID 0xFF
#define TAI_TAC_CONTINUE_INVALID 0xFE
typedef struct {
    uint8_t                           tlv_tag;
    uint8_t                           tlv_length;   // value的长度
    uint8_t                           tlv_v_offset; // t+l的长度 value的偏移
    uint8_t                          *tlv_value; // v的起始地址，有效长度为l
} usim_tlv_info;

typedef struct {
    usim_file_id_enum                 file_id;
    usim_file_read_func               proc_fun; // 主处理
    usim_file_read_result             proc_fun_err; // 错误后处理
    usim_file_read_result             proc_fun_succ; // 成功后处理
} usim_file_read_func_list;

typedef enum {
    ID_EFFPLMN = 0,
    ID_EFEPSLOCI,
    ID_EFEPSNSC,
    ID_EFPLMNWACT,
} usim_delay_file_id;

typedef enum {
    RET_NEED_SAVE = 0,
    RET_NO_DATA,
    RET_LESS_MAX,
} validate_condition_result;

typedef struct {
    uint16_t max_count;
    uint16_t curr_count;
    uint16_t max_data_len;
    stk_u8_lvdata_stru data_info;
} usim_delay_file_str;

typedef struct {
    bool        delay_switch;
    usim_delay_file_str file_info[USIM_DELAY_UPDATE_FILE_NUM];
} usim_delay_update_file_data;

bool usim_is_ust_service_available(uint32_t service_id);
usim_file_data_info_ctx *usim_get_file_info_ctx(void);
usim_sw_and_ret_check_enum usim_get_iccid_uicc_info(void);
usim_sw_and_ret_check_enum usim_check_iccid_uicc_info(bool *uicc_changed);
usim_sw_and_ret_check_enum usim_get_dir_uicc_info(void);
usim_sw_and_ret_check_enum usim_read_part1_file_info(usim_part1_data_cnf_t *part1_data_cnf);
void usim_rpm_info_store(void);
void usim_create_file_data_mutex(void);
void usim_file_date_semaphore_give(void);
void usim_file_date_semaphore_take(void);
usim_sw_and_ret_check_enum usim_check_imsi_uicc_info(bool *imsi_changed);
usim_sw_and_ret_check_enum usim_get_imsi_info_proc(void);
usim_sw_and_ret_check_enum usim_check_epsloci_uicc_info(void);
void usim_read_smss_smsp_file_info(void);
void usim_read_psdo_file_info(void);
void usim_data_file_clear(void);
usim_sw_and_ret_check_enum usim_read_sms_file_info(uint8_t *sms_data, bool *is_saved_sms,
    uint8_t msg_index, bool inquire_all);
void usim_get_iccid_at_cfun0(const stack_message_header_t *msg);
void usim_save_net_msisdn_info(esm_msisdn_t msisdn);
void usim_update_and_clear_delay_file(usim_sw_and_ret_check_enum usim_ret);
bool usim_save_support_delay_file(stk_u8_lvdata_stru *data_info, usim_delay_file_id ef_id);
void usim_clear_save_file_count(void);
void usim_save_delay_file_data_to_card(void);
uint8_t *usim_get_soft_sim_authrsp(void);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif
