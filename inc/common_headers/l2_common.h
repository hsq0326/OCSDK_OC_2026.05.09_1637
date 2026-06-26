/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef L2_COMMON_H
#define L2_COMMON_H
#include "stack_message.h"
#include "stack.h"
#include "stack_types.h"
#include "soc_ue_etypes.h"
#include "lte_timer.h"
#include "memory_pool.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

/* Turn VERBOSE debugging on by default for now... */
#define RLC_VERBOSE 1

/* DRB configuration definitions */
#define MAX_NUM_LOGICAL_DRB_CHANNELS MAX_DRB

#ifdef UE_TYPE_LTE
/* Define MAX TB size */
#define MAX_UL_TB_SIZE          645
#define MAX_DL_TB_SIZE          1287
#else
#define MAX_UL_TB_SIZE          317
#define MAX_DL_TB_SIZE          317
#endif

/* Define all bearers for L2, SRB0 is not counted in SRB_NUM, so plus 1 for SRB0 */
#define MAX_BEARER_NUM  (1 + SRB_NUM + MAX_DRB)
/*
 * Wait for this many milliseconds before giving up on waiting
 * for the semaphore to be given.
 * Note that users of this header file using L2_TICKS_TO_WAIT will need to include a declaration of osMs2Tick,
 * e.g. via SocFreeRTOS.h, nb_iot_liteos.h, or nb_iot.h. Including those here leads to a codestyle violation.
 */
#define L2_TICKS_TO_WAIT     (osMs2Tick((uint64_t)60000))
/* Maximum number of AM and UM bearers that are possible in NB IOT are 4.
 * SRBs are always AM and DRBs can be AM or UM. As there are 2 SRBs
 * and 2 DRBs maximum possible in NB-IOT this implies following combinations
 * are possible in UP configuration with maximum bearers.
 * a. SRB1_BIS (AM), SRB1 (AM), DRB (AM), DRB (AM).
 * b. SRB1_BIS (AM), SRB1 (AM), DRB (UM), DRB (UM)
 */
#define MAX_AM_UM_BEARERS (SRB_NUM + MAX_DRB)

/* SRB0 plus AM UM bearers */
#define MAX_RADIO_BEARERS    (1 +  MAX_AM_UM_BEARERS)

/* extra mem for RLC/PDCP(only ROHC decompress) DL data provided to L3 */
#define L2_DATA_EXTRA_HEADER_LEN 64

#define srb_cfg_index(rb_id)  ((uint8_t)(rb_id) - L2_SRB1)
#define drb_cfg_index(rb_id)  ((uint8_t)(rb_id) - L2_DRB_BASE)

#define is_srb_except_srb0(rb_id) (((uint8_t)(rb_id) > L2_SRB0) && ((uint8_t)(rb_id) < L2_DRB_BASE))
#define is_srb_drb_except_srb0(rb_id) (((uint8_t)(rb_id) > L2_SRB0) && ((uint8_t)(rb_id) < L2_ALL_RB))
#define is_srb(rb_id)  (((uint8_t)(rb_id) >= L2_SRB0) && ((uint8_t)(rb_id) < L2_DRB_BASE))
#define is_drb(rb_id)  (((uint8_t)(rb_id) >= L2_DRB_BASE) && ((uint8_t)(rb_id) < L2_ALL_RB))

#ifdef UE_TYPE_NB_IOT
#define is_as_secure_srb(rb_id)  ((uint8_t)(rb_id) == L2_SRB1)
#define BITMAP_ALL_RB_SET  (0x1F)   /* 3 SRBs and 2 DRBs set */
#define BITMAP_ALL_DRB_SET  (0x18)  /* 2 DRBs set */
#else
#define is_as_secure_srb(rb_id)  (((uint8_t)(rb_id) == L2_SRB1) || ((uint8_t)(rb_id) == L2_SRB2))
#define BITMAP_ALL_RB_SET  (0x07FF)  /* 3 SRBs and 8 DRBs set */
#define BITMAP_ALL_DRB_SET  (0x07F8) /* 8 DRBs set */
#endif

/* DRB FSM/Array index positions. */
#define L2_DRB0_IDX    0
#define L2_DRB1_IDX    1
#define L2_INVALID_IDX 0xFF

