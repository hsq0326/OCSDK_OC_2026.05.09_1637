/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Author:
 * Create: 2023-3-1
 */

#ifndef USIM_BASE_GLOBAL_H
#define USIM_BASE_GLOBAL_H

#include <stdint.h>
#include "usim_base_apdu_common.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

usim_base_info_st *usim_get_base_ctx_info(void);
usim_aid_info_stru *usim_get_aid_info(void);
bool usim_get_sleep_veto_active(void);
void usim_set_sleep_veto_active(bool sleep_veto_active);
void usim_add_update_count(void);
usim_curfile_info_st *usim_get_cur_file_info(void);
usim_effcp_st *usim_get_cur_ef_file_info(void);
void usim_set_aid_info(uint32_t data_len, const uint8_t *aid);
void usim_init_global(void);
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif


#endif