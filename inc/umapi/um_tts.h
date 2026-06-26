/**
 * @file um_tts.h
 * @brief TTS (Text-to-Speech) 文本转语音接口头文件
 * @details 提供文本转语音功能的API接口，支持多种语言、编码类型和语音参数设置
 * @version 1.0
 * @date 2026-02-26
 * @author Augment Code
 *
 * @copyright Copyright (c) 2026
 */

#ifndef UM_TTS_H
#define UM_TTS_H

#include "um_errno.h"

/**
 * @defgroup TTS_VOICE_PARAMS TTS语音参数定义
 * @{
 */
#define TTS_VOICE_SPEED_DEFAULT 0     /*!< 默认语速 */
#define TTS_VOICE_SPEED_MIN     -32768 /*!< 最小语速 */
#define TTS_VOICE_SPEED_MAX     32767  /*!< 最大语速 */

#define TTS_VOICE_PITCH_DEFAULT 0     /*!< 默认音调 */
#define TTS_VOICE_PITCH_MIN     -32768 /*!< 最小音调 */
#define TTS_VOICE_PITCH_MAX     32767  /*!< 最大音调 */

#define TTS_VOICE_VOLUME_DEFAULT 0     /*!< 默认音量 */
#define TTS_VOICE_VOLUME_MIN     -32768 /*!< 最小音量 */
#define TTS_VOICE_VOLUME_MAX     32767  /*!< 最大音量 */
/** @} */

/**
 * @defgroup TTS_ENUMS TTS枚举类型定义
 * @{
 */

/**
 * @brief TTS状态枚举
 * @details 定义TTS模块的工作状态
 */
typedef enum
{
    UM_TTS_STATUS_IDLE = 0,    /*!< 空闲状态 */
    UM_TTS_STATUS_PLAYING,     /*!< 播放中状态 */
    UM_TTS_STATUS_SUCCESS,     /*!< 播放成功状态 */
    UM_TTS_STATUS_FAIL,        /*!< 播放失败状态 */
    UM_TTS_STATUS_STOP,        /*!< 停止状态 */
}UM_TTS_STATUS_E;

/**
 * @brief TTS语言类型枚举
 * @details 定义TTS支持的语言类型
 */
typedef enum
{
    UM_TTS_LANGUAGE_AUTO = 0,   /*!< 自动检测语言 */
    UM_TTS_LANGUAGE_CHINESE,    /*!< 中文+英文 */
    UM_TTS_LANGUAGE_ENGLISH,    /*!< 英文 */
}UM_TTS_LANGUAGE_E;

/**
 * @brief TTS编码类型枚举
 * @details 定义TTS支持的文本编码类型
 */
typedef enum
{
    UM_TTS_CODETYPE_ASCII = 0,  /*!< ASCII编码 */
    UM_TTS_CODETYPE_GBK,        /*!< GBK/2312/18030编码 (默认) */
    UM_TTS_CODETYPE_BIG5,       /*!< Big5编码 */
    UM_TTS_CODETYPE_UTF16LE,    /*!< UTF-16 little-endian编码 */
    UM_TTS_CODETYPE_UTF16BE,    /*!< UTF-16 big-endian编码 */
    UM_TTS_CODETYPE_UTF8,       /*!< UTF-8编码 */
}UM_TTS_CODETYPE_E;

/**
 * @brief TTS语音角色枚举
 * @details 定义TTS支持的语音角色
 */
typedef enum
{
    UM_TTS_ROLE_XIAOYAN = 3,    /*!< 小燕语音角色 */
}UM_TTS_ROLE_E;

/**
 * @brief TTS数字阅读模式枚举
 * @details 定义TTS对数字的阅读方式
 */
typedef enum
{
    UM_TTS_READDIGIT_AUTO = 0,      /*!< 自动检测 */
    UM_TTS_READDIGIT_NUMBER,        /*!< 以数字方式阅读 */
    UM_TTS_READDIGIT_VALUE,         /*!< 以数据方式阅读 */
}UM_TTS_READDIGIT_E;

/** @} */

/**
 * @defgroup TTS_CALLBACKS TTS回调函数定义
 * @{
 */

/**
 * @brief TTS数据回调函数
 * @details 用于获取TTS生成的音频数据
 * @param[in] size 音频数据大小
 * @param[in] buffer 音频数据缓冲区
 * @return 处理结果，0表示成功，非0表示失败
 */
typedef int(*um_tts_data_callback)(int size, void *buffer);

/**
 * @brief TTS状态回调函数
 * @details 用于通知TTS播放状态变化
 * @param[in] status TTS状态，参见 @ref UM_TTS_STATUS_E
 */
typedef void(*um_tts_status_callback)(int);

/** @} */

/**
 * @defgroup TTS_FUNCTIONS TTS函数接口
 * @{
 */

/**
 * @brief 初始化TTS模块
 * @details 初始化TTS引擎并设置数据回调函数
 *
 * @param[in] callback 数据回调函数，用于获取TTS生成的音频数据
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @note 使用TTS功能前必须先调用此函数初始化
 * @warning callback参数不能为NULL，否则返回参数错误
 */
int um_tts_init(um_tts_data_callback callback);

/**
 * @brief 播放TTS语音
 * @details 将文本转换为语音并播放
 *
 * @param[in] text 要转换的文本内容
 * @param[in] textlen 文本长度
 * @param[in] language 语言类型，参见 @ref UM_TTS_LANGUAGE_E
 * @param[in] code_type 编码类型，参见 @ref UM_TTS_CODETYPE_E
 * @param[in] role 语音角色，参见 @ref UM_TTS_ROLE_E
 * @param[in] digit_mode 数字阅读模式，参见 @ref UM_TTS_READDIGIT_E
 * @param[in] voice_speed 语速，范围：TTS_VOICE_SPEED_MIN ~ TTS_VOICE_SPEED_MAX
 * @param[in] voice_pitch 音调，范围：TTS_VOICE_PITCH_MIN ~ TTS_VOICE_PITCH_MAX
 * @param[in] tts_cb 状态回调函数，用于通知播放状态变化
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @note 函数会异步执行，通过回调函数通知播放状态
 * @warning text参数不能为NULL，textlen不能为0
 */
int um_tts_play(char *text, uint32_t textlen, int language, \
                    int code_type, int role, int digit_mode, \
                    int voice_speed, int voice_pitch, um_tts_status_callback tts_cb);

/**
 * @brief 停止TTS播放
 * @details 停止当前正在进行的TTS播放
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @note 如果没有正在播放的TTS，此函数也会返回成功
 */
int um_tts_stop(void);

/**
 * @brief 反初始化TTS模块
 * @details 关闭TTS引擎并释放相关资源
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @note 调用此函数后，需要重新调用um_tts_init才能使用TTS功能
 */
int um_tts_deinit(void);

/**
 * @brief 设置TTS音量
 * @details 设置TTS播放的音量大小
 *
 * @param[in] volume 音量值，范围：TTS_VOICE_VOLUME_MIN ~ TTS_VOICE_VOLUME_MAX
 *
 * @return 操作结果，参见 @ref um_err_code_e
 */
int um_set_tts_volume(int volume);

/**
 * @brief 获取TTS音量
 * @details 获取当前TTS的音量设置
 *
 * @return 当前音量值
 */
int um_get_tts_volume(void);

/**
 * @brief 获取TTS播放状态
 * @details 获取当前TTS的播放状态
 *
 * @return TTS状态，参见 @ref UM_TTS_STATUS_E
 */
int um_get_tts_play_status(void);

/** @} */

#endif /* UM_TTS_H */