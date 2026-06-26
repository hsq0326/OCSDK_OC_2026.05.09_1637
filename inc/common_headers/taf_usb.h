/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: xxx
 * Author:
 * Create:
 */

#ifndef TAF_USB_H
#define TAF_USB_H

#include "f_eth.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

typedef void (*usb_register_usb_eth_ops_callback)(usb_eth_ops_callback callback);
typedef int (*usb_feth_init_ops)(struct usb_eth_operations *ops);
typedef int (*usb_feth_change_connect_status)(bool connect);
typedef uint8_t (*usb_feth_get_ndis_type)(void);
typedef int (*usb_feth_get_usb_type)(void);
typedef void (*usb_feth_send_data)(const uint8_t *buf[], uint32_t buflen[], uint32_t buf_num, void *param);
typedef bool (*usb_device_is_suspend)(void);
typedef void (*usb_ndis_dl_handle_callback)(uint8_t *ptr, uint16_t len);
typedef struct {
    usb_register_usb_eth_ops_callback   usb_eth_ops_callback;
    usb_feth_init_ops                   init_ops;
    usb_feth_change_connect_status      change_connect_status;
    usb_feth_get_ndis_type              get_ndis_type;
    usb_feth_get_usb_type               get_usb_type;
    usb_feth_send_data                  send_data;
    usb_device_is_suspend               usb_is_suspend;
    usb_ndis_dl_handle_callback         ndis_dl_handle_callback;
} usb_ndis_callback;

bool taf_check_ndis_ppp_is_dialing_state(void);
void taf_ndis_set_mode(uint8_t mode);
void taf_ndis_set_dial_mode(uint8_t mode);
void taf_ndis_usb_reg_cb_init(usb_register_usb_eth_ops_callback usb_eth_ops_callback, usb_feth_init_ops init_ops,
    usb_feth_change_connect_status change_connect_status, usb_feth_get_ndis_type get_ndis_type,
    usb_feth_get_usb_type get_usb_type, usb_feth_send_data send_data, usb_device_is_suspend usb_is_suspend);
void taf_usb_notify_ndis_proc(uint8_t usb_state);
void uapi_ndis_register_dl_handle_callback(usb_ndis_dl_handle_callback ndis_dl_handle_callback);
#ifdef SUPPORT_PPP
void ppp_usb_deinit_notify(void);
void taf_ppp_set_dial_mode(uint8_t mode);
#endif

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif


#endif
