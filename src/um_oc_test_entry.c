#include <string.h>
#include <stdio.h>
#include "um_sys.h"
#include "um_errno.h"
#include "um_os.h"
#include "securec.h"
#include "um_ril.h"

#include "um_oc_test_entry.h"
#include "um_sys_demo.h"
#include "um_ril_demo.h"
#include "um_gpio_demo.h"
#include "um_file_demo.h"
#include "um_adc_demo.h"
#include "um_sys_demo.h"
#include "um_i2c_demo.h"
#include "um_rtc_demo.h"
#include "um_spi_demo.h"
#include "um_spi_flash_demo.h"
#include "um_lowpower_demo.h"
#include "um_virtual_cmd_demo.h"
#include "um_uart_demo.h"
#include "um_usb_demo.h"
#include "um_file_demo.h"
#include "um_nv_demo.h"
#include "um_wifiscan_demo.h"
#include "um_cell_demo.h"
#include "um_upgrade_demo.h"
#include "um_audio_demo.h"


#ifndef unused
#define unused(var) do { (void)(var); } while (0)
#endif

extern void um_gnss_demo(void);
extern int um_pwm_demo_main(void);
extern void um_psm_demo(void);
extern int tcp_client_demo(void);
extern int udp_client_demo(void);
extern void um_ssl_demo(void);
extern int um_http_demo(void);
extern void um_mqtt_demo(void);
extern void um_ntp_demo(void);
extern void um_sms_demo(void);

/* 全部打开的话 H9 模组需要减小文件系统大小，否则编译不过 */
void um_oc_test_entry_process(void *args)
{
    int32_t test_id = (int32_t)(uintptr_t)args;
    switch(test_id) {
        case UM_ADC_TESTDEMO:
            um_adc_demo_main();
            break;
/*
        case UM_GNSS_TESTDEMO:
            um_gnss_demo();
            break;
*/
        case UM_GPIO_TESTDEMO:
            um_gpio_demo_main();
            break;
        case UM_I2C_TESTDEMO:
            um_i2c_demo_main();
            break;
        case UM_PWM_TESTDEMO:
            um_pwm_demo_main();
            break;
        case UM_RTC_TESTDEMO:
            um_rtc_demo();
            break;
        case UM_SPI_TESTDEMO:
            um_spi_demo_main();
            break;
#ifdef CFG_UM_EXTERNAL_SPI_FLASH_ENABLE
        case UM_SPIFLASH_TESTDEMO:
            um_spi_flash_demo();
            break;
#endif
        case UM_SYS_TESTDEMO:
            um_sys_demo();
            break;
        case UM_LOWPOWER_TESTDEMO:
            um_lowpower_demo();
            break;
        case UM_RIL_TESTDEMO:
            um_ril_demo();
            break;
#ifdef CFG_UM_VIRTUAL_CMD_ENABLE
        case UM_VIRTUAL_CMD_TESTDEMO:
            um_virtual_cmd_demo();
            break;
#endif
/*
        case UM_UART_TESTDEMO:
            um_uart_demo();
            break;
        case UM_USB_TESTDEMO:
            um_usb_demo1();
            break;
        case UM_FILE_TESTDEMO:
            um_file_demo_main();
            break;
*/
        case UM_NV_TESTDEMO:
            um_nv_demo();
            break;
#ifdef CFG_WIFI_SCAN_ENABLE
        case UM_WIFISCAN_TESTDEMO:
            um_wifiscan_demo();
            break;
#endif
        case UM_PSM_TESTDEMO:
            um_psm_demo();
            break;
        case UM_CELL_TESTDEMO:
            um_cell_demo();
            break;
        case UM_TCP_TESTDEMO:
            tcp_client_demo();
            break;
        case UM_UDP_TESTDEMO:
            udp_client_demo();
            break;
#ifdef CFG_SSL_ENABLE
        case UM_SSL_TESTDEMO:
            um_ssl_demo();
            break;
#endif
        case UM_HTTP_TESTDEMO:
            um_http_demo();
            break;
        case UM_MQTT_TESTDEMO:
            um_mqtt_demo();
            break;
        case UM_NTP_TESTDEMO:
            um_ntp_demo();
            break;
        case UM_UPGRADE_TESTDEMO:
            um_upgrade_demo();
            break;
#ifdef ENABLE_SMS
        case UM_SMS_TESTDEMO:
            um_sms_demo();
            break;
#endif
        default:
            break;
    }
    return;

}

void um_creat_test_entry_task(const char *task_name, uint16_t        priority, uint32_t stack_size, int32_t test_id)
{
    osThreadAttr_t attr;
    memset(&attr, 0, sizeof(osThreadAttr_t));
    attr.name = task_name;
    attr.stack_size = stack_size;
    attr.priority = priority;
    osThreadNew(um_oc_test_entry_process, (void*)(uintptr_t)test_id, &attr);
    return;
}

