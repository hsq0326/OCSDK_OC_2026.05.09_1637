/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2021-2021. All rights reserved.
 * Description: Linx_132 Machine timer config for LiteOS
 * Author: 
 * Create: 2024-5-25
 */

#ifndef __TICK_TIMER_H__
#define __TICK_TIMER_H__

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

typedef VOID (*LOWPOWERTIMEHOOK)(VOID);
/**
 * @ingroup  los_task
 * @brief Register a hook to enter lowpower framework process.
 *
 * @par Description:
 * This API is used to register lowpower framework entry function.
 *
 * @attention None.
 *
 * @param  hook [IN] The lowpower framework hook.
 *
 * @retval None.
 */
void lowpower_timer_hookreg(LOWPOWERTIMEHOOK hook);

void machine_timer_reister_addr(uintptr_t addr);


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
