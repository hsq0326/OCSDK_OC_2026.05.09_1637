#ifndef __UM_OC_TEST_ENTRY__
#define __UM_OC_TEST_ENTRY__

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "stdint.h"

typedef enum {
    /* 模块基础测试 (0-99) */
    UM_TEST_ID_NONE = 0,                    /* 0 - 无示例 */
    UM_ADC_TESTDEMO = 1,                    /* 1 - ADC示例 */
    UM_GNSS_TESTDEMO = 2,                   /* 2 - GNSS示例 */
    UM_GPIO_TESTDEMO = 3,                   /* 3 - GPIO示例 */
    UM_I2C_TESTDEMO = 4,                    /* 4 - I2C示例 */
    UM_PWM_TESTDEMO = 5,                    /* 5 - PWM示例 */
    UM_RTC_TESTDEMO = 6,                    /* 6 - RTC示例 */
    UM_SPI_TESTDEMO = 7,                    /* 7 - SPI示例 */
    UM_SPIFLASH_TESTDEMO = 8,               /* 8 - SPI FLASH示例 */
    UM_SYS_TESTDEMO = 9,                    /* 9 - 系统接口示例 */
    UM_LOWPOWER_TESTDEMO = 10,              /* 10 - 低功耗示例 */
    UM_RIL_TESTDEMO = 11,                   /* 11 - 网络模块示例 */
    UM_VIRTUAL_CMD_TESTDEMO = 12,           /* 12 - 虚拟AT示例 */
    UM_UART_TESTDEMO = 13,                  /* 13 - UART示例 */
    UM_USB_TESTDEMO = 14,                   /* 14 - USB示例 */
    UM_FILE_TESTDEMO = 15,                  /* 15 - FILE示例 */
    UM_NV_TESTDEMO = 16,                    /* 16 - NV示例 */
    UM_WIFISCAN_TESTDEMO = 17,              /* 17 - WIFISCAN示例 */
    UM_PSM_TESTDEMO = 18,                   /* 18 - PSM示例 */
    UM_CELL_TESTDEMO = 19,                  /* 19 - 小区信息示例 */
    UM_TCP_TESTDEMO = 20,                   /* 20 - TCP示例 */
    UM_UDP_TESTDEMO = 21,                   /* 21 - UDP示例 */
    UM_SSL_TESTDEMO = 22,                   /* 22 - SSL示例 */
    UM_HTTP_TESTDEMO = 23,                  /* 23 - HTTP示例 */
    UM_MQTT_TESTDEMO = 24,                  /* 24 - MQTT示例 */
    UM_NTP_TESTDEMO = 25,                   /* 25 - NTP示例 */

    UM_UPGRADE_TESTDEMO = 40,               /* 40 - 升级示例 */
    UM_SMS_TESTDEMO = 41,                   /* 41 - 短信示例 */
    UM_AUDIO_TESTDEMO = 42,                 /* 42 - 音频示例 */

} um_oc_demo_e;

//#define UM_OC_TEST_SUPPORT 1   /* 去掉注释,就是打开测试代码 */

int32_t um_oc_test_entry(int32_t test_id);

#endif /* __UM_OC_TEST_ENTRY__ */