#define benchmark_delta_log(log_id, layer)
#define benchmark_record_pre_time_func()
#define benchmark_record_start_time_func()

/*
 * Be aware that this enumerated type is used as an index
 * into arrays, so they should not be changed without
 * full understanding.
 */
typedef enum {
    L2_SRB0 = 0,
    L2_SRB1,
#ifdef UE_TYPE_NB_IOT
    L2_SRB1_BIS,
#else
    L2_SRB2,
#endif
    L2_DRB_BASE,
    L2_DRB0 = L2_DRB_BASE,
    L2_DRB1,
#ifndef UE_TYPE_NB_IOT
    L2_DRB2,
    L2_DRB3,
    L2_DRB4,
    L2_DRB5,
    L2_DRB6,
    L2_DRB7,
#endif
    L2_ALL_RB = L2_DRB_BASE + MAX_DRB,
    L2_INVALID_RB
} l2_rb_identity;


/* RLC CFG parameters signalled by L3 (RRC) to both RLC and PDCP. */
typedef enum {
    RLC_UM_DIR_NONE,
    RLC_UM_DIR_UL,
    RLC_UM_DIR_DL,
    RLC_UM_DIR_BI
}rlc_um_direction;
/* RLC UL CFG parameters signalled by L3 (RRC). */
typedef enum {
    RLC_MODE_TM,
    RLC_MODE_AM,
    RLC_MODE_UM
}rlc_mode;

/* RLC CFG parameters signalled by L3 (RRC). */
typedef enum {
    RLC_SN_LENGTH_5_BITS  = 5,
    RLC_SN_LENGTH_10_BITS = 10,
    RLC_SN_LENGTH_16_BITS = 16,
} sn_field_length_t;

/* RLC CFG parameters signalled by L3 (RRC). */
typedef enum {
    RLC_LI_LENGTH_11_BITS = 11,
    RLC_LI_LENGTH_15_BITS = 15,
} li_field_length_t;

/* sn_size only used to indicate sn and state variable, for 16 bit SN field, sn size + 1 need to use u32 */
#if defined(UE_TYPE_NB_IOT)
typedef uint16_t  l2_size; /* l2_size only used to indicate data length, for NB-IoT, u_16 is enough */
typedef uint16_t  sn_size; /* sn_size only used to indicate SN or state variable, for NB-IoT, u_16 is enough */
#else
typedef uint32_t  l2_size; /* l2_size only used to indicate data length, for LTE, u_32 is used as SO could
                              be 16 bits, SO_INVALID value should be 0xFFFFFFFF */
typedef uint32_t  sn_size; /* sn_size only used to indicate SN or state variable, for LTE, u_32 is used as SN
                              could be 16 bits, we wish SN inc and mod instead of overflow */
#endif

typedef struct {
    l2_rb_identity         rb_id;
    rlc_mode               mode;
    sn_field_length_t      sn_field_len;
    li_field_length_t      li_field_len;
} dump_pdu_info_t;

/* Common L2 Helper Functions */
extern void l2_fill_hdr(stack_message_header_t *hdr, stack_layer_t src, stack_layer_t dest, uint32_t msg_id,
                        uint16_t msg_len);
#ifdef UE_TYPE_NB_IOT
nb_iot_nb_category_t l2_common_get_ue_category(void);
void l2_common_set_ue_category(nb_iot_nb_category_t ue_cat);
#endif
void l2_common_dump_rlc_bytes(const uint8_t *payload, l2_size dump_length, l2_size packet_len,
    dump_pdu_info_t *pdu_info, stack_layer_t layer);

bool check_valid_rb_id(l2_rb_identity rb_id);

void l2_common_tx_buffer_len_add(l2_rb_identity rb_id, uint32_t len);
bool l2_common_tx_buffer_len_subtract(l2_rb_identity rb_id, uint32_t len);
void l2_common_tx_buffer_len_reset(l2_rb_identity rb_id);
uint32_t l2_common_tx_buffer_len_get(l2_rb_identity rb_id);

void l2_send_message(stack_message_wrapper_t *wrapper);

void nas_send_messages(stack_message_wrapper_t *wrapper);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif
#endif
