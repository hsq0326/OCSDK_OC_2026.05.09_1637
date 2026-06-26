/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_PUBLIC_NAS_FSM_H
#define HI2131_L3_NAS_PUBLIC_NAS_FSM_H

#include "common_fsm.h"

#define NAS_FSM_ID_PUBLIC  FSM_ID_PUBLIC
typedef act_func nas_act_func;
typedef cache_func nas_cache_func;
typedef msg_check_func nas_msg_check_func;

typedef fsm_act_t nas_fsm_act;

typedef fsm_state_t nas_fsm_state;

typedef fsm_desc_t nas_fsm_desc;

typedef fsm_ctx_t nas_fsm_ctx;

typedef fsm_msg_t nas_fsm_msg;

typedef fsm_list_t nas_fsm_list;

typedef fsm_cache_t nas_fsm_cache;

typedef fsm_t nas_fsm;

#define nas_comp_emm_state(main_stat, sub_stat)   comp_fsm_state(main_stat, sub_stat)

#define nas_desc_tbl_item(fsm_id, state_tbl) desc_tbl_item(fsm_id, state_tbl)

#define nas_empty_desc_tbl_item(fsm_id) empty_desc_tbl_item(fsm_id)

#define nas_comp_sta_tbl_item(main_state, sub_state, act_tbl) comp_sta_tbl_item(main_state, sub_state, act_tbl)

#define nas_sta_tbl_item(state, act_tbl) sta_tbl_item(state, act_tbl)

#define nas_empty_tbl_item(state) empty_tbl_item(state)

#define nas_act_tbl_item(message_id, act_function) act_tbl_item(message_id, act_function)

#define nas_fsm_reg(fsm, fsm_desc, fsm_desc_size) fsm_reg(fsm, fsm_desc, fsm_desc_size)
#define nas_fsm_get_ctx(fsm)                    fsm_get_ctx(fsm)
#define nas_fsm_init_cache(fsm, low_pri_check)  fsm_init_cache(fsm, low_pri_check)
#define nas_enter_sub_fsm(fsm, fsm_id)          enter_sub_fsm(fsm, fsm_id)
#define nas_exit_sub_fsm(fsm)                   exit_sub_fsm(fsm)
#define nas_fsm_get_state(fsm)                  fsm_get_state(fsm)
#define nas_fsm_set_state(fsm, state)           fsm_set_state(fsm, state)
#define nas_fsm_get_user_data(fsm)              fsm_get_user_data(fsm)
#define nas_fsm_get_user_data_by_id(fsm, fsm_id) fsm_get_user_data_by_id(fsm, fsm_id)
#define nas_fsm_set_user_data(fsm, user_data)   fsm_set_user_data(fsm, user_data)
#define nas_fsm_msg_proc(fsm, msg, proc_times)  fsm_msg_proc(fsm, msg, proc_times)
#define nas_fsm_free_msg(cache_msg)             fsm_free_msg(cache_msg)
#define nas_fsm_flush_intra_msg(fsm)            fsm_flush_intra_msg(fsm)
#define nas_fsm_send_intra_msg(fsm, msg)        fsm_send_intra_msg(fsm, msg)
#define nas_fsm_cache_intra_msg(fsm, msg, priority) fsm_cache_intra_msg(fsm, msg, priority)
#define nas_fsm_flush_cache_msg(fsm)                fsm_flush_cache_msg(fsm)
#define nas_fsm_get_cache_count(fsm)                fsm_get_cache_count(fsm)
#define nas_fsm_find_cache_msg_with_check(fsm, event_type, remove_from_list, msg_check) \
            fsm_find_cache_msg_with_check(fsm, event_type, remove_from_list, msg_check)
#define nas_fsm_find_cache_msg(fsm, event_type, remove_from_list) \
            fsm_find_cache_msg(fsm, event_type, remove_from_list)
#define nas_fsm_set_delete_flags(fsm, event_type) fsm_set_delete_flags(fsm, event_type)
#define nas_fsm_msg_entry(fsm, msg)                 fsm_msg_entry(fsm, msg)

#endif