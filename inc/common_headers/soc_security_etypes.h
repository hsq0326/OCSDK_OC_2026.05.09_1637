/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef SOC_SECURITY_ETYPES_H
#define SOC_SECURITY_ETYPES_H
#include "stdint.h"

typedef enum {
    SECU_INTG_ALG_EIA0_NULL = 0,
    SECU_INTG_ALG_128_EIA1  = 1,
    SECU_INTG_ALG_128_EIA2  = 2,
    SECU_INTG_ALG_EIA3      = 3,
    /* Following not supported
     * SECU_INTG_ALG_EIA4      = 4,
     * SECU_INTG_ALG_EIA5      = 5,
     * SECU_INTG_ALG_EIA6      = 6,
     * SECU_INTG_ALG_EIA7      = 7, */
    SECU_NUM_INTG_ALG
} secu_int_alg_t;

typedef enum {
    SECU_CIPH_ALG_EEA0_NULL = 0,
    SECU_CIPH_ALG_128_EEA1  = 1, /* SMOW3G */
    SECU_CIPH_ALG_128_EEA2  = 2, /* AES */
    SECU_CIPH_ALG_EEA3      = 3, /* ZUC */
    /* Following not supported
     * SECU_CIPH_ALG_EEA4      = 4,
     * SECU_CIPH_ALG_EEA5      = 5,
     * SECU_CIPH_ALG_EEA6      = 6,
     * SECU_CIPH_ALG_EEA7      = 7, */
    SECU_NUM_CIPH_ALG
} secu_ciph_alg_t;

#define K_ASME_SIZE 32
typedef struct {
    uint8_t               e_ksi;
    uint8_t               k_asme[K_ASME_SIZE];
    uint32_t              uplink_nas_count;
    uint32_t              dnlink_nas_count;
    secu_int_alg_t       intg_algorithm;
    secu_ciph_alg_t      ciph_algorithm;
} nas_kv_usim_eps_nsc_t;     /* EF EPSNSC in 31.102 */

#endif /* SOC_SECURITY_ETYPES_H */