
/**
 * @file um_spi.h
 * @brief SPI (Serial Peripheral Interface) 通信接口头文件
 * @details 提供SPI主从模式通信的API接口，支持多种时钟频率和工作模式
 * @version 1.0
 * @date 2025-07-07
 * @author unionman IOT
 *
 * @note 当前版本限制：
 *       - 仅支持硬件NSS控制，软件NSS控制暂不支持
 *       - 模式2和模式3在高频率下可能存在数据不连续问题
 *
 * @copyright Copyright (c) 2025
 */

#ifndef __UM_SPI_H__
#define __UM_SPI_H__

#include <stdint.h>
#include <stdbool.h>
#include "um_errno.h"

/**
 * @defgroup SPI_CLOCK_DEFINES SPI时钟频率定义
 * @{
 */
typedef enum {
    UM_SPI_CLK_1MHZ   = 1,    // 低速模式
    UM_SPI_CLK_2MHZ   = 2,     // 常规低速外设
    UM_SPI_CLK_4MHZ   = 4,     // SD卡初始化模式
    UM_SPI_CLK_6MHZ   = 6,     // 中速通信
    UM_SPI_CLK_8MHZ   = 8,     // 常用高速模式
    UM_SPI_CLK_10MHZ  = 10,    // 视频流传输
    UM_SPI_CLK_12MHZ  = 12,    // 全双工音频数据
    UM_SPI_CLK_13MHZ  = 13,    // 特殊协议要求
    UM_SPI_CLK_16MHZ  = 16,    // 高性能模式
    UM_SPI_CLK_20MHZ  = 20,    // 极限速率
    UM_SPI_CLK_24MHZ  = 24     // 最大理论值
} um_spi_clk_freq_e;
/** @} */


/**
 * @brief SPI设备枚举
 * @details 定义系统中可用的SPI控制器设备
 */
typedef enum
{
    UM_SPI_DEV_0 = 0,       /*!< SPI控制器0 */
    UM_SPI_DEV_1,           /*!< SPI控制器1 */
    UM_SPI_DEV_NUM          /*!< SPI设备总数 */
} um_spi_dev_e;

/**
 * @brief SPI主从模式枚举
 * @details 定义SPI控制器的工作模式
 */
typedef enum
{
    UM_SPI_MODE_SLAVE = 0,  /*!< SPI从机模式*/
    UM_SPI_MODE_MASTER      /*!< SPI主机模式 - 控制器作为主设备发起通信 */
} um_spi_mode_e;

/**
 * @brief SPI工作模式枚举
 * @details 定义SPI的时钟极性(CPOL)和时钟相位(CPHA)组合
 */
typedef enum
{
    UM_SPI_WORK_MODE_0 = 0, /*!< 模式0: CPOL=0, CPHA=0 - 时钟空闲低电平，第一个边沿采样 */
    UM_SPI_WORK_MODE_1,     /*!< 模式1: CPOL=0, CPHA=1 - 时钟空闲低电平，第二个边沿采样 */
    UM_SPI_WORK_MODE_2,     /*!< 模式2: CPOL=1, CPHA=0 - 时钟空闲高电平，第一个边沿采样(高频下建议<13MHz) */
    UM_SPI_WORK_MODE_3      /*!< 模式3: CPOL=1, CPHA=1 - 时钟空闲高电平，第二个边沿采样(高频下建议<13MHz) */
} um_spi_work_mode_e;

/**
 * @brief SPI数据宽度枚举
 * @details 定义SPI传输的数据位宽
 */
typedef enum
{
    UM_SPI_DATA_WIDTH_8BIT = 0x07,      /*!< 8位数据宽度 - 标准字节传输 */
    UM_SPI_DATA_WIDTH_32BIT = 0x1F,     /*!< 32位数据宽度 - 需要字节对齐，传输长度必须是4的倍数 */
} um_spi_data_width_e;

/**
 * @brief SPI传输状态枚举
 * @details 定义SPI传输操作的状态
 */
typedef enum
{
    UM_SPI_STATE_IDLE = 0,  /*!< 空闲状态 */
    UM_SPI_STATE_BUSY,      /*!< 忙碌状态 */
    UM_SPI_STATE_ERROR      /*!< 错误状态 */
} um_spi_state_e;

/** @} */

/**
 * @defgroup SPI_STRUCTS SPI结构体定义
 * @{
 */

/**
 * @brief SPI配置结构体
 * @details 用于配置SPI控制器的工作参数
 */
