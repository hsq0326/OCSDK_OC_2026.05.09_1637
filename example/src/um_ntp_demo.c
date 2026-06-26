/************************************************************************************************
 * Copyright (C), 2020-2025, UNIONMAN Tech. Co., Ltd. 
 ************************************************************************************************
 * File Name  : um_ntp_demo.c
 * Abstract   : 
 * Version    : 1.0.0
 * Author     : UM
 * Date       : 2025-09-23
 * Modifies   : [2025-09-23]新增[Author:UM]
************************************************************************************************/
#include <stdint.h>
#include <stdlib.h>
#include "um_ntp.h"
#include "um_rtc.h"
#include "um_log.h"
#include "um_sys.h"

#define MIP_RSP_BUF_LEN 64
static void um_ntp_event_callback_func(int result, int64_t tick)
{
    int64_t current_time_ms = tick;
    uint64_t current_time = 0;
    int ret = 0;

    if(UM_ERR_OK == result)
    {
        if(0 == current_time_ms)
        {
            UM_LOG_DEBUG("ntp get time fail");
        }
        else
        {
            current_time = current_time_ms / 1000;
            ret = um_rtc_set_current_time(current_time);
            if(!ret)
            {
                UM_LOG_DEBUG("ntp set success");
                return;
            }
            UM_LOG_DEBUG("ntp set fail");
        }
    }
    else
    {
        UM_LOG_DEBUG("ntp sync fail result=%d", result);
    }
}

void um_ntp_demo(void)
{
    UM_NTP_CONFIG_S ntp_config = 
    {
        .server = "ntp1.aliyun.com",
        .port = 123,
        .timeout = 20,
        .sync = 1,
        .pdp_id = 1,
    };
    um_ntp_set_config(ntp_config);

    ntp_config = get_ntp_config();
    UM_LOG_DEBUG("server:%s, port:%d, timeout:%d sync:%d, pdp_id:%d", ntp_config.server, ntp_config.port, \
                    ntp_config.timeout, ntp_config.sync, ntp_config.pdp_id);
    um_ntp_set_reg_event_callback(um_ntp_event_callback_func);

    um_ntp();
    
}

