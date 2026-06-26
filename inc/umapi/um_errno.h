/**
 * @file um_errno.h
 * @brief 统一错误码定义头文件
 * @details 定义了所有模块通用的错误码，确保错误处理的一致性
 * @version 1.0
 * @date 2025-07-07
 * @author Augment Code
 *
 * @note 所有模块的API函数都应该使用这里定义的错误码
 *
 * @copyright Copyright (c) 2025
 */

#ifndef __UM_ERRNO_H__
#define __UM_ERRNO_H__

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @defgroup ERROR_CODES 统一错误码定义
 * @brief 系统统一错误码，所有模块使用相同的错误码体系
 * @details 错误码采用正数定义便于扩展，通过UM_OC_ERR()宏转换为负数使用
 * @{
 */



#define UM_OC_ERR(code)    (-(int32_t)((uint32_t)(code)))

/**
 * @brief 错误码基础定义枚举
 * @details 定义系统中所有错误码的正数基础值，按功能模块分类
 * @note 实际使用时通过UM_ERR()宏转换为负数
 */
typedef enum {
    /* 成功状态 */
    UM_ERR_OK                    = 0,     /*!< 操作成功 */

    /* 通用错误码基础值 (1 ~ 99) */
    UM_ERR_CODE_INVALID_PARAM     = 1,    /*!< 无效参数 */
    UM_ERR_CODE_NULL_POINTER      = 2,    /*!< 空指针错误 */
    UM_ERR_CODE_INVALID_OPERATION = 3,    /*!< 无效操作 */
    UM_ERR_CODE_NOT_SUPPORTED     = 4,    /*!< 功能不支持 */
    UM_ERR_CODE_NO_MEMORY         = 5,    /*!< 内存不足 */
    UM_ERR_CODE_BUFFER_TOO_SMALL  = 6,    /*!< 缓冲区太小 */
    UM_ERR_CODE_BUFFER_OVERFLOW   = 7,    /*!< 缓冲区溢出 */
    UM_ERR_CODE_TIMEOUT           = 8,    /*!< 操作超时 */
    UM_ERR_CODE_BUSY              = 9,    /*!< 设备忙 */
    UM_ERR_CODE_NOT_READY         = 10,   /*!< 设备未就绪 */
    UM_ERR_CODE_ALREADY_EXISTS    = 11,   /*!< 资源已存在 */
    UM_ERR_CODE_NOT_FOUND         = 12,   /*!< 资源未找到 */
    UM_ERR_CODE_PERMISSION_DENIED = 13,   /*!< 权限拒绝 */
    UM_ERR_CODE_CHECKSUM          = 14,   /*!< 校验和错误 */
    UM_ERR_CODE_CRC               = 15,   /*!< CRC校验错误 */
    UM_ERR_CODE_INVALID_DATA      = 16,   /*!< 无效数据 */
    UM_ERR_CODE_PROGRESS_ERR      = 17,   /*!< 过程错误 */

    /* 设备相关错误码基础值 (100 ~ 199) */
    UM_ERR_CODE_DEVICE_NOT_OPENED = 100,  /*!< 设备未打开 */
    UM_ERR_CODE_DEVICE_ALREADY_OPENED = 101, /*!< 设备已打开 */
    UM_ERR_CODE_DEVICE_NOT_FOUND  = 102,  /*!< 设备未找到 */
    UM_ERR_CODE_DEVICE_ERROR      = 103,  /*!< 设备错误 */
    UM_ERR_CODE_DEVICE_BUSY       = 104,  /*!< 设备忙 */
    UM_ERR_CODE_DEVICE_RESET      = 105,  /*!< 设备复位 */
    UM_ERR_CODE_DEVICE_POWER_OFF  = 106,  /*!< 设备断电 */

    /* 通信相关错误码基础值 (200 ~ 299) */
    UM_ERR_CODE_COMM_TIMEOUT      = 200,  /*!< 通信超时 */
    UM_ERR_CODE_COMM_NO_ACK       = 201,  /*!< 无应答 */
    UM_ERR_CODE_COMM_BUS_ERROR    = 202,  /*!< 总线错误 */
    UM_ERR_CODE_COMM_COLLISION    = 203,  /*!< 总线冲突 */
    UM_ERR_CODE_COMM_FRAME_ERROR  = 204,  /*!< 帧错误 */
    UM_ERR_CODE_COMM_PARITY_ERROR = 205,  /*!< 奇偶校验错误 */
    UM_ERR_CODE_COMM_OVERRUN      = 206,  /*!< 数据溢出 */
    UM_ERR_CODE_COMM_UNDERRUN     = 207,  /*!< 数据不足 */
    UM_ERR_CODE_COMM_BREAK        = 208,  /*!< 通信中断 */
    UM_ERR_CODE_COMM_CTS_HIGH     = 209,  /*!< CTS信号高电平 */

    /* I2C特定错误码基础值 (300 ~ 319) */
    UM_ERR_CODE_I2C_NO_ACK        = 300,  /*!< I2C从设备无应答 */
    UM_ERR_CODE_I2C_BUS_ERROR     = 301,  /*!< I2C总线错误 */
    UM_ERR_CODE_I2C_ARBITRATION_LOST = 302, /*!< I2C仲裁丢失 */
    UM_ERR_CODE_I2C_ADDR_NACK     = 303,  /*!< I2C地址无应答 */
    UM_ERR_CODE_I2C_DATA_NACK     = 304,  /*!< I2C数据无应答 */
    UM_ERR_CODE_I2C_READ_FAIL     = 305,
    UM_ERR_CODE_I2C_WRITE_FAIL     = 306,
    UM_ERR_CODE_I2C_READ_WRITE_FAIL     = 307,
    UM_ERR_CODE_I2C_OPEN_FAIL      = 308,
    UM_ERR_CODE_I2C_CLOSE_FAIL      = 309,

    /* SPI特定错误码基础值 (320 ~ 339) */
    UM_ERR_CODE_SPI_MODE_FAULT    = 320,  /*!< SPI模式错误 */
    UM_ERR_CODE_SPI_OVERRUN       = 321,  /*!< SPI接收溢出 */
    UM_ERR_CODE_SPI_UNDERRUN      = 322,  /*!< SPI发送不足 */
    UM_ERR_CODE_SPI_CRC_ERROR     = 323,  /*!< SPI CRC错误 */
    UM_ERR_CODE_SPI_TRANSFER_ERROR = 324, /*!< SPI传输错误 */
    UM_ERR_CODE_SPI_CONFIG_ERROR  = 325,  /*!< SPI配置错误 */
    UM_ERR_CODE_SPI_CLOCK_ERROR   = 326,  /*!< SPI时钟错误 */
    UM_ERR_CODE_SPI_WRITE_FAIL   = 327,
    UM_ERR_CODE_SPI_READ_FAIL   = 328,
    UM_ERR_CODE_SPI_OPEN_FAIL   = 329,
    UM_ERR_CODE_SPI_CLOSE_FAIL   = 330,
    UM_ERR_CODE_SPI_WRITE_READ_FAIL = 331,

    /* UART特定错误码基础值 (340 ~ 359) */
    UM_ERR_CODE_UART_FRAME_ERROR  = 340,  /*!< UART帧错误 */
    UM_ERR_CODE_UART_PARITY_ERROR = 341,  /*!< UART奇偶校验错误 */
    UM_ERR_CODE_UART_OVERRUN      = 342,  /*!< UART接收溢出 */
    UM_ERR_CODE_UART_BREAK        = 343,  /*!< UART中断检测 */
    UM_ERR_CODE_UART_CTS_HIGH     = 344,  /*!< UART CTS信号高电平 */
    UM_ERR_CODE_UART_DATA_SEND_FAIL = 345,  /*!< UART 发送数据错误 */
    UM_ERR_CODE_UART_DATA_READ_FAIL = 346,  /*!< UART 接收数据错误 */
    UM_ERR_CODE_UART_SW_BUF_CREATE_FAIL = 347, /*!< UART 创建缓存失败 */
    UM_ERR_CODE_UART_CREATE_EVENT_FAIL = 348, 
    UM_ERR_CODE_UART_DMA_CHN_FAIL = 349, /*!< UART DMA 失败 */
    UM_ERR_CODE_UART_UNKNOWN_FAIL = 359,  /*!< UART 未知 */
    
    /* GPIO特定错误码基础值 (360 ~ 369) */
    UM_ERR_CODE_GPIO_PIN_BUSY     = 360,  /*!< GPIO引脚忙 */
    UM_ERR_CODE_GPIO_PIN_LOCKED   = 361,  /*!< GPIO引脚锁定 */
    UM_ERR_CODE_GPIO_INVALID_MODE = 362,  /*!< GPIO模式无效 */
    UM_ERR_CODE_GPIO_SET_IE_FAIL  = 362,  /*!< GPIO使能失败 */
    UM_ERR_CODE_GPIO_SET_DIR_FAIL = 363,  /*!< GPIO设置输入输出失败 */

    /* NTP特定错误码基础值 (370 ~ 379) */
    UM_ERR_CODE_NTP_DNS_FAILURE   = 370,    /*!< NTP解析失败 */
    UM_ERR_CODE_NTP_TIMEOUT       = 371,    /*!< NTP超时 */
    UM_ERR_CODE_NTP_UNKNOWN       = 372,    /*!< 未知错误 */

    /* ADC特定错误码基础值 (380 ~ 399) */
    UM_ERR_CODE_ADC_CALIBRATION   = 380,  /*!< ADC校准错误 */
    UM_ERR_CODE_ADC_CONVERSION    = 381,  /*!< ADC转换错误 */
    UM_ERR_CODE_ADC_OVERRUN       = 382,  /*!< ADC数据溢出 */

    /* PWM特定错误码基础值 (400 ~ 419) */
    UM_ERR_CODE_PWM_FREQUENCY     = 400,  /*!< PWM频率错误 */
    UM_ERR_CODE_PWM_DUTY_CYCLE    = 401,  /*!< PWM占空比错误 */
    UM_ERR_CODE_PWM_FREQ_ERROR    = 402,  /*!< PWM频率错误(兼容) */
    UM_ERR_CODE_PWM_DUTY_ERROR    = 403,  /*!< PWM占空比错误(兼容) */
    UM_ERR_CODE_PWM_CONFIG_ERROR  = 404,  /*!< PWM配置错误 */

    /* RTC特定错误码基础值 (420 ~ 429) */
    UM_ERR_CODE_RTC_INVALID_TIME  = 420,  /*!< RTC时间无效 */
    UM_ERR_CODE_RTC_ALARM_ERROR   = 421,  /*!< RTC闹钟错误 */
    UM_ERR_CODE_RTC_TIMEZONE_ERROR = 422, /*!< RTC时区错误 */

    /* AUDIO特定错误码基础值 (430 ~ 439) */
    UM_ERR_CODE_AUDIO_FAIL         = 430,  /*!< AUDIO操作失败 */
    UM_ERR_CODE_AUDIO_FORMAT_ERROR = 431,  /*!< PLAY FORMAT error */
    UM_ERR_CODE_AUDIO_BUSY         = 432,  /*!< 正在播放中 */

    /* I2S特定错误码基础值 (440 ~ 449) */
    UM_ERR_CODE_I2S_DMA_INIT_FAIL  = 440,  /*!< I2S DMA初始化错误 */
    UM_ERR_CODE_I2S_DMA_SEND_FAIL  = 441,  /*!< I2S DMA传输错误 */
    
    /* 操作系统相关错误码基础值 (500 ~ 550) */
    UM_ERR_CODE_OS_ERROR          = 500,  /*!< 操作系统通用错误 */
    UM_ERR_CODE_OS_TIMEOUT        = 501,  /*!< 操作系统超时 */
    UM_ERR_CODE_OS_RESOURCE       = 502,  /*!< 操作系统资源不可用 */
    UM_ERR_CODE_OS_PARAMETER      = 503,  /*!< 操作系统参数错误 */
    UM_ERR_CODE_OS_NO_MEMORY      = 504,  /*!< 操作系统内存不足 */
    UM_ERR_CODE_OS_ISR            = 505,  /*!< 操作系统ISR上下文错误 */

    /* 系统相关错误码基础值 (551 ~ 599) */
    UM_ERR_CODE_SYS_INIT_FAILED   = 551,  /*!< 系统初始化失败 */
    UM_ERR_CODE_SYS_CONFIG_ERROR  = 552,  /*!< 系统配置错误 */
    UM_ERR_CODE_SYS_RESOURCE_LIMIT = 553, /*!< 系统资源限制 */
    UM_ERR_CODE_SYS_CLOCK_ERROR   = 554,  /*!< 系统时钟错误 */
    UM_ERR_CODE_SYS_IMEI_ERROR    = 555,  /*!< IMEI错误 */
    UM_ERR_CODE_SYS_SN_ERROR      = 556,  /*!< SN序列号错误 */
    UM_ERR_CODE_SYS_VERSION_ERROR = 557,  /*!< 版本信息错误 */

    /* RIL/网络相关错误码基础值 (600 ~ 699) */
    UM_ERR_CODE_RIL_COPS_ERROR    = 600,  /*!< 运营商信息错误 */
    UM_ERR_CODE_RIL_CSQ_ERROR     = 601,  /*!< 信号质量查询错误 */
    UM_ERR_CODE_RIL_CFUN_ERROR    = 602,  /*!< 功能设置错误 */
    UM_ERR_CODE_RIL_EDRX_ERROR    = 603,  /*!< EDRX配置错误 */
    UM_ERR_CODE_RIL_PSM_ERROR     = 604,  /*!< PSM配置错误 */
    UM_ERR_CODE_RIL_CEREG_ERROR   = 605,  /*!< 网络注册状态错误 */
    UM_ERR_CODE_RIL_PDP_ERROR     = 606,  /*!< PDP激活错误 */
    UM_ERR_CODE_RIL_CPIN_ERROR    = 607,  /*!< SIM卡PIN状态错误 */
    UM_ERR_CODE_RIL_RADIO_ERROR   = 608,  /*!< 无线信息错误 */
    UM_ERR_CODE_RIL_CELL_ERROR    = 609,  /*!< 小区信息错误 */
    UM_ERR_CODE_NET_CONNECT_FAILED = 650, /*!< 网络连接失败 */
    UM_ERR_CODE_NET_SEND_FAILED   = 651,  /*!< 网络发送失败 */
    UM_ERR_CODE_NET_RECV_FAILED   = 652,  /*!< 网络接收失败 */
    UM_ERR_CODE_NET_TIMEOUT       = 653,  /*!< 网络超时 */
    UM_ERR_CODE_NET_DNS_FAILED    = 654,  /*!< DNS解析失败 */

    /* SIM卡相关错误码基础值 (700 ~ 719) */
    UM_ERR_CODE_SIM_NOT_READY     = 700,  /*!< SIM卡未就绪 */
    UM_ERR_CODE_SIM_PIN_REQUIRED  = 701,  /*!< SIM卡需要PIN码 */
    UM_ERR_CODE_SIM_PUK_REQUIRED  = 702,  /*!< SIM卡需要PUK码 */
    UM_ERR_CODE_SIM_IMSI_ERROR    = 703,  /*!< IMSI读取错误 */
    UM_ERR_CODE_SIM_ICCID_ERROR   = 704,  /*!< ICCID读取错误 */

    /* SMS短信相关错误码基础值 (720 ~ 739) */
    UM_ERR_CODE_SMS_SEND_FAILED   = 720,  /*!< 短信发送失败 */
    UM_ERR_CODE_SMS_INVALID_NUMBER = 721, /*!< 无效的电话号码 */
    UM_ERR_CODE_SMS_MESSAGE_TOO_LONG = 722, /*!< 短信内容过长 */
    UM_ERR_CODE_SMS_ENCODING_ERROR = 723, /*!< 短信编码错误 */
    UM_ERR_CODE_SMS_STORAGE_FULL  = 724,  /*!< 短信存储空间满 */
    UM_ERR_CODE_SMS_NO_NETWORK_SERVICE = 725, /*!< 短信网络服务不可用 */
    UM_ERR_CODE_SMS_OPERATION_NOT_ALLOWED = 726, /*!< 短信操作不允许 */
    UM_ERR_CODE_SMS_SMSC_ADDRESS_UNKNOWN = 727, /*!< 短信SMSC地址未知 */
    UM_ERR_CODE_SMS_OPERATION_NOT_SUPPORTED = 728, /*!< 短信操作不支持 */

    /* USB相关错误码基础值 (740 ~ 759) */
    UM_ERR_CODE_USB_NOT_CONNECTED = 740,  /*!< USB未连接 */
    UM_ERR_CODE_USB_TRANSFER_ERROR = 741, /*!< USB传输错误 */
    UM_ERR_CODE_USB_DEVICE_ERROR  = 742,  /*!< USB设备错误 */

    /* 文件系统相关错误码基础值 (800 ~ 899) */
    UM_ERR_CODE_FS_FILE_NOT_FOUND = 800,  /*!< 文件未找到 */
    UM_ERR_CODE_FS_PERMISSION_DENIED = 801, /*!< 文件权限拒绝 */
    UM_ERR_CODE_FS_DISK_FULL      = 802,  /*!< 磁盘空间不足 */
    UM_ERR_CODE_FS_IO_ERROR       = 803,  /*!< 文件I/O错误 */

    /* 文件系统相关错误码基础值 (900 ~ 909) */
    UM_ERR_CODE_UPGRADE_OPEN_FAIL = 900,
    UM_ERR_CODE_UPGRADE_WRITE_FAIL = 901,
    UM_ERR_CODE_UPGRADE_START_FAIL = 902,
    UM_ERR_CODE_UPGRADE_ERASE_FAIL = 903,

    /* flash 操作相关错误码基础值 (910 ~ 919) */
    UM_ERR_CODE_FLASH_READ_FAIL = 910,
    UM_ERR_CODE_FLASH_WRITE_FAIL = 911,
    UM_ERR_CODE_FLASH_ERASE_FAIL = 912,

    /* NV 操作相关错误码基础值 (920 ~ 929) */
    UM_ERR_CODE_NV_KEY_NOT_FOUND = 920,     /*!< 没有找到该NV项 */
    UM_ERR_CODE_NV_READ_FAIL = 921,         /*!< 读NV失败 */
    UM_ERR_CODE_NV_WRITE_FAIL = 922,        /*!< 写NV失败 */
    UM_ERR_CODE_NV_DELETE_FAIL = 923,       /*!< 删除NV失败 */

    /* TTS操作相关错误码基础值 (930 ~ 949) */
    UM_ERR_CODE_TTS_RET_FAIL = 930,
    UM_ERR_CODE_TTS_RET_NOT_INIT = 931,
    UM_ERR_CODE_TTS_RET_RES_ERROR = 932,
    UM_ERR_CODE_TTS_RET_MEM_ERROR = 933,
    UM_ERR_CODE_TTS_RET_PLAYING = 934,
    UM_ERR_CODE_TTS_RET_KEY_VERIFY_FAIL = 935, /*!< TTS key 校验失败 */

    /* 预留错误码范围基础值 */
    UM_ERR_CODE_RESERVED_START    = 1000, /*!< 预留错误码起始 */
    UM_ERR_CODE_RESERVED_END      = 9999  /*!< 预留错误码结束 */

} um_err_code_e;


#ifdef __cplusplus
}
#endif

#endif /* __UM_ERRNO_H__ */
