/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: EMM identity etypes
 */

#ifndef HI2131_L3_NAS_EMM_IDENTITY_ETYPES_H
#define HI2131_L3_NAS_EMM_IDENTITY_ETYPES_H

#include <stdint.h>
#include "nas_public.h"
#define MAX_NUM_DCN_IDS 32
#define SIM_MAX_IMSI_LEN 8

typedef struct imsi_s_ {
    uint16_t len;                   /* this is the first byte of IMSI in USIM */
    uint8_t imsi[SIM_MAX_IMSI_LEN]; /* this is the rest of it                         */
} imsi_s;

typedef struct emm_dcn_list_entry_s_ {
    osal_plmn_id dcn_plmn;
    uint16_t dcn_id;
} emm_dcn_list_entry_s;
typedef struct emm_dcn_list_s_ {
    uint8_t num_dcn_entries;
    emm_dcn_list_entry_s dcn_ids[MAX_NUM_DCN_IDS];
} emm_dcn_list_s;
typedef struct dcn_id_list_store_info_t_ {
    emm_dcn_list_s  dcn_id_list;
    bool         default_dcn_id_present;
    uint16_t          default_dcn_id;
} dcn_id_list_store_info_t;

#endif