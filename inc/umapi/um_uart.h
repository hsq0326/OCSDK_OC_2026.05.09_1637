
/**
 * @file um_uart.h
 * @brief UART (Universal Asynchronous Receiver/Transmitter) 串口通信接口头文件
 * @details 提供UART串口通信、流控制、事件处理等功能的API接口
 * @version 1.0
 * @date 2025-07-07
 * @author unionman IOT
 *
 * @note 当前版本特性：
 *       - 支持3个UART设备(UART0, UART1, UART2)
 *       - 支持多种波特率配置
 *       - 支持硬件流控制(仅主串口)
 *       - 支持低功耗串口模式
 *       - 支持事件回调机制
 *
 * @copyright Copyright (c) 2025
 */

#ifndef __UM_UART_H__
#define __UM_UART_H__

#include <stdint.h>
#include <stdbool.h>
#include "um_errno.h"


/**
 * @defgroup UART_BAUDRATES UART波特率定义
 * @{
 */
#define    UM_UART_BAUDRATE_300         (300U)      /*!< 波特率: 300 */
#define    UM_UART_BAUDRATE_600         (600U)      /*!< 波特率: 600 */
#define    UM_UART_BAUDRATE_1200        (1200U)     /*!< 波特率: 1200 */
#define    UM_UART_BAUDRATE_2400        (2400U)     /*!< 波特率: 2400 */
#define    UM_UART_BAUDRATE_4800        (4800U)     /*!< 波特率: 4800 */
#define    UM_UART_BAUDRATE_9600        (9600U)     /*!< 波特率: 9600 */
#define    UM_UART_BAUDRATE_14400       (14400U)    /*!< 波特率: 14400 */
#define    UM_UART_BAUDRATE_19200       (19200U)    /*!< 波特率: 19200 */
#define    UM_UART_BAUDRATE_28800       (28800U)    /*!< 波特率: 28800 */
#define    UM_UART_BAUDRATE_38400       (38400U)    /*!< 波特率: 38400 */
#define    UM_UART_BAUDRATE_57600       (57600U)    /*!< 波特率: 57600 */
#define    UM_UART_BAUDRATE_76800       (76800U)    /*!< 波特率: 76800 */
#define    UM_UART_BAUDRATE_115200      (115200U)   /*!< 波特率: 115200 */
#define    UM_UART_BAUDRATE_230400      (230400U)   /*!< 波特率: 230400 */
#define    UM_UART_BAUDRATE_460800      (460800U)   /*!< 波特率: 460800 */
#define    UM_UART_BAUDRATE_921600      (921600U)   /*!< 波特率: 921600 */

/* 特殊波特率定义 */
#define    UM_UART_BAUDRATE_256000     (256000U)    /*!< 特殊波特率: 256000 */
#define    UM_UART_BAUDRATE_2000000    (2000000U)   /*!< 特殊波特率: 2000000 */
/** @} */

/**
 * @defgroup UART_CONSTANTS UART常量定义
 * @{
 */
#define    UM_UART_DEFAULT_RXBUF_SIZE   (8192U)     /*!< 默认接收缓冲区大小 */
#define    UM_UART_MIN_RXBUF_SIZE       (512U)      /*!< 最小接收缓冲区大小 */
#define    UM_UART_MAX_RXBUF_SIZE       (32768U)    /*!< 最大接收缓冲区大小 */
#define    UM_UART_FC_DEFAULT_HIGH      (6144U)     /*!< 默认流控高阈值 */
#define    UM_UART_FC_DEFAULT_LOW       (4096U)     /*!< 默认流控低阈值 */
/** @} */

/**
 * @defgroup UART_ENUMS UART枚举类型定义
 * @{
 */

typedef enum{
    UM_UART_DEV_0,              /*!< 设备0*/
    UM_UART_DEV_1,              /*!< 设备1*/
    UM_UART_DEV_2,              /*!< 设备2*/
    UM_UART_DEV_NUM
} um_uart_dev_e;


