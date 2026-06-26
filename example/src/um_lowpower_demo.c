/************************************************************************************************
 * Copyright (C), 2020-2025, UNIONMAN Tech. Co., Ltd. 
 ************************************************************************************************
 * File Name  : um_lowpower_demo.c
 * Abstract   : 
 * Version    : 1.0.0
 * Author     : UM
 * Date       : 2025-09-18
 * Modifies   : [2025-09-18]新增[Author:UM]
************************************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include "um_low_power.h"
#include "um_log.h"
#include "um_os.h"
#include "um_sys.h"

#define CHECK_PM_ID_IS_VETO(UM_PM_ID)  (1 << UM_PM_ID)

void um_lowpower_demo(void)
{
    uint8_t mode = 0;
    uint32_t delay = 5; // 5 seconds

    sleep_mode_init();
    UM_LOG_DEBUG("Sleep mode initialized.\n");

    set_sleep_delay_time(delay);
    UM_LOG_DEBUG("Set sleep delay time to %u ms.\n", delay);

    uint32_t current_delay = get_sleep_delay_time();
    UM_LOG_DEBUG("Current sleep delay time: %u s.\n", current_delay);

    if (um_set_low_power_mode(UM_ALLOW_SLEEP_MODE, 1) == 0) {
        UM_LOG_DEBUG("Set low power mode to 1 successfully.\n");
    } else {
        UM_LOG_DEBUG("Failed to set low power mode.\n");
    }

    if (um_get_low_power_mode(&mode) == 0) {
        UM_LOG_DEBUG("Current low power mode: %u\n", mode);
    } else {
        UM_LOG_DEBUG("Failed to get low power mode.\n");
    }
    uint32_t all_status ;
    int pm_id = UM_PM_ID_ADAPTER;
    int i = 0;
    int count = 40;
    while (i < count) {
        i++;
        all_status = um_pm_veto_get_all_id_status();
        UM_LOG_DEBUG("all_status 0x%X \n", all_status);
        for (pm_id = UM_PM_ID_ADAPTER; pm_id < UM_PM_ID_MAX; pm_id++) {
            if (CHECK_PM_ID_IS_VETO(pm_id) & all_status) {
                UM_LOG_DEBUG("module id %d is veto,cnt is %d ,not allow sleep\n", pm_id, um_pm_veto_get_id_cnt(pm_id));
            }
        }
        osDelay(1000);
    }
    return;
}


