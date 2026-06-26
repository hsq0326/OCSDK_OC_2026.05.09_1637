/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_UTILS_H
#define HI2131_L3_NAS_UTILS_H

#include "esm_messages.h"
#include "soc_utils.h"
#include "soc_radio_types.h"

typedef enum {
    NAS_BACKOFF_TIMER_START   = 0,
    NAS_BACKOFF_TIMER_STOP    = 1,
    NAS_BACKOFF_TIMER_EXPIRE  = 2
} nas_backoff_timer_event;

typedef union {
    nas_apn  apn;
} nas_common_info;

bool nas_create_and_copy_apn(nas_apn **dest_apn, const nas_apn *src_apn); /* bip esm taf */
bool nas_compare_apn(const nas_apn *apn1, const nas_apn *apn2); /* esm taf */
void nas_free_sll(util_sll *sll_list); /* esm taf */
void nas_free_auth_param(esm_pdn_auth_t *req_pco); /* esm taf */
void nas_get_default_apn_from_nvram(uint8_t cid, nas_apn *apn); /* esm taf */
void nas_copy_kasme(uint8_t *dest_kasme, const uint8_t *src_kasme); /* emm usim */
bool nas_copy_nas_pdu(nas_data_pdu *dest_pdu, const nas_data_pdu *src_pdu); /* esm sms */
bool nas_create_and_copy_nas_pdu(nas_data_pdu *dest_pdu, const nas_data_pdu *src_pdu);
void nas_copy_pdn_addr(esm_pdn_addr *dest_addr, const esm_pdn_addr *src_addr); /* taf esm */
bool psm_state_and_mode_match(psm_status_t psm_state, psm_mode_t psm_mode);
bool nas_create_nas_pdu(nas_data_pdu *data, uint16_t length);
void nas_free_nas_pdu(nas_data_pdu *data);
void nas_send_at_backoff_timer_info(nas_timer_id_t timer_id, nas_backoff_timer_event event, ms period,
                                    ms remaining, const nas_apn *apn);
#endif