typedef enum{
    UM_UART_BYTE_SIZE_8 = 8,
    UM_UART_BYTE_SIZE_7 = 7,
    UM_UART_BYTE_SIZE_6 = 6,
    UM_UART_BYTE_SIZE_5 = 5,
} um_uart_byte_size_e;


typedef enum{
    UM_UART_PARITY_NONE,
    UM_UART_PARITY_ODD,
    UM_UART_PARITY_EVEN,
    UM_UART_PARITY_MARK,    /*!< 不支持*/
    UM_UART_PARITY_SPACE    /*!< 不支持*/
} um_uart_parity_e;

/** 停止位 */
typedef enum{
    UM_UART_STOP_BIT_ONE,
    UM_UART_STOP_BIT_ONE_HALF,
    UM_UART_STOP_BIT_TWO
} um_uart_stop_bit_e;


typedef enum{
    UM_UART_FLOW_CTRL_NONE,
    UM_UART_FLOW_CTRL_HW,   /*!< 使能流控，仅主串口支持*/
} um_uart_flow_ctrl_e;

/** 兼容性定义 - 保持向后兼容 */
typedef enum{
    UM_UART_RET_OK = UM_ERR_OK,
    UM_UART_RET_INVALID_PARAM = UM_ERR_CODE_INVALID_PARAM,
    UM_UART_RET_CTS_HIGH = UM_ERR_CODE_UART_CTS_HIGH,
} um_uart_ret_e;

/** 配置 */
typedef struct{
    um_uart_byte_size_e byte_size;      /*!< 数据位，枚举*/
    um_uart_parity_e parity;            /*!< 校验位，枚举*/
    um_uart_stop_bit_e stop_bit;        /*!< 停止位，枚举*/
    um_uart_flow_ctrl_e flow_ctrl;      /*!< 流控制，枚举*/
    uint32_t baudrate;                  /*!< 波特率，支持的波特率见本文件中标准波特率宏定义和特殊波特率宏定义*/
    uint32_t is_lpuart;                 /*!< 1:低功耗串口(仅支持115200以内的标准波特率(不支持76800))；0:普通串口*/
    uint32_t rxrb_buf_size;             /*!< 环形缓存区大小，若为0则按默认配置8K；若为0且开了流控，则流控上下限阈值按默认配置6K和4K*/
    uint32_t fc_high_threshold;         /*!< 主串口流控上限阈值，如果flow_ctrl为1且rxrb_buf_size不为0则必须配置此参数，不能超过rxrb_buf_size减2k*/
    uint32_t fc_low_threshold;          /*!< 主串口流控下限阈值，如果flow_ctrl为1且rxrb_buf_size不为0则必须配置此参数，不能超过fc_high_threshold*/
} um_uart_cfg_t;

/** 事件类型 */
typedef enum
{
    UM_UART_EVENT_TYPE_RX_ARRIVED = (1 << 0),   /*!< 接收到新的数据*/
    UM_UART_EVENT_TYPE_RX_OVERFLOW = (1 << 1),  /*!< 接收FIFO缓存溢出*/
    UM_UART_EVENT_TYPE_TX_COMPLETE   = (1 << 2),/*!< 不支持该事件*/
    UM_UART_EVENT_TYPE_RX_FLOWCTRL = (1 << 3)   /*!< 流控事件*/
}um_uart_event_type_e;

/** 事件 */
typedef struct{
    uint32_t event_type;    /*!< 要注册的事件，数据可读/溢出/流控等，注册后才会上报*/
    void *event_param;      /*!< 事件参数*/
    void *event_entry;      /*!< 事件执行入口*/
} um_uart_event_t;

/**
 * @brief UART事件回调函数类型
 * @param[in] param 事件参数
 * @param[in] evt   事件类型，参见 @ref um_uart_event_type_e
 */
typedef void (*um_uart_event_cb_t)(void *param, uint32_t evt);

/** @} */

