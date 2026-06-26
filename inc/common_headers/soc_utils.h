/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef _SOC_UTILS_H_
#define _SOC_UTILS_H_
#include "commonc.h"

typedef enum {
    NB_IOT_UTILS_3_BYTES,
    NB_IOT_UTILS_4_BYTES
} nbiot_utils_num_bytes;

#define PADDING_BYTE                   0xFF
#define PLMN_ID_INDEX_0                0
#define PLMN_ID_INDEX_1                1
#define PLMN_ID_INDEX_2                2
#define PLMN_ID_LEN                    3

#define ACC_TECH_INDEX_0               0
#define ACC_TECH_INDEX_1               1
#define ACC_TECH_LEN                   2

#define RIGHT_SHIFT_HALF_BYTE          4                  /* 右移半个字节长度 */
#define LOW_HALF_BYTE_MASK             ((uint8_t)0xF0)    /* 低半字节屏蔽 */
#define HIGH_HALF_BYTE_MASK            ((uint8_t)0x0F)    /* 高半字节屏蔽 */

#define DEC_DIGIT_9                    9U                 /* 10进制9 */
#define DEC_DIGIT                      10                 /* 10进制 */

#define MCC_MNC_DIGIT_MAX_VALID        9
#define MCC_MSB_INDEX                  0
#define MCC_LSB_INDEX                  1
#define MNC_MSB_INDEX                  2
#define MNC_LSB_INDEX                  1

#define MNC_MIN_LEN                    2
#define MNC_MAX_LEN                    3
#define MNC_BUF_LEN                    4
#define MNC_INVALID_DIGIT              0xF
#define MNC_INDEX_0                    0
#define MNC_INDEX_1                    1
#define MNC_INDEX_2                    2
#define MCC_LEN                        3
#define MCC_BUF_LEN                    4
#define MCC_INDEX_0                    0
#define MCC_INDEX_1                    1
#define MCC_INDEX_2                    2

typedef uint8_t osal_plmn_id[PLMN_ID_LEN];

void nb_iot_uint32_to_uint8_array(uint32_t val, uint8_t *array, size_t array_len);
uint32_t nb_iot_uint8_array_to_uint32(const uint8_t *array, nbiot_utils_num_bytes num_bytes);
uint32_t soc_reflect_bits(uint32_t data, size_t data_len);
uint8_t nb_iot_swap_nibbles(uint8_t input_byte);
uint8_t nb_iot_packed_bcd_to_decimal(uint8_t input_byte);
void nb_iot_clear_buffer(uint8_t *buffer, size_t len);
void nb_iot_pad_buffer(uint8_t *buffer, size_t len);
void nb_iot_pad_buffer_with_content(uint8_t *buffer, size_t len, uint8_t *content, size_t content_len);
bool nb_iot_plmns_equal(const osal_plmn_id plmn_a, const osal_plmn_id plmn_b);
void nb_iot_copy_plmn(osal_plmn_id dest_plmn, const osal_plmn_id src_plmn);
void nb_iot_delete_plmn(osal_plmn_id plmn_id);
void soc_get_mnc_from_plmn(const osal_plmn_id plmn_id, uint8_t *mnc1, uint8_t *mnc2, uint8_t *mnc3);
void soc_get_mcc_from_plmn(const osal_plmn_id plmn_id, uint8_t *mcc1, uint8_t *mcc2, uint8_t *mcc3);
uint8_t soc_get_mcc_and_mnc_from_plmn(const osal_plmn_id plmn_id, uint16_t *mcc, uint16_t *mnc);
bool soc_get_mcc_and_mnc_str_from_plmn(const osal_plmn_id plmn_id, char *mcc, uint8_t mcc_buffer_len, char *mnc, uint8_t mnc_buffer_len);
bool soc_check_mcc_is_valid(uint8_t first_digit, uint8_t second_digit, uint8_t third_digit);
bool soc_check_mnc_is_valid(uint8_t first_digit, uint8_t second_digit, uint8_t third_digit);
bool soc_check_plmn_is_valid(const osal_plmn_id plmn_id);
void nb_iot_copy_acc_tech(uint8_t *dest_acc_tech, const uint8_t *source_acc_tech);
#endif