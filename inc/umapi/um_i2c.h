
/**
 * @file um_i2c.h
 * @brief I2C (Inter-Integrated Circuit) 通信接口头文件
 * @details 提供I2C主从模式通信的API接口，支持标准模式(100kHz)和快速模式(400kHz)
 * @version 1.0
 * @date 2025-07-07
 * @author Augment Code
 *
 * @note 当前版本限制：
 *       - 仅支持主模式，从模式暂不支持
 *       - 仅支持7位地址模式，10位地址模式暂不支持
 *       - 高速模式(3.3/3.4 Mbps)暂不支持
 *
 * @copyright Copyright (c) 2025
 */

#ifndef __UM_I2C_H__
#define __UM_I2C_H__

#include <stdint.h>
#include <stdbool.h>
#include "um_errno.h"

/**
 * @defgroup I2C_ERROR_CODES I2C错误码定义
 * @note I2C模块使用统一错误码，详见 um_errno.h
 * @{
 */
#define    UM_I2C_OK                  UM_ERR_OK                    /*!< 操作成功 */
#define    UM_I2C_ERR_INVALID_PARAM   UM_ERR_CODE_INVALID_PARAM    /*!< 无效参数 */
#define    UM_I2C_ERR_TIMEOUT         UM_ERR_CODE_TIMEOUT          /*!< 操作超时 */
#define    UM_I2C_ERR_NO_ACK          UM_ERR_CODE_I2C_NO_ACK       /*!< 从设备无应答 */
#define    UM_I2C_ERR_BUS_ERROR       UM_ERR_CODE_I2C_BUS_ERROR    /*!< 总线错误 */
#define    UM_I2C_ERR_NOT_OPENED      UM_ERR_CODE_DEVICE_NOT_OPENED /*!< 设备未打开 */
#define    UM_I2C_ERR_ALREADY_OPENED  UM_ERR_CODE_DEVICE_ALREADY_OPENED /*!< 设备已打开 */
#define    UM_I2C_ERR_NACK            UM_ERR_CODE_I2C_NO_ACK           /*!< 地址无应答 */
/** @} */

/**
 * @defgroup I2C_CLOCK_DEFINES I2C时钟频率定义
 * @{
 */
#define    UM_I2C_CLK_100KHZ          (100000U)    /*!< 标准模式时钟频率: 100kHz */
#define    UM_I2C_CLK_400KHZ          (400000U)    /*!< 快速模式时钟频率: 400kHz */
#define    UM_I2C_CLK_HS_KHZ          1            /*!< 高速模式标识(暂不支持): 从节点3.4Mbps/主节点3.3Mbps，默认标准模式 */
#define    UM_I2C_CLK_HS_FAST_KHZ     2            /*!< 高速快速模式标识(暂不支持): 从节点3.4Mbps/主节点3.3Mbps，默认快速模式 */
/** @} */


/**
 * @defgroup I2C_LIMITS I2C限制定义
 * @{
 */
#define    UM_I2C_MAX_TRANSFER_SIZE   (256U)       /*!< 单次传输最大字节数 */
#define    UM_I2C_MIN_SLAVE_ADDR      (0x08U)      /*!< 最小从设备地址(7位) */
#define    UM_I2C_MAX_SLAVE_ADDR      (0x77U)      /*!< 最大从设备地址(7位) */
/** @} */


/**
 * @defgroup I2C_ENUMS I2C枚举类型定义
 * @{
 */

/**
 * @brief I2C设备枚举
 * @details 定义系统中可用的I2C控制器设备
 */
typedef enum
{
    UM_I2C_DEV_0 = 0,       /*!< I2C控制器0 */
    UM_I2C_DEV_1,           /*!< I2C控制器1 */
    UM_I2C_DEV_NUM          /*!< I2C设备总数 */
} um_i2c_dev_e;

/**
 * @brief I2C工作模式枚举
 * @details 定义I2C控制器的工作模式
 */
typedef enum
{
    UM_I2C_MODE_MASTER = 0, /*!< 主模式 - 控制器作为主设备发起通信 */
    UM_I2C_MODE_SLAVE       /*!< 从模式 - 控制器作为从设备响应通信(暂不支持) */
} um_i2c_mode_e;

/**
 * @brief I2C地址类型枚举
 * @details 定义I2C从设备的地址位数
 */
typedef enum
{
    UM_I2C_ADDR_TYPE_7BIT,  /*!< 7位地址模式 - 标准I2C地址格式 */
    UM_I2C_ADDR_TYPE_10BIT  /*!< 10位地址模式 - 扩展I2C地址格式(暂不支持) */
} um_i2c_addr_type_e;

/**
 * @brief I2C传输状态枚举
 * @details 定义I2C传输操作的状态
 */
typedef enum
{
    UM_I2C_STATE_IDLE = 0,  /*!< 空闲状态 */
    UM_I2C_STATE_BUSY,      /*!< 忙碌状态 */
    UM_I2C_STATE_ERROR      /*!< 错误状态 */
} um_i2c_state_e;