/**
 * @defgroup UART_FUNCTIONS UART函数接口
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
 * @brief 打开UART设备
 * @details 根据配置参数打开指定的UART设备
 *
 * @param[in] dev UART设备号，参见 @ref um_uart_dev_e
 * @param[in] cfg UART配置参数，不能为NULL
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 打开设备前需要正确配置cfg参数
 * @warning 同一设备不能重复打开；若已 open，再次调用返回 UM_ERR_CODE_DEVICE_ALREADY_OPENED
 *
 */
EXTERN int32_t um_uart_open(um_uart_dev_e dev, um_uart_cfg_t *cfg);

/**
 * @brief 注册UART事件
 * @details 注册UART事件回调，用于接收数据到达、溢出等事件通知
 *
 * @param[in] dev   UART设备号，参见 @ref um_uart_dev_e
 * @param[in] event 事件结构体指针，不能为NULL
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 事件回调在中断上下文中执行，应保持简短
 * @warning 使用前必须先调用um_uart_open打开设备
 *
 */
EXTERN int32_t um_uart_register_event(um_uart_dev_e dev, um_uart_event_cb_t cb);

/**
 * @brief 关闭UART设备
 * @details 关闭指定的UART设备，释放相关资源
 *
 * @param[in] dev UART设备号，参见 @ref um_uart_dev_e
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 关闭设备会清空接收缓冲区
 * @note 关闭后需要重新调用um_uart_open才能使用
 *
 */
EXTERN int32_t um_uart_close(um_uart_dev_e dev);

/**
 * @brief 写入数据到UART
 * @details 向指定UART设备写入数据
 *
 * @param[in] dev     UART设备号，参见 @ref um_uart_dev_e
 * @param[in] data    要发送的数据缓冲区，不能为NULL
 * @param[in] len     数据长度，必须大于0
 * @param[in] timeout 超时时间（毫秒），0表示不等待，-1表示永久等待
 *
 * @return 实际发送的字节数，负值表示错误
 * @retval >0                      实际发送的字节数
 *
 * @note 函数会阻塞直到数据发送完成或超时
 * @note 如果启用了流控，CTS信号高时会阻塞发送
 * @warning 使用前必须先调用um_uart_open打开设备
 *
 */
EXTERN int32_t um_uart_write(um_uart_dev_e dev, const void *data, int32_t len, int32_t timeout);

/**
 * @brief 从UART读取数据
 * @details 从指定UART设备读取数据
 *
 * @param[in]  dev     UART设备号，参见 @ref um_uart_dev_e
 * @param[out] data    接收数据缓冲区，不能为NULL
 * @param[in]  len     缓冲区大小，必须大于0
 * @param[in]  timeout 超时时间（毫秒），0表示不等待，-1表示永久等待
 *
 * @return 实际接收的字节数，负值表示错误
 *
 * @note 函数会阻塞直到接收到数据或超时
 * @note 返回的数据长度可能小于请求的长度
 * @warning 使用前必须先调用um_uart_open打开设备
 *
 */
EXTERN int32_t um_uart_read(um_uart_dev_e dev, void* data, int32_t len, int32_t timeout);

/**
 * @brief 获取UART配置
 * @details 获取指定UART设备的当前配置参数
 *
 * @param[in]  dev UART设备号，参见 @ref um_uart_dev_e
 * @param[out] cfg 配置参数结构体指针，不能为NULL
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 返回的配置为设备当前实际使用的配置
 * @warning 使用前必须先调用um_uart_open打开设备
 *
 */
EXTERN int32_t um_uart_get_cfg(um_uart_dev_e dev, um_uart_cfg_t *cfg);

/**
 * @brief 获取接收缓冲区数据长度
 * @details 获取指定UART设备接收环形缓冲区中的数据长度
 *
 * @param[in] dev UART设备号，参见 @ref um_uart_dev_e
 *
 * @return 缓冲区中的数据长度（字节），负值表示错误
 *
 * @note 返回值表示可以立即读取的数据长度
 * @note 可用于判断是否有数据可读
 * @warning 使用前必须先调用um_uart_open打开设备
 *
 */
