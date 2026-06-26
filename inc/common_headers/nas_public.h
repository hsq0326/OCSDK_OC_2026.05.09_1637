/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: Nas public
 */

#ifndef HI2131_L3_NAS_PUBLIC_H
#define HI2131_L3_NAS_PUBLIC_H

#include "soc_ret.h"
#include "soc_utils.h"
#include "panic.h"
#define IDENTITY_PACKED_IMEI_LEN 8
#define IMEI_PACKED_LENGTH IDENTITY_PACKED_IMEI_LEN

#define ACT_VALUE_E_UTRAN_WB_S1 4
#define APN_PADDING 8

#define SMS_DATA_HLEN 14
#define SMS_DATA_TLEN (RAI_TLEN + CPSR_MAX_TLEN)

#define SIM_ADMIN_LEN 4

#define EXT_PLMN_ID_LEN 3

#define NAS_MAC_LEN  4
#define K_ASME_SIZE 32 /* 256 bits  33.401 - A.4 */

#define EMM_EQUIV_PLMN_LIST_SIZE 16
typedef struct e_equiv_plmn_list_t_ {
    uint16_t list_count;
    osal_plmn_id list[EMM_EQUIV_PLMN_LIST_SIZE];
} e_equiv_plmn_list_t;
typedef struct eplmn_list_store_info_t_ {
    e_equiv_plmn_list_t eplmn_list;
} eplmn_list_store_info_t;

void nas_copy_kasme(uint8_t *dest_kasme, const uint8_t *src_kasme);
#endif