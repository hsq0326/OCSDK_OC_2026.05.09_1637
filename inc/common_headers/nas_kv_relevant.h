/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: Nas kv relevant
 */

#ifndef HI2131_L3_NAS_KV_RELEVANT_H
#define HI2131_L3_NAS_KV_RELEVANT_H

#include "nas_public.h"
#include "soc_ue_etypes.h"
#include "usim_interface.h"
#include "soc_security_etypes.h"
#include "nv_nas_etypes.h"

#define K_ASME_SIZE 32

typedef struct {
    uint32_t  backoff_timer_remainder;
    bool backoff_for_low_priority;
    uint32_t  t3245_remainder;
    uint32_t  t3447_remainder;
} nas_kv_timer_remainders_t;

typedef struct {
    bool   enabled;
    uint8_t     pdn_type;
    uint8_t     apn_len;
    uint8_t     apn[KV_MAX_APN_LEN];
} nas_kv_roaming_config_t;

typedef struct {
    usim_imsi_t  imsi;
} nas_kv_usim_imsi_t;

#define SIM_NVRAM_FPLMN_LIST_SIZE 4
typedef struct {
    uint8_t    list_count;
    osal_plmn_id  list[SIM_NVRAM_FPLMN_LIST_SIZE];
} nas_kv_usim_fplmn_t;

typedef struct {
    bool  enable_ext_sim;     /*!< Enable hardware SIM support */
    bool  enable_eia0;        /*!< Enable NULL integrity */
    bool  enable_eea0;        /*!< Enable NULL ciphering */
    bool  enable_eia1;        /*!< Enable SNOW3G integrity */
    bool  enable_eea1;        /*!< Enable SNOW3G ciphering */
    bool  enable_eia2;        /*!< Enable AES integrity */
    bool  enable_eea2;        /*!< Enable AES ciphering */
    bool  enable_eia3;        /*!< Enable ZUC integrity */
    bool  enable_eea3;        /*!< Enable ZUC ciphering */
} nas_kv_sim_config_t;

typedef struct {
    osal_plmn_id  plmn_id;
} nas_kv_backoff_plmn_t;

typedef struct {
    PAGING_TIME_WINDOW_LEN_e  paging_time_window_len;
    eDRX_CYCLE_PARAM_e        edrx_cycle_param;
} edrx_information;

#endif