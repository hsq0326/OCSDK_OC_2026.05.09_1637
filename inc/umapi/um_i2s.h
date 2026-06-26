/**
 * @file um_i2s.h
 * @brief I2S (Inter-IC Sound) 音频接口头文件
 * @details 提供I2S音频接口的初始化、配置和数据传输功能
 * @version 1.0
 * @date 2026-02-09
 * @author Augment Code
 *
 * @note 当前版本支持的功能：
 *       - 多种采样率配置
 *       - 多种帧大小配置
 *       - DMA数据传输支持
 *
 * @copyright Copyright (c) 2026
 */

#ifndef _UM_I2S_H_
#define _UM_I2S_H_

#include <stdint.h>
#include <stdbool.h>
#include "um_errno.h"

/**
 * @defgroup I2S_ENUMERATIONS I2S枚举类型定义
 * @{
 */

/**
 * @brief I2S设备组
 */
typedef enum
{
    UM_I2S_DEV_0  = 0,
}UM_I2S_DEV_E;
    
/** @} */

/**
 * @brief I2S帧大小枚举
 * @details 定义I2S音频接口支持的音频数据帧大小
 */
typedef enum
{
    UM_I2S_FRAME_SIZE_16 = 1,  /*!< 16位帧大小 */
    UM_I2S_FRAME_SIZE_18 = 2,  /*!< 18位帧大小 */
    UM_I2S_FRAME_SIZE_20 = 3,  /*!< 20位帧大小 */
    UM_I2S_FRAME_SIZE_24 = 4,  /*!< 24位帧大小 */
    UM_I2S_FRAME_SIZE_32 = 5,  /*!< 32位帧大小 */
}UM_I2S_FRAME_SIZE_E;

/**
 * @brief I2S采样率枚举
 * @details 定义I2S音频接口支持的采样率配置
 */
typedef enum
{
    UM_I2S_SAMPLERATE_8K  = 0,  /*!< 8kHz采样率 */
    UM_I2S_SAMPLERATE_16K,      /*!< 16kHz采样率 */
    UM_I2S_SAMPLERATE_32K,      /*!< 32kHz采样率 */
    UM_I2S_SAMPLERATE_48K,      /*!< 48kHz采样率 */
}UM_I2S_SAMPLE_E;
    
/** @} */

/**
 * @defgroup I2S_TYPES I2S类型定义
 * @{
 */

/**
 * @brief I2S数据回调函数类型
 * @details 用于处理I2S音频数据的回调函数
 *
 * @param[in] left_buff 左声道数据缓冲区指针
 * @param[in] right_buff 右声道数据缓冲区指针
 * @param[in] length 数据长度(以32位字为单位)
 */
typedef void (*um_i2s_callback)(uint32_t *left_buff, uint32_t *right_buff, uint32_t length);

/** @} */

/**
 * @defgroup I2S_FUNCTIONS I2S函数接口
 * @{
 */

/**
 * @brief 初始化I2S接口
 * @details 初始化I2S控制器并设置数据回调函数
 *
 * @param[in] i2s_dev  I2S设备组
 * @param[in] callback 数据处理回调函数指针
 *
 * @return 操作结果，0表示成功，非0表示失败
 *
 * @note 必须在使用其他I2S函数前调用此函数
 */
int um_i2s_init(uint8_t i2s_dev, um_i2s_callback callback);

/**
 * @brief 去初始化I2S接口
 * @details 关闭I2S控制器并释放相关资源
 *
 * @param[in] i2s_dev  I2S设备组
 *
 * @return 操作结果，0表示成功，非0表示失败
 *
 * @note 调用后需要重新调用um_i2s_init才能再次使用I2S功能
 */
int um_i2s_deinit(uint8_t i2s_dev);

/**
 * @brief 设置I2S配置参数
 * @details 配置I2S的帧大小和采样率
 *
 * @param[in] i2s_dev  I2S设备组
 * @param[in] frame_size 帧大小配置，参见 @ref UM_CODEC_FRAME_SIZE_E
 * @param[in] sample_cfg 采样率配置，参见 @ref UM_CODEC_SAMPLE_E
 *
 * @return 操作结果，0表示成功，非0表示失败
 *
 * @note 必须在um_i2s_init之后调用
 */
int um_i2s_set_config(uint8_t i2s_dev, uint8_t frame_size, uint8_t sample_cfg);

/**
 * @brief I2S数据写入
 * @details 向I2S接口写入音频数据
 *
 * @param[in] i2s_dev  I2S设备组
 * @param[in] data_buf 音频数据缓冲区指针
 * @param[in] data_size 数据大小(以32位字为单位)
 *
 * @return 操作结果，0表示成功，非0表示失败
 *
 * @note 数据缓冲区应包含左声道和右声道的交错数据
 */
int um_i2s_write(uint8_t i2s_dev, uint32_t* data_buf, uint32_t data_size);

/**
 * @brief 初始化I2S DMA功能
 * @details 初始化I2S的DMA传输功能
 *
 * @param[in] i2s_dev  I2S设备组
 * @param[in] txirq_en 发送中断使能标志
 * @param[in] rxirq_en 接收中断使能标志
 *
 * @return 操作结果，0表示成功，非0表示失败
 *
 * @note 必须在um_i2s_init之后调用
 */
int um_i2s_dma_init(uint8_t i2s_dev, bool txirq_en, bool rxirq_en);

/**
 * @brief 反初始化I2S DMA功能
 * @details 关闭I2S的DMA传输功能
 *
 * @param[in] i2s_dev  I2S设备组
 *
 * @return 操作结果，0表示成功，非0表示失败
 *
 * @note 调用后需要重新调用um_i2s_dma_init才能再次使用DMA功能
 */
int um_i2s_dma_deinit(uint8_t i2s_dev);

/**
 * @brief I2S DMA数据写入
 * @details 通过DMA向I2S接口写入音频数据
 *
 * @param[in] i2s_dev  I2S设备组
 * @param[in] data_buf 音频数据缓冲区指针
 * @param[in] data_size 数据大小(以32位字为单位)
 *
 * @return 操作结果，0表示成功，非0表示失败
 *
 * @note 数据缓冲区应包含左声道和右声道的交错数据
 */
int um_i2s_dma_write(uint8_t i2s_dev, uint32_t* data_buf, uint32_t data_size);

/** @} */

#endif