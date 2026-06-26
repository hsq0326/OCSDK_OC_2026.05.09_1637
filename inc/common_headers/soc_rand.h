/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef _SOC_RAND_H_
#define _SOC_RAND_H_
#include "soc_types.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

#define NB_IOT_RAND_BIT_LENGTH  15

uint32_t nb_iot_sec_rand(void);
uint32_t nb_iot_rand(void);
uint32_t nb_iot_rand_range(uint32_t min_val, uint32_t max_val);
void nb_iot_set_rand_seed(size_t seed);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif
