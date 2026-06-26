/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_RPM_H
#define HI2131_L3_NAS_RPM_H

#include "nas_public.h"
#include "soc_ue_etypes.h"
#include "eutra_time.h"
#include "stack_message.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

typedef enum {
    RPM_LR_1 = 0,  // 更新c_br_1
    RPM_LR_2,      // 更新c_r_1
    RPM_LR_3,      // 更新c_pdn
    RPM_NUM_LR
} rpm_lr_type; // 维测信息更新类型，用于更新rpm counters

typedef enum {
    RPM_FX_1 = 0,    // ESM用RPM控制，收到"Temporary" SM Reject后创建
    RPM_FX_2,        // ESM用RPM控制，收到"Permanent" SM Reject后创建
    RPM_FX_3,        // ESM用RPM控制，no response to PDN CONNECTIVITY REQUEST (T3482 expiry)后创建
    RPM_FX_4,        // ESM用RPM控制，EPS bearer context deactivated (PDN Disconnect Request sent or Detach)后创建
    RPM_NUM_FX,      // 计数标识，考虑可删
    RPM_FX_INVALID,  // 计数标识，考虑可删
    
    RPM_N1,    // 用于创建EMM控制类型RPM,被永久rej后，限制指定时间内的重启次数
    RPM_T1     // 不用于创建实例，仅用于更新LR counter
} rpm_ctrl_type;  // rpm控制类型
typedef struct {
    rpm_ctrl_type ctrl_type;   // 控制类型
    uint8_t       max_count;   // 允许操作的最大次数，超过该值后触发操作限制
    uint8_t       cur_count;   // 当前控制次数
    nb_iot_timer  timer;       // 计数器，超时后，清空当前控制次数
} rpm_ctrl_inst;

typedef struct {
    ms               duration;    /* timer duration (LR-x hours) 控制计数器时长 */
    nb_iot_timer     timer;       /* timer for LR-x */
} rpm_leak_rate_timer;

typedef struct {
    stack_msg_id msg_id;
    ms           duration;
} rpm_timer_info;

void rpm_start_lr_timer(rpm_leak_rate_timer *lr_timer, stack_msg_id msg_id);

#ifdef __cplusplus
    #if __cplusplus
            }
    #endif
#endif

#endif

