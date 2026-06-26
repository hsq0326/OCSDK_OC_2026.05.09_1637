/************************************************************************************************
 * Copyright (C), 2020-2025, UNIONMAN Tech. Co., Ltd. 
 ************************************************************************************************
 * File Name  : um_wifi_scan_demo.c
 * Abstract   : 
 * Version    : 1.0.0
 * Author     : UM
 * Date       : 2025-09-17
 * Modifies   : [2025-09-17]新增[Author:UM]
************************************************************************************************/
#include <stdio.h>
#include <string.h>
#include "um_wifiscan.h"
#include "um_log.h"
#include "um_sys.h"
#include "um_os.h"


// WiFi scan callback function
static void wifiscan_callback(um_wifi_scan_info_t *param, void *user_param)
{
    (void) user_param;
    UM_LOG_DEBUG("WiFi scan callback, found %d AP(s):\n", param->bssid_number);
    for (int i = 0; i < param->bssid_number; i++) {
        um_wifi_scan_cell_info_t *cell = &param->channel_cell_list[i];
        UM_LOG_DEBUG("AP%d: MAC=%02X:%02X:%02X:%02X:%02X:%02X, RSSI=%d, Channel=%u\n",
            i + 1,
            cell->bssid[0], cell->bssid[1], cell->bssid[2],
            cell->bssid[3], cell->bssid[4], cell->bssid[5],
            cell->rssi, cell->channel_number);
    }
}

int um_wifiscan_demo(void)
{
    // Initialize WiFi scan task
    int ret = 0;
    if (um_wifiscan_task_init() != 0) {
        UM_LOG_DEBUG("WiFi scan task initialization failed!\n");
        return -1;
    }

    // Set scan parameter: max report count to 10
    int max_count = 10;
    if (um_wifiscan_cfg(UM_WIFI_SCAN_CFG_MAX_COUNT, &max_count) != 0) {
        UM_LOG_DEBUG("Set max report count failed!\n");
    }

    // Set scan priority to WiFi high
    um_wifi_scan_priority_e priority = UM_WIFI_SCAN_WIFI_HIGH;
    um_wifiscan_cfg(UM_WIFI_SCAN_CFG_PRIORITY, &priority);

    // Start WiFi scan
    if ((ret = um_wifiscan_start(wifiscan_callback, NULL)) != 0) {
        UM_LOG_DEBUG("WiFi scan start failed! ret = %d\n", ret);
        return -1;
    }

    UM_LOG_DEBUG("WiFi scan started, waiting for callback...\n");
    osDelay(5000);
    um_wifiscan_stop();

    // Query last scan result
    um_wifi_scan_info_t *last_result = NULL;
    if (um_wifiscan_query(&last_result) == 0) {
        UM_LOG_DEBUG("Last scan result: %d AP(s)\n", last_result->bssid_number);
        for (int i = 0; i < last_result->bssid_number; i++) {
            um_wifi_scan_cell_info_t *cell = &last_result->channel_cell_list[i];
            UM_LOG_DEBUG("AP%d: MAC=%02X:%02X:%02X:%02X:%02X:%02X, RSSI=%d, Channel=%u\n",
                i + 1,
                cell->bssid[0], cell->bssid[1], cell->bssid[2],
                cell->bssid[3], cell->bssid[4], cell->bssid[5],
                cell->rssi, cell->channel_number);
        }
    } else {
        UM_LOG_DEBUG("Query scan result failed!\n");
    }

    return 0;
}