EXTERN int32_t um_uart_get_rxrb_data_len(um_uart_dev_e dev);

/**
 * @brief 清空UART缓冲区
 * @details 清空指定UART设备的接收缓冲区
 *
 * @param[in] dev UART设备号，参见 @ref um_uart_dev_e
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 清空后接收缓冲区中的所有数据将丢失
 * @note 不影响正在发送的数据
 * @warning 使用前必须先调用um_uart_open打开设备
 *
 */
EXTERN int32_t um_uart_clean(um_uart_dev_e dev);

/**
 * @brief 检查UART是否正在发送
 * @details 检查指定UART设备是否正在发送数据
 *
 * @param[in] dev UART设备号，参见 @ref um_uart_dev_e
 *
 * @return 发送状态，负值表示错误
 *
 * @note 可用于判断发送是否完成
 * @note 返回1表示发送FIFO或移位寄存器中还有数据
 * @warning 使用前必须先调用um_uart_open打开设备
 *
 */
EXTERN int32_t um_uart_is_sending(um_uart_dev_e dev);

/**
 * @brief 设置debug uart波特率
 * @details 设置debug uart波特率
 *
 * @param[in] baud debug uart波特率
 *
 * @return 发送状态，负值表示错误
 *
 * @note 用于设置debug uart波特率
 *
 */
EXTERN int32_t um_set_log_uart_baud(uint32_t baud);


/**
 * @brief 查询 UART 是否在应用层已执行过成功的 um_uart_open（与底层驱动实际初始化状态一致依赖 um_uart_close/open 配对）
 * @return 1：已 open；0：已 close 或未打开；负值：非法 dev 等错误（UM_OC_ERR）
 */
EXTERN int32_t um_uart_is_open(int32_t dev);

#ifdef CFG_UM_OC_ENABLE
/**
 * @brief 修改NV 配置UART AT 口的波特率和时钟
 * @details 修改NV 配置UART AT 口的波特率和时钟
 *
 * @param[in] baudrate 波特率 >= 4800 ，<= 4000000
 * @param[in] xo_enable 0 : 深睡关闭XO时钟  1 : 深睡开启XO时钟
 * @param[in] clk_sel 0：波特率小于等于9600时使用RTC时钟分频，大于9600且小于等
                        于230400使用XO时钟分频；
                      1：LP_UART全波特率使用XO时钟分频
 *
 * @return 0 成功，负值表示错误
 *
 * @note 掉电保存,保存在 NV 中。
 * 波特率小于等于 9600 时且使用RTC 分频时，低功耗下串口可以正常接收数据，不会丢失。
 * 波特率大于9600 小于等于230400 时，必须配置深睡开启XO时钟，才能保证低功耗下串口可以正常接收数据。
 * 配置深睡开启XO时钟后，进入低功耗状态的电流会增加900 多uA。
 *
 */
int32_t um_set_at_uart_config(uint32_t baudrate, uint8_t xo_enable, uint8_t clk_sel);

/**
 * @brief 获取NV 配置UART AT 口的波特率和时钟
 * @details 获取NV 配置UART AT 口的波特率和时钟
 *
 * @param[out] baudrate 波特率 >= 4800 ，<= 4000000
 * @param[out] xo_enable 0 : 深睡关闭XO时钟  1 : 深睡开启XO时钟
 * @param[out] clk_sel 0：波特率小于等于9600时使用RTC时钟分频，大于9600且小于等
                        于230400使用XO时钟分频；
                      1：LP_UART全波特率使用XO时钟分频
 *
 * @return 0 成功，负值表示错误
 *
 *
 */
int32_t um_get_at_uart_config(uint32_t *baudrate, uint8_t *xo_enable, uint8_t *clk_sel);

#endif

/** @} */

#undef EXTERN
#ifdef __cplusplus
}
#endif

#endif /* __UM_UART_H__ */

/** @}*/
