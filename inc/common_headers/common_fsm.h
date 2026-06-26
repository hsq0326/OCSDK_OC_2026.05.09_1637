/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: Common FSM Header
 */

#ifndef PROTOCOL_LTE_COMMON_FSM_PUBLIC_FSM_H
#define PROTOCOL_LTE_COMMON_FSM_PUBLIC_FSM_H
#include "stack_message.h"
#include "commonc.h"
#include "util_sll.h"

#define FSM_STACK_MAX           2
#define FSM_ID_PUBLIC           0
#define FSM_ID_MAX              16
#define FSM_EXCEPT_STATE_NULL   0xffff
#define FSM_CACHE_MAX           8
#define FSM_CACHE_PROC_MAX      8

#define     FSM_ALL_MSG_TYPE        0xFFFFFFFFUL
#define     ERR_CODE_MAX            0xFFFFFFFFUL
#define     INTRA_MSG_PENDING_ERROR 0xFFFFFFFFUL
#define     INTRA_MSG_MALLOC_ERROR  0xFFFFFFFEUL
#define     FSM_MSG_DEL             0x01

typedef enum {
    FSM_PUB_STATE_PREV_PROC = 0,
    FSM_PUB_STATE_POST_PROC,
    FSM_PUB_STATE_EXCEPT_PROC,
    FSM_PUB_STATE_BUTT
} fsm_pub_state;

typedef enum {
    FSM_SUCC,                           // 状态机处理成功
    FSM_ERROR,                          // 状态机处理出错
    FSM_DISCARD,                        // 未处理完，继续进入下一阶段处理
    FSM_CACHED_LOW,                     // 进入低优先级缓存队列
    FSM_CACHED_HIGH,                    // 进入高优先级缓存队列
} fsm_err_code_t;

typedef enum {
    FSM_CACHE_STORE,
    FSM_CACHE_REMOVE,
    FSM_CACHE_CLEAR,
    FSM_CACHE_CLEAR_FLAGGED,
    FSM_CACHE_GET,
    FSM_CACHE_BUTT
} fsm_cache_action;

typedef uint32_t (*act_func)(stack_message_header_t *);
typedef bool (*cache_func)(void);
typedef bool (*msg_check_func)(stack_message_header_t *, uint32_t);

typedef struct {
    uint32_t    event_type;
    act_func    fsm_act_func;
} fsm_act_t;

typedef struct {
    uint16_t            state;
    uint16_t            act_tbl_size;
    const fsm_act_t     *act_tbl;
} fsm_state_t;

typedef struct {
    uint16_t            fsm_desc_id;
    uint16_t            state_tbl_size;
    const fsm_state_t   *state_tbl;
} fsm_desc_t;

typedef struct {
    uint16_t        fsm_desc_id;
    uint16_t        state;
    uint32_t        user_data;
} fsm_ctx_t;

typedef struct {
    util_sll_item           item;
    uint16_t                proc_times;
    uint8_t                 priority;
    uint8_t                 flags;
    stack_message_header_t  *msg;
} fsm_msg_t;

typedef struct {
    uint8_t                 count;
    util_sll                list;
} fsm_list_t;

typedef struct {
    fsm_list_t      list;
    cache_func      low_pri_check;
} fsm_cache_t;

typedef struct {
    const fsm_desc_t *fsm_desc_tbl;
    uint16_t        fsm_desc_size;
    uint16_t        fsm_stack_top;
    fsm_ctx_t       fsm_stack[FSM_STACK_MAX];
    fsm_cache_t     fsm_cache;
    fsm_list_t      fsm_intra_msg;
    uint32_t        intra_msg_log_id;
    uint32_t        fsm_cache_log_id;
} fsm_t;

typedef struct {
    uint8_t                 count;
    uint16_t                proc_times;
    uint8_t                 priority;
    uint8_t                 flags;
    stack_msg_id            message_id;
} fsm_log_cache_msg_t;

typedef struct {
    stack_message_header_t      header; /*!< Default message header, containing src, destination, length etc */
    stack_msg_id                message_id;
    uint8_t                     priority;
    uint8_t                     flags;
    uint16_t                    proc_times;
    uint16_t                    fsm_desc_id;
    uint16_t                    state;
    uint8_t                     cache_count;
    fsm_cache_action            action;
} fsm_cache_log_t;

typedef struct {
    stack_message_header_t      header;
    stack_msg_id                message_id;
} intra_msg_t;

#define comp_fsm_state(main_stat, sub_stat)   makeuint16(sub_stat, main_stat)

#define desc_tbl_item(fsm_id, state_tbl) { \
            fsm_id, \
            (uint16_t)((sizeof(state_tbl))/sizeof(fsm_state_t)), \
            (state_tbl) \
        }

#define empty_desc_tbl_item(fsm_id) { \
            fsm_id, 0, EXT_NULL \
        }

#define comp_sta_tbl_item(main_state, sub_state, act_tbl) { \
            comp_fsm_state(main_state, sub_state), \
            (uint16_t)((sizeof(act_tbl))/sizeof(fsm_act_t)), \
            (act_tbl) \
        }

#define sta_tbl_item(state, act_tbl) { \
            state, \
            (uint16_t)((sizeof(act_tbl))/sizeof(fsm_act_t)), \
            (act_tbl) \
        }

#define empty_tbl_item(state) { \
            state, 0, EXT_NULL \
        }

#define act_tbl_item(message_id, act_function) \
{ \
    (message_id), (act_function) \
}

void fsm_reg(fsm_t *fsm, const fsm_desc_t *fsm_desc, uint16_t fsm_desc_size);
void fsm_log_id_reg(fsm_t *fsm, uint32_t intra_msg_log_id, uint32_t fsm_cache_log_id);
fsm_ctx_t *fsm_get_ctx(fsm_t *fsm);
void fsm_init_cache(fsm_t *fsm, cache_func low_pri_check);
uint32_t enter_sub_fsm(fsm_t *fsm, uint16_t fsm_id);
uint32_t exit_sub_fsm(fsm_t *fsm);
uint16_t fsm_get_state(fsm_t *fsm);
void fsm_set_state(fsm_t *fsm, uint16_t state);
uint32_t fsm_get_user_data(fsm_t *fsm);
uint32_t fsm_get_user_data_by_id(fsm_t *fsm, uint16_t fsm_id);
void fsm_set_user_data(fsm_t *fsm, uint32_t user_data);
uint32_t fsm_msg_proc(fsm_t *fsm, stack_message_header_t *msg, uint16_t proc_times);
void fsm_free_msg(fsm_msg_t *cache_msg);
void fsm_flush_intra_msg(fsm_t *fsm);
void fsm_send_intra_msg(fsm_t *fsm, stack_message_header_t *msg);
void fsm_cache_intra_msg(fsm_t *fsm, stack_message_header_t *msg, uint8_t priority);
void fsm_delete_cache_msg(fsm_t *fsm, uint32_t event_type);
void fsm_flush_cache_msg(fsm_t *fsm);
uint8_t fsm_get_cache_count(fsm_t *fsm);
fsm_msg_t *fsm_find_cache_msg_with_check(fsm_t *fsm, uint32_t event_type, bool remove_from_list,
                                         msg_check_func msg_check);
fsm_msg_t *fsm_find_cache_msg(fsm_t *fsm, uint32_t event_type, bool remove_from_list);
void fsm_set_delete_flags(fsm_t *fsm, uint32_t event_type);
void fsm_delete_msg_with_flags(fsm_t *fsm, fsm_list_t *fsm_list);
uint32_t fsm_msg_entry(fsm_t *fsm, stack_message_header_t *msg);

#endif