#ifndef UM_OC_TEST_SUPPORT
int32_t um_oc_test_entry(int32_t test_id)
{
    unused(test_id);
    return -1;
}
#else
int32_t um_oc_test_entry(int32_t test_id)
{
    int32_t ret = 0;
    switch(test_id) {
        case UM_ADC_TESTDEMO:
            um_creat_test_entry_task("um_adctest", osPriorityBelowNormal, 2048, test_id);
            break;
/*
        case UM_GNSS_TESTDEMO:
            um_creat_test_entry_task("um_gnsstest", osPriorityBelowNormal, 4096, test_id);
            break;
*/
        case UM_GPIO_TESTDEMO:
            um_creat_test_entry_task("um_gpiotest", osPriorityBelowNormal, 2048, test_id);
            break;
        case UM_I2C_TESTDEMO:
            um_creat_test_entry_task("um_i2ctest", osPriorityBelowNormal, 2048, test_id);
            break;
        case UM_PWM_TESTDEMO:
            um_creat_test_entry_task("um_pwmtest", osPriorityBelowNormal, 2048, test_id);
            break;
        case UM_RTC_TESTDEMO:
            um_creat_test_entry_task("um_rtctest", osPriorityBelowNormal, 2048, test_id);
            break;
        case UM_SPI_TESTDEMO:
            um_creat_test_entry_task("um_spitest", osPriorityBelowNormal, 2048, test_id);
            break;
#ifdef CFG_UM_EXTERNAL_SPI_FLASH_ENABLE
        case UM_SPIFLASH_TESTDEMO:
            um_creat_test_entry_task("um_spiflash_test", osPriorityBelowNormal, 2048, test_id);
            break;
#endif
        case UM_SYS_TESTDEMO:
            um_creat_test_entry_task("um_systest", osPriorityBelowNormal, 2048, test_id);
            break;
        case UM_LOWPOWER_TESTDEMO:
            um_creat_test_entry_task("um_lowpowertest", osPriorityBelowNormal, 2048, test_id);
            break;
        case UM_RIL_TESTDEMO:
            um_creat_test_entry_task("um_riltest", osPriorityBelowNormal, 2048, test_id);
            break;
#ifdef CFG_UM_VIRTUAL_CMD_ENABLE
        case UM_VIRTUAL_CMD_TESTDEMO:
            um_creat_test_entry_task("um_vattest", osPriorityBelowNormal, 2048, test_id);
            break;
#endif
/*
        case UM_UART_TESTDEMO:
            um_creat_test_entry_task("um_uarttest", osPriorityBelowNormal, 2048, test_id);
            break;
        case UM_USB_TESTDEMO:
            um_creat_test_entry_task("um_usbtest", osPriorityBelowNormal, 2048, test_id);
            break;
        case UM_FILE_TESTDEMO:
            um_creat_test_entry_task("um_filetest", osPriorityBelowNormal, 4096, test_id);
            break;
 */
        case UM_NV_TESTDEMO:
            um_creat_test_entry_task("um_nvtest", osPriorityBelowNormal, 2048, test_id);
            break;
#ifdef CFG_WIFI_SCAN_ENABLE
        case UM_WIFISCAN_TESTDEMO:
            um_creat_test_entry_task("um_wifiscantest", osPriorityBelowNormal, 2048, test_id);
            break;
#endif
        case UM_PSM_TESTDEMO:
            um_creat_test_entry_task("um_psmtest", osPriorityBelowNormal, 2048, test_id);
            break;
        case UM_CELL_TESTDEMO:
            um_creat_test_entry_task("um_celltest", osPriorityBelowNormal, 2048, test_id);
            break;
        case UM_TCP_TESTDEMO:
            um_creat_test_entry_task("um_tcptest", osPriorityBelowNormal, 4096, test_id);
            break;
        case UM_UDP_TESTDEMO:
            um_creat_test_entry_task("um_udptest", osPriorityBelowNormal, 4096, test_id);
            break;
#ifdef CFG_SSL_ENABLE
        case UM_SSL_TESTDEMO:
            um_creat_test_entry_task("um_ssltest", osPriorityBelowNormal, 4096, test_id);
            break;
#endif
        case UM_HTTP_TESTDEMO:
            um_creat_test_entry_task("um_httptest", osPriorityBelowNormal, 4096, test_id);
            break;
        case UM_MQTT_TESTDEMO:
            um_creat_test_entry_task("um_mqtttest", osPriorityBelowNormal, 4096, test_id);
            break;
        case UM_NTP_TESTDEMO:
            um_creat_test_entry_task("um_ntptest", osPriorityBelowNormal, 4096, test_id);
            break;
        case UM_UPGRADE_TESTDEMO:
            um_creat_test_entry_task("um_upgradetest", osPriorityBelowNormal, 4096, test_id);
            break;
#ifdef ENABLE_SMS
        case UM_SMS_TESTDEMO:
            um_creat_test_entry_task("um_smstest", osPriorityBelowNormal, 4096, test_id);
            break;
#endif
        default:
            ret = -1;
            break;
    }
    return ret;
}
#endif

