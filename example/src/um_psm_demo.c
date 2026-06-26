#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <errno.h>
#include "um_os.h"
#include "um_sys.h"
#include "um_log.h"
#include "um_ril.h"
#include "um_errno.h"

#define MAX_RETRY_COUNT 30  // 最大重试次数
#define RETRY_INTERVAL_MS 1000  // 重试间隔(毫秒)

static int wait_for_idle_state(void)
{
    int retry_count = 0;
    int32_t cscon_status = 0;
    
    UM_LOG_DEBUG("[PSM Demo] wait for idle state...\n");
    
    while (retry_count < MAX_RETRY_COUNT) {
        // 获取RRC连接状态
        cscon_status = um_ril_get_cscon();
        if (cscon_status == 0) {
            UM_LOG_DEBUG("[PSM Demo] device is in idle state\n");
            return 0;
        } else if (cscon_status == 1) {
            UM_LOG_DEBUG("[PSM Demo] device is in connected state\n");
        } else {
            UM_LOG_DEBUG("[PSM Demo] get connection status failed: %d\n", cscon_status);
        }
        
        retry_count++;
        osDelay(RETRY_INTERVAL_MS); // 等待1秒
    }
    
    UM_LOG_DEBUG("[PSM Demo] wait for idle state timeout\n");
    return -1;
}

void psm_demo_main(void)
{
    // 1. 等待设备进入空闲态
    UM_LOG_DEBUG("1. wait for idle state:\n");
    if (wait_for_idle_state() != 0) {
        UM_LOG_DEBUG("[PSM Demo] wait for idle state failed, cannot set PSM mode\n");
        return;
    }

    UM_LOG_DEBUG("2. get current PSM mode:\n");
    uint16_t current_mode = 0;
    int ret = 0;

    ret = um_get_psm_mode(&current_mode);
    if (ret != UM_ERR_OK) {
        UM_LOG_DEBUG("[PSM Demo] get current PSM mode failed: %d\n", ret);
    }
    UM_LOG_DEBUG("[PSM Demo] current PSM mode: %d\n", current_mode);

    UM_LOG_DEBUG("3. set PSM mode to standard:\n");
    ret = um_set_psm_mode(UM_RIL_PSM_MODE_STANDARD);
    if (ret != UM_ERR_OK) {
        UM_LOG_DEBUG("[PSM Demo] set PSM mode to standard failed: %d\n", ret);
        return;
    }
    UM_LOG_DEBUG("[PSM Demo] set PSM mode to enhanced success\n");

    osDelay(1000);

    UM_LOG_DEBUG("4. get current PSM mode:\n");
    ret = um_get_psm_mode(&current_mode);
    if (ret != UM_ERR_OK) {
        UM_LOG_DEBUG("[PSM Demo] get current PSM mode failed: %d\n", ret);
        return;
    }
    UM_LOG_DEBUG("[PSM Demo] current PSM mode: %d\n", current_mode);
    
    // 5. 等待一段时间后切换到增强型PSM模式
    UM_LOG_DEBUG("5. wait for 5 seconds and switch to enhanced PSM mode...\n");
    osDelay(5000);

    UM_LOG_DEBUG("6. set PSM mode to enhanced:\n");
    ret = um_set_psm_mode(UM_RIL_PSM_MODE_ENHANCED);
    if (ret != UM_ERR_OK) {
        UM_LOG_DEBUG("[PSM Demo] set PSM mode to enhanced failed: %d\n", ret);
        return;
    }
    UM_LOG_DEBUG("[PSM Demo] set PSM mode to enhanced success\n");

    osDelay(1000);

    UM_LOG_DEBUG("7. get current PSM mode:\n");
    ret = um_get_psm_mode(&current_mode);
    if (ret != UM_ERR_OK) {
        UM_LOG_DEBUG("[PSM Demo] get current PSM mode failed: %d\n", ret);
        return;
    }
    UM_LOG_DEBUG("[PSM Demo] current PSM mode: %d\n", current_mode);
    UM_LOG_DEBUG("=== PSM mode demo end ===\n");
}

void um_psm_demo(void)
{
    um_cereg_state_t cereg;
    int32_t ret;
    
    while(1) {
        // 获取驻网状态
        ret = um_ril_get_cereg_state(&cereg);
        if(ret != UM_ERR_OK) {
            UM_LOG_DEBUG("um_ril_get_cereg_state failed, ret: %d\n", ret);
            osDelay(1000);
            continue;
        }

        // 判断是否已驻网(本地网络或漫游网络)
        if(cereg.state == UM_RIL_CEREG_REGISTERED_HOME || 
           cereg.state == UM_RIL_CEREG_REGISTERED_ROAMING) {
            UM_LOG_DEBUG("device is registered\n");
            psm_demo_main();
            break;
        } else {
            UM_LOG_DEBUG("device is not registered, state: %d\n", cereg.state);
        }

        // 延时1秒后继续检测
        osDelay(1000);
    }
}