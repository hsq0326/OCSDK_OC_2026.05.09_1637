/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Author:
 * Create: 2023-4-3
 */

#ifndef USIM_PIN_HANDLE_H
#define USIM_PIN_HANDLE_H


#include "stack_message.h"
#include "usim_interface.h"
#include "usim_messages.h"
#include "usim_base_apdu.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

#define PIN_ATCOMMEND_CHANNEL_ID      0
#define USIM_PIN_MIN_LEN   4
#define USIM_PUK_NUM_LEN   8
#define USIM_PIN_DEFAULT_RETRIES        3
#define USIM_PUK_DEFAULT_RETRIES        10

#define USIM_PIN_STATE_READY            0
#define USIM_PIN_STATE_PIN_NEEDED       1
#define USIM_PIN_STATE_PUK_NEEDED       2
#define USIM_PIN_STATE_PUK_BLOCKED      3

#define USIM_QUERY_PIN       1
#define USIM_QUERY_PUK       2


typedef enum {
    USIM_ACCESS_ALWAYS = 0,
    USIM_ACCESS_PIN1,
    USIM_ACCESS_PIN2,
    USIM_ACCESS_ADM,
    USIM_ACCESS_NEVER
} usim_access_rule;

typedef struct {
    usim_sw_and_ret_check_enum     ret_rslt;
    usim_pin_verify_status       pin_status;
} usim_pin_verify_ret_status;

void usim_pin_check_and_auto_verify(void);
void usim_pin_deinit(void);
void usim_pin_enq_status(void);
void usim_send_verify_pin_ind(usim_access_rule access_rule);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif
