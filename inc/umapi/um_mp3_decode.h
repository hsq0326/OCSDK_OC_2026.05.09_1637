/**
 * @file um_mp3_decode.h
 * @brief MP3 解码接口头文件
 * @details 提供 MP3 音频解码功能的 API 接口，支持多种采样率和位深配置
 * @version 1.0
 * @date 2026-02-28
 * @author Augment Code
 *
 * @copyright Copyright (c) 2026
 */

#ifndef UM_MP3_DECODE_H
#define UM_MP3_DECODE_H

#include "um_errno.h"

/**
 * @defgroup UM_MP3_DECODE_TYPE MP3 解码类型定义
 * @{
 */

/**
 * @brief MP3 解码声道配置
 */
typedef enum
{
    UM_MP3_DECODE_MONO    = 1,  /* 单声道 */
    UM_MP3_DECODE_STEREO  = 2,  /* 立体声 */
} UM_MP3_DECODE_CHANNEL_E;
    
/**
 * @brief MP3 解码采样率枚举
 */
typedef enum
{
    UM_MP3_DECODE_SAMPLERATE_8K  = 0,  /*!< 8kHz 采样率 */
    UM_MP3_DECODE_SAMPLERATE_16K,      /*!< 16kHz 采样率 */
    UM_MP3_DECODE_SAMPLERATE_32K,      /*!< 32kHz 采样率 */
    UM_MP3_DECODE_SAMPLERATE_48K,      /*!< 48kHz 采样率 */
} UM_MP3_DECODE_SAMPLE_E;

/**
 * @brief MP3 解码位深枚举
 */
typedef enum
{
    UM_MP3_DECODE_16BIT  = 0,  /*!< 16 位位深，每个采样点占用 2 字节 */
} UM_MP3_DECODE_BIT_E;

/**
 * @brief MP3 解码配置结构体
 */
typedef struct
{
    UM_MP3_DECODE_CHANNEL_E channel;     /*!< 声道配置 */
    UM_MP3_DECODE_SAMPLE_E sample;     /*!< 采样率配置 */
    UM_MP3_DECODE_BIT_E    bit_depth;  /*!< 位深配置 */
} UM_MP3_DECODE_CFG_S;

/**
 * @brief MP3 解码数据回调函数类型
 * @param[in] buffer PCM 数据缓冲区指针
 * @param[in] size PCM 数据字节数
 * @return int 错误码，UM_ERR_OK 表示成功
 */
typedef int (*um_mp3_decode_data_callback)(void* buffer, int bytes_size);

/** @} */

/**
 * @defgroup UM_MP3_DECODE_FUNC MP3 解码函数接口
 * @{
 */

/**
 * @brief 初始化 MP3 解码器
 * @details 初始化解码器并设置数据回调函数
 *
 * @param[in] decode_cfg 解码器配置参数
 * @param[in] callback 数据处理回调函数指针
 *
 * @return 操作结果，0表示成功，非0表示失败
 *
 * @note 必须在使用其他解码函数前调用此函数
 */
int um_mp3_decode_init(UM_MP3_DECODE_CFG_S decode_cfg, um_mp3_decode_data_callback callback);

/**
 * @brief 反初始化 MP3 解码器
 * @details 关闭解码器并释放相关资源
 *
 * @return 操作结果，0表示成功，非0表示失败
 *
 * @note 调用后如需再次使用需重新调用 um_mp3_decode_init
 */
int um_mp3_decode_deinit(void);

/**
 * @brief 解码一帧 MP3 数据
 * @details 解码 MP3 编码数据并输出 PCM 数据
 *
 * @param[in] src_data MP3 编码数据指针
 * @param[in] size MP3 编码数据长度 (字节)
 * @param[out] partial_len 不完整帧数据长度
 * @param[out] partial_frame 不完整帧数据缓冲区
 * @param[in] partial_frame_size partial_frame缓冲区的空间大小

 *
 * @return 操作结果，0表示成功，非0表示失败
 *
 * @note 解码后的 PCM 数据通过回调函数输出。
 * @note size 长度要求必须是 288 的倍数。
 */
int um_mp3_decode_frame(uint8_t* src_data, uint32_t size, uint32_t *partial_len, uint8_t* partial_frame, uint32_t partial_frame_size);

/** @} */

#endif /* UM_MP3_DECODE_H */
