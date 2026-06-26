
/**
 * @file um_usb.h
 * @brief USB接口管理头文件
 * @details 提供USB状态检测、事件通知等功能的API接口
 * @version 1.0
 * @date 2025-07-07
 * @author unionman IOT
 *
 * @note 当前版本特性：
 *       - 支持USB连接状态检测
 *       - 支持USB事件通知回调
 *       - 支持USB插拔事件处理
 *
 * @copyright Copyright (c) 2025
 */

#ifndef __UM_USB_H__
#define __UM_USB_H__

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "um_errno.h"

/**
 * @defgroup USB_CONSTANTS USB常量定义
 * @{
 */
#define UM_USB_EVT_INSERT   1   /*!< USB插入事件 */
#define UM_USB_EVT_REMOVE   0   /*!< USB移除事件 */

#define UM_USB_USE_REMOTE_WAKEUP 0 /*!< USB使用默认的远程唤醒 */

/**
 * @defgroup USB_TYPES USB类型定义
 * @{
 */

typedef enum {
    UM_USB_NDIS_STICK_MODE = 0,     /*!< stick 模式拨号 */
    UM_USB_NDIS_E5_MODE = 1,        /*!< E5 模式拨号 */
} um_usb_ndis_dial_mode_e;

typedef enum {
    UM_USB_RNDIS_NET_CARD     = 0x0,        /*!< AT+LOG+RNDIS */
    UM_USB_ECM_NET_CARD       = 0x1,        /*!< AT+LOG+ECM */
    UM_USB_PPP_NET_CARD       = 0x2,        /*!< AT+LOG+PPP */
    UM_USB_PPP_RNDIS_NET_CARD = 0x3,        /*!< AT+PPP+RNDIS */
    UM_USB_PPP_ECM_NET_CARD   = 0x4,        /*!< AT+PPP+ECM */
    UM_USB_NET_CARD_MAX
} um_usb_net_card_type_e;

typedef struct {
    uint8_t remote_wakeup_type;       /*!< 远程唤醒*/
    uint8_t ndis_dial_type;           /*!< 拨号模式*/
    uint8_t net_card_type;            /*!< 网卡类型*/
} um_usb_mode_cfg_t;

/**
 * @brief USB状态变化回调函数类型
 * @param[in] evt USB事件类型，参见 UM_USB_EVT_xxx 定义
 */
typedef void (*um_usb_status_cb)(int32_t evt);

/**
 * @brief 接收usb虚拟com 的数据回调
 * @param[in] data 接收到的数据
 * @param[in] length 数据的长度
 */
typedef void (*um_usbcom_rx_callback)(uint8_t *data, uint32_t length);
/** @} */

/**
 * @defgroup USB_FUNCTIONS USB函数接口
 * @{
 */

#ifdef __cplusplus
#define EXTERN extern "C"
extern "C"
{
#else
#define EXTERN extern
#endif

/**
 * @brief 注册USB状态变化回调
 * @details 注册回调函数以接收USB连接状态变化通知
 *
 * @param[in] status_cb 状态变化回调函数，可以为NULL表示取消注册
 *
 * @note 只能注册一个回调函数，新的注册会覆盖旧的
 * @note 传入NULL可以取消回调注册
 *
 */
EXTERN void um_usb_register_status_cb(um_usb_status_cb status_cb);

/**
 * @brief 获取USB连接状态
 * @details 获取当前USB的连接状态
 *
 * @return USB连接状态
 *
 * @note 返回值表示当前USB的连接状态
 *

 */
EXTERN int32_t um_usb_get_status(void);

#ifdef CFG_UM_OC_ENABLE

/**
 * @brief 初始usb com 口功能
 * @details 初始usb com 口功能
 *
 * @return 操作结果 参见 um_err_code_e 
 *
 * @note 返回值表示当前USB COM 口是否初始化成功
 *
 */
EXTERN int32_t um_usb_init_usbcom(void);

/**
 * @brief 去初始usb com 口功能
 * @details 去初始usb com 口功能
 *
 * @return 操作结果 参见 um_err_code_e 
 *
 * @note 返回值表示当前USB COM 口是否去初始化成功
 *
 */
EXTERN int32_t um_usb_deinit_usbcom(void);

/**
 * @brief 获取初始化usb com 口的结果
 * @details 获取初始化usb com 口的结果
 *
 * @return 操作结果 0 失败，1 成功
 *
 * @note 返回值表示当前USB COM 口是否初始化成功
 *
 */
EXTERN uint32_t um_usb_get_usbcom_init_status(void);

/**
 * @brief 设置 usb com 口的rx 回调
 * @details 设置 usb com 口的rx 回调
 *
 * @param[in] callback 接收数据的回调函数
 *
 * @note 
 *
 */
EXTERN void um_usb_set_usbcom_rx_callback(um_usbcom_rx_callback callback);

/**
 * @brief 获取 usb com 口的rx 回调
 * @details 获取 um_usb_set_usbcom_rx_callback 设置的回调
 *
 * @return 回调函数
 * @note 
 *
 */
EXTERN um_usbcom_rx_callback um_usb_get_usbcom_rx_callback(void);

/**
 * @brief 往 usb com 口发送数据
 * @details 往 usb com 口发送数据
 *
 * @param[in] data 发送的数据
 * @param[in] length 发送数据的长度
 *
 * @return 操作结果 < 0 出错，>=0 发送的数据长度
 * @note 
 *
 */
EXTERN int32_t um_usb_send_data_2usbcom(uint8_t *data, uint32_t length);

/**
 * @brief 获取usb 模式配置
 * @details 获取usb 模式配置
 *
 * @param[out] cfg usb模式配置
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @note 
 *
 */
EXTERN int32_t um_get_usb_config(um_usb_mode_cfg_t *cfg);

/**
 * @brief 设置usb 模式配置
 * @details 设置usb 模式配置
 *
 * @param[in] cfg usb模式配置
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @note 掉电保存,保存在 NV 中
 *
 */
EXTERN int32_t um_set_usb_config(um_usb_mode_cfg_t *cfg);

#endif /* CFG_UM_OC_ENABLE */

/** @} */

#undef EXTERN
#ifdef __cplusplus
}
#endif

#endif /* __UM_USB_H__ */

/**
 * @}
 */
