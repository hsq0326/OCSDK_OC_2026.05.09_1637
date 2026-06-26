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
#include "um_usb.h"

#ifndef unused
#define unused(var) do { (void)(var); } while (0)
#endif

#define UM_USB_DEBUG(fmt, args...) do { UM_LOG_DEBUG("[um_usb] "fmt, ##args); UM_LOG_DEBUG("\r\n");} while(0)

void um_usb_rx_callback_test(uint8_t *data, uint32_t length)
{
    uint8_t buf[100] = {0x0};
    int len = 0;
    len = snprintf((char *)buf, sizeof(buf) - 1, "\r\num_usb_rx_callback_test recv len %d ,data is ", length);
    um_usb_send_data_2usbcom(buf, len);
    um_usb_send_data_2usbcom(data, length);
}

void um_usb_status_callback_test(int32_t evt)
{
    UM_USB_DEBUG("um_usb_status_callback_test evt %d", evt);
}

void um_usb_demo1(void)
{
    int32_t ret = 0;
    int32_t usb_status;
    UM_USB_DEBUG("um_usb_demo1 begin");
    ret = um_usb_init_usbcom();
    UM_USB_DEBUG("um_usb_init_usbcom ret %d", ret);
    um_usb_register_status_cb(um_usb_status_callback_test);
    usb_status = um_usb_get_status();
    UM_USB_DEBUG("um_usb_get_status %d", usb_status);
    UM_USB_DEBUG("um_usb_get_usbcom_init_status ret %d", um_usb_get_usbcom_init_status());
    um_usb_set_usbcom_rx_callback(um_usb_rx_callback_test);
    osDelay(3000);

    usb_status = um_usb_get_status();
    UM_USB_DEBUG("um_usb_get_status %d", usb_status);

    return;
}

