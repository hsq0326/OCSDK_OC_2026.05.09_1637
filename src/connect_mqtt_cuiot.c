#include "connect_mqtt_cuiot.h"
#include "device_config.h"
#include "pcf8563.h"
#include "user.h"
#include <stdint.h>
#include <stdlib.h>
#include "um_ntp.h"
#include "um_os.h"

static void um_ntp_event_callback_func(int result, int64_t tick)
{
    int64_t current_time_ms = tick;
    uint64_t current_time = 0;
    struct tm *t2;
    uint8_t new_time[7];
    // int ret = 0;

    if(UM_ERR_OK == result)
    {
        if(0 == current_time_ms)
        {
            UM_DEBUG("ntp get time fail");
        }
        else
        {
            current_time = current_time_ms / 1000;
            UM_DEBUG("current_time:%llu", current_time);
            time_t  timestamp = current_time;
            t2 = localtime(&timestamp);//根据系统时区，转换为时区的时间
            copy_time_funtion(new_time, t2);
            #if (DEBUG)
            UM_DEBUG("new_time: ");
            for(int i=0;i<7;i++)
                UM_DEBUG("%d ", new_time[i]);
            UM_DEBUG("\n");
            #endif
            rtc_set_time_pcf8563(new_time,true);
            // if(!ret)
            // {
            //     UM_DEBUG("ntp set success");
            //     return;
            // }
            // UM_DEBUG("ntp set fail");
        }
    }
    else
    {
        UM_DEBUG("ntp sync fail result=%d", result);
    }
}

void ntp_test(void)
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
    UM_DEBUG("server:%s, port:%d, timeout:%d sync:%d, pdp_id:%d", ntp_config.server, ntp_config.port, \
                    ntp_config.timeout, ntp_config.sync, ntp_config.pdp_id);
    um_ntp_set_reg_event_callback(um_ntp_event_callback_func);
    
    um_ntp();
}

void cuiot_connect_loop(void)
{
    
    return ;
}
/*
* 创建comm轮询任务
*/
static osThreadId_t s_um_cuiot_connect_taskid = NULL;
void cuiot_connect_init(void)
{
    osThreadAttr_t attr;
    memset(&attr, 0, sizeof(osThreadAttr_t));
    attr.name = "comm_connect_loop";
    attr.stack_size = 4096+4096;
    attr.priority = osPriorityNormal;
    s_um_cuiot_connect_taskid = osThreadNew((osThreadFunc_t)cuiot_connect_loop, 0, &attr);
    if(!s_um_cuiot_connect_taskid) {
                UM_DEBUG("creat s_um_cuiot_connect_taskid failed!");
                return ;
            }
    return;
}

