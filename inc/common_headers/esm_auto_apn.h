/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: codec descirptiors & interfaces
 */
#ifndef ESM_AUTO_APN_H
#define ESM_AUTO_APN_H

#define MAX_USERNAME_LEN 33
#define MAX_PASSWORD_LEN 33
#define MAX_DIALNUM_LEN  10
#define MAX_AUTO_APN_LEN 102
#define MAX_EXT_LEN      5
#define AUTO_APN_LEN     33
typedef struct {
    char username[MAX_USERNAME_LEN];
    char password[MAX_PASSWORD_LEN];
    char dialnum[MAX_DIALNUM_LEN];
    char apn[MAX_AUTO_APN_LEN];
    unsigned int format_apn_len;
    char ext[MAX_EXT_LEN];
    unsigned int authmode;
} auto_apn_info;

typedef bool (*esm_auto_apn_match_fun)(auto_apn_info *apn_para);
typedef void (*esm_auto_apn_reset_api_index_fun)(void);
void esm_auto_apn_match_fun_register(esm_auto_apn_match_fun fun);
void esm_auto_apn_reset_api_index_register(esm_auto_apn_reset_api_index_fun fun);

#endif