typedef struct
{
    um_spi_mode_e       mode;        /*!< SPI主从模式: 主模式或从模式 */
    um_spi_work_mode_e  work_mode;   /*!< SPI工作模式: 时钟极性和相位组合 */
    um_spi_data_width_e data_width;  /*!< SPI传输数据宽度: 8/16/32位 */
    um_spi_clk_freq_e   clk;         /*!< 时钟频率: 支持1MHz到24MHz 从模式最高仅支持11MHz*/
    uint32_t            timeout_ms;  /*!< 超时时间(毫秒): 0表示无超时限制 */
} um_spi_cfg_t;

/** @} */

/**
 * @defgroup SPI_FUNCTIONS SPI函数接口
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
 * @brief 打开SPI设备
 * @details 初始化指定的SPI控制器并配置工作参数
 *
 * @param[in] dev SPI设备号，参见 @ref um_spi_dev_e
 * @param[in] cfg SPI配置参数，不能为NULL
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 使用前必须先调用此函数初始化设备
 * @warning cfg参数不能为NULL，否则返回参数错误
 *
 */
EXTERN int32_t um_spi_open(um_spi_dev_e dev, const um_spi_cfg_t *cfg);

/**
 * @brief 关闭SPI设备
 * @details 关闭指定的SPI控制器并释放相关资源
 *
 * @param[in] dev SPI设备号，参见 @ref um_spi_dev_e
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 关闭后需要重新调用um_spi_open才能使用
 * @warning 关闭设备前确保没有正在进行的传输操作
 */
EXTERN int32_t um_spi_close(um_spi_dev_e dev);

/**
 * @brief SPI写入数据
 * @details 以主模式向SPI总线写入数据
 *
 * @param[in] dev  SPI设备号，参见 @ref um_spi_dev_e
 * @param[in] data 要写入的数据缓冲区，不能为NULL
 * @param[in] len  要写入的数据长度(字节)，不能超过UM_SPI_MAX_TRANSFER_SIZE
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 函数会阻塞直到传输完成或超时
 * @warning data参数不能为NULL，len不能为0或超过最大传输长度
 *
 */
EXTERN int32_t um_spi_write(um_spi_dev_e dev, const void *data, uint32_t len);

/**
 * @brief SPI读取数据
 * @details 以主模式从SPI总线读取数据
 *
 * @param[in]  dev  SPI设备号，参见 @ref um_spi_dev_e
 * @param[out] data 接收数据的缓冲区，不能为NULL
 * @param[in]  len  要读取的数据长度(字节)，不能超过UM_SPI_MAX_TRANSFER_SIZE
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 函数会阻塞直到传输完成或超时
 * @warning data参数不能为NULL，len不能为0或超过最大传输长度
 *
 */
EXTERN int32_t um_spi_read(um_spi_dev_e dev, void *data, uint32_t len);

/**
 * @brief SPI写后读操作
 * @details 先向SPI总线写入数据，然后读取数据，常用于SPI设备的寄存器操作
 *
 * @param[in]  dev    SPI设备号，参见 @ref um_spi_dev_e
 * @param[in]  w_data 要写入的数据缓冲区，不能为NULL
 * @param[in]  w_len  要写入的数据长度(字节)
 * @param[out] r_data 接收数据的缓冲区，不能为NULL
 * @param[in]  r_len  要读取的数据长度(字节)
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 写和读操作在同一个SPI事务中完成，片选信号保持有效
 * @warning 所有缓冲区参数不能为NULL，长度不能为0
 *
 */
EXTERN int32_t um_spi_write_then_read(um_spi_dev_e dev, const void *w_data, uint32_t w_len,
                                      void *r_data, uint32_t r_len);

/**
 * @brief 获取SPI设备信息
 * @details 获取指定SPI设备的当前状态和统计信息(从机模式暂不支持)
 *
 * @param[in]  dev  SPI设备号，参见 @ref um_spi_dev_e
 * @param[out] info 设备信息结构体，不能为NULL
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @retval UM_OK                    成功
 * @retval UM_ERR_INVALID_PARAM     参数无效
 * @retval UM_ERR_DEVICE_NOT_OPENED 设备未打开
 *
 * @note 可用于调试和状态监控
 */
EXTERN int32_t um_spi_get_info(um_spi_dev_e dev, um_spi_cfg_t *info);

/** @} */

#undef EXTERN
#ifdef __cplusplus
}
#endif

#endif /* __UM_SPI_H__ */

/**
 * @}
 */