/** @} */

/**
 * @defgroup I2C_STRUCTS I2C结构体定义
 * @{
 */

/**
 * @brief I2C配置结构体
 * @details 用于配置I2C控制器的工作参数
 */
typedef struct
{
    um_i2c_addr_type_e addr_type;   /*!< 地址类型: 7位或10位地址模式 */
    um_i2c_mode_e      mode;        /*!< 工作模式: 主模式或从模式 */
    uint32_t           clk;         /*!< 时钟频率: 支持100kHz和400kHz */
    uint32_t           timeout_ms;  /*!< 超时时间(毫秒): 0表示无超时限制 */
} um_i2c_cfg_t;

/**
 * @brief I2C传输信息结构体
 * @details 用于获取I2C传输的详细信息
 */
typedef struct
{
    um_i2c_state_e     state;           /*!< 当前传输状态 */
    uint32_t           bytes_transferred; /*!< 已传输字节数 */
    int32_t            last_error;      /*!< 最后一次错误码 */
    uint32_t           transfer_count;  /*!< 传输次数统计 */
} um_i2c_info_t;

/** @} */

/**
 * @defgroup I2C_FUNCTIONS I2C函数接口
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
 * @brief 打开I2C设备
 * @details 初始化指定的I2C控制器并配置工作参数
 *
 * @param[in] dev I2C设备号，参见 @ref um_i2c_dev_e
 * @param[in] cfg I2C配置参数，不能为NULL
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @note 使用前必须先调用此函数初始化设备
 * @warning cfg参数不能为NULL，否则返回参数错误
 */
EXTERN int32_t um_i2c_open(um_i2c_dev_e dev, const um_i2c_cfg_t *cfg);

/**
 * @brief 关闭I2C设备
 * @details 关闭指定的I2C控制器并释放相关资源
 *
 * @param[in] dev I2C设备号，参见 @ref um_i2c_dev_e
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @note 关闭后需要重新调用um_i2c_open才能使用
 * @warning 关闭设备前确保没有正在进行的传输操作
 */
EXTERN int32_t um_i2c_close(um_i2c_dev_e dev);

/**
 * @brief 向I2C从设备写入数据
 * @details 以主模式向指定从设备地址写入数据
 *
 * @param[in] dev        I2C设备号，参见 @ref um_i2c_dev_e
 * @param[in] slave_addr 从设备7位地址(0x08-0x77)
 * @param[in] data       要写入的数据缓冲区，不能为NULL
 * @param[in] len        要写入的数据长度(字节)，不能超过UM_I2C_MAX_TRANSFER_SIZE
 *
 * @return 操作结果
 *
 * @note 函数会阻塞直到传输完成或超时
 * @warning data参数不能为NULL，len不能为0或超过最大传输长度
 *
 */
EXTERN int32_t um_i2c_write(um_i2c_dev_e dev, uint16_t slave_addr, const void *data, uint32_t len);

/**
 * @brief 从I2C从设备读取数据
 * @details 以主模式从指定从设备地址读取数据
 *
 * @param[in]  dev        I2C设备号，参见 @ref um_i2c_dev_e
 * @param[in]  slave_addr 从设备7位地址(0x08-0x77)
 * @param[out] data       接收数据的缓冲区，不能为NULL
 * @param[in]  len        要读取的数据长度(字节)，不能超过UM_I2C_MAX_TRANSFER_SIZE
 *
 * @return 操作结果
 *
 * @note 函数会阻塞直到传输完成或超时
 * @warning data参数不能为NULL，len不能为0或超过最大传输长度
 *
 */
EXTERN int32_t um_i2c_read(um_i2c_dev_e dev, uint16_t slave_addr, void *data, uint32_t len);

/**
 * @brief I2C写后读操作
 * @details 先向从设备写入数据，然后从同一设备读取数据，常用于寄存器读取
 *
 * @param[in]  dev        I2C设备号，参见 @ref um_i2c_dev_e
 * @param[in]  slave_addr 从设备7位地址(0x08-0x77)
 * @param[in]  write_data 要写入的数据缓冲区，不能为NULL
 * @param[in]  write_len  要写入的数据长度(字节)
 * @param[out] read_data  接收数据的缓冲区，不能为NULL
 * @param[in]  read_len   要读取的数据长度(字节)
 *
 * @return 操作结果
 *
 * @note 写和读操作在同一个I2C事务中完成，中间不会释放总线
 * @warning 所有缓冲区参数不能为NULL，长度不能为0
 *
 */
EXTERN int32_t um_i2c_write_read(um_i2c_dev_e dev, uint16_t slave_addr,
                                 const void *write_data, uint32_t write_len,
                                 void *read_data, uint32_t read_len);

/** @} */

#undef EXTERN
#ifdef __cplusplus
}
#endif

#endif /* __UM_I2C_H__ */

/**
 * @}
 */