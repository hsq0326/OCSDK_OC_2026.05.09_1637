/*
  * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: USIM 定时器处理
 * Author:
 * Create: 2023-10-19
 */

#ifndef USIM_VSIM_ADAPT_H
#define USIM_VSIM_ADAPT_H

#include "soc_types.h"
#include "soc_ret.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

typedef uint32_t (*vsim_apdu_handler)(const uint8_t *cmd, uint16_t cmd_len, uint8_t *rsp, uint16_t *rsp_len);

typedef enum {
    VSIM_TYPE_PSIM  = 0,   /* 物理卡 */
    VSIM_TYPE_VSIM,        /* 虚拟卡 */
    VSIM_TYPE_BUTT,
} vsim_type_enum;

typedef struct {
    vsim_type_enum            sim_type;
    vsim_apdu_handler         apdu_handler;
} vsim_type_info_str;

soc_ret uapi_get_vsim_sim_type_info(uint8_t usim_id, vsim_type_info_str *sim_type_info);
soc_ret uapi_get_vsim_sim_type(uint8_t usim_id, vsim_type_enum *sim_type);
soc_ret uapi_set_vsim_sim_type(uint8_t usim_id, vsim_type_enum sim_type, const vsim_apdu_handler handler);
vsim_type_enum usim_get_current_card_sim_type(void);
vsim_type_info_str *usim_get_current_card_sim_type_info(void);

extern void at_send_usim_check_status_ind_msg(bool pwr_status, bool switch_card_slot);
extern bool at_is_switch_off_state(void);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif
