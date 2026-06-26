/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_TIMER_H
#define HI2131_L3_NAS_TIMER_H


#include "lte_timer.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

/* GPRS timer 3 units 24.008 10.5.7.4a */
#define NAS_TIMER_3_UNITS_10_MIN   0x00
#define NAS_TIMER_3_UNITS_1_HR     0x01
#define NAS_TIMER_3_UNITS_10_HR    0x02
#define NAS_TIMER_3_UNITS_2_SEC    0x03
#define NAS_TIMER_3_UNITS_30_SEC   0x04
#define NAS_TIMER_3_UNITS_1_MIN    0x05
#define NAS_TIMER_3_UNITS_320_HR   0x06
#define NAS_TIMER_3_UNITS_DEACT    0x07

#define NAS_GPRS_TIMER_UNIT_SIZE   8

typedef struct {
    bool        delay_processed;
    bool        was_running;
    stack_msg_id     timer_id;
    uint32_t         timer_len;
    nb_iot_timer     timer;
} nas_timer_ctrl;

ms nas_convert_gprs_timer_3_units_to_ms(uint8_t timer_unit);
nas_timer_ctrl* nas_get_ptl_timer_addr(nas_timer_ctrl *timer_list, uint32_t timer_index, uint32_t max_num);
void nas_init_ptl_timer(nas_timer_ctrl *timer_list, uint32_t timer_index, uint32_t max_num,
                        uint32_t timer_id, uint32_t timer_len);
void nas_start_ptl_timer(nas_timer_ctrl *timer_list, uint32_t timer_index, uint32_t max_num, uint32_t timer_id);
void nas_stop_ptl_timer(nas_timer_ctrl *timer_list, uint32_t timer_index, uint32_t max_num);
void nas_set_timer_len(nas_timer_ctrl *timer_list, uint32_t timer_index, uint32_t max_num, uint32_t timer_len);
uint32_t nas_get_timer_len(nas_timer_ctrl *timer_list, uint32_t timer_index, uint32_t max_num);
void nas_set_timer_delay_processed(nas_timer_ctrl *timer_list, uint32_t timer_index, uint32_t max_num);
void nas_clear_timer_delay_processed(nas_timer_ctrl *timer_list, uint32_t timer_index, uint32_t max_num);
bool nas_get_timer_delay_processed(nas_timer_ctrl *timer_list, uint32_t timer_index, uint32_t max_num);
bool nas_is_ptl_timer_running(nas_timer_ctrl *timer_list, uint32_t timer_index, uint32_t max_num);
bool nas_check_timer_expiry_msg(stack_message_header_t *msg, nas_timer_ctrl *timer_list,
                                uint32_t timer_base, uint32_t timer_butt);
void nas_timer_start(nb_iot_timer *timer, stack_msg_id prim_id, ms duration);
void nas_timer_stop(nb_iot_timer *timer, stack_msg_id prim_id);
bool nas_is_timer_running(const nb_iot_timer *timer);
ms nas_get_elapsed_time_ms(ms start_time);
ms nas_get_remaining_time_ms(ms start_time, ms duration);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif