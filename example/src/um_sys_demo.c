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
#include "um_errno.h"


void um_sys_demo(void)
{   
    UM_LOG_DEBUG("=== UM System API Demo ===\n");
    
    // 1. 查询设备型号信息 (AT+CGMM)
    char cgmm[UM_CGMM_LEN] = {0};
    if (um_sys_get_cgmm(cgmm, UM_CGMM_LEN) == UM_ERR_OK) {
        UM_LOG_DEBUG("Device Model (CGMM): %s len=%d\n", cgmm, strlen(cgmm));
    } else {
        UM_LOG_DEBUG("Get device model failed\n");
    }
    
    // 2. 查询制造商信息 (AT+CGMI)
    char cgmi[UM_CGMI_LEN] = {0};
    if (um_sys_get_cgmi(cgmi, UM_CGMI_LEN) == UM_ERR_OK) {
        UM_LOG_DEBUG("Manufacturer (CGMI): %s len=%d\n", cgmi, strlen(cgmi));
    } else {
        UM_LOG_DEBUG("Get manufacturer failed\n");
    }
    
    // 3. 查询设备IMEI
    char imei[UM_IMEI_LEN] = {0};
    if (um_sys_get_imei(imei, UM_IMEI_LEN) == UM_ERR_OK) {
        UM_LOG_DEBUG("IMEI: %s len=%d\n", imei, strlen(imei));
    } else {
        UM_LOG_DEBUG("Get IMEI failed\n");
    }
    
    // 6. 查询设备序列号
    char sn[UM_SN_LEN + 1] = {0};
    if (um_sys_get_sn(sn, UM_SN_LEN + 1) == UM_ERR_OK) {
        UM_LOG_DEBUG("Serial Number: %s len=%d\n", sn, strlen(sn));
    } else {
        UM_LOG_DEBUG("Get serial number failed\n");
    }
    
    // 7. 查询SDK版本信息
    char sdk_ver[UM_VER_LEN] = {0};
    if (um_sys_get_sdk_ver(sdk_ver, UM_VER_LEN) == UM_ERR_OK) {
        UM_LOG_DEBUG("SDK Version: %s len=%d\n", sdk_ver, strlen(sdk_ver));
    } else {
        UM_LOG_DEBUG("Get SDK version failed\n");
    }
    
    // 11. 测试断言功能
    UM_LOG_DEBUG("Testing assertion (should pass): ");
    um_assert(true);
    UM_LOG_DEBUG("PASS\n");
    
    UM_LOG_DEBUG("Testing assertion (should fail): ");
    // um_assert(false); // 注释掉，避免系统崩溃
    
    UM_LOG_DEBUG("=== Demo completed ===\n\n");
}



