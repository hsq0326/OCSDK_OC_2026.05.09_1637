#ifndef _UM_AUDIO_H_
#define _UM_AUDIO_H_

#include <stdint.h>
#include "um_errno.h"

/**
 * @defgroup AUDIO_FUNCTIONS 音频函数接口
 * @{
 */

/**
 * @brief 初始化 PWM 音频
 * @details 初始化 PWM 音频控制器
 *
 * @return 操作结果，0 表示成功，非 0 表示失败
 *
 * @note 必须在使用其他 PWM 音频函数前调用此函数
 * @warning 重复初始化会返回 UM_ERR_CODE_DEVICE_ALREADY_OPENED 错误
 */
int um_pwm_audio_init(void);

/**
 * @brief 去初始化 PWM 音频
 * @details 关闭 PWM 音频控制器并释放相关资源
 *
 * @return 操作结果，0 表示成功，非 0 表示失败
 *
 * @note 调用后需要重新调用 um_pwm_audio_init 才能再次使用 PWM 音频功能
 */
int um_pwm_audio_deinit(void);

/**
 * @brief PWM 音频数据播放
 * @details 直接向 PWM 音频接口写入 8bit PCM 音频数据进行播放
 *
 * @param[in] data 音频数据缓冲区指针 (8bit PCM 数据)
 * @param[in] len 数据大小 (字节数)
 *
 * @return 操作结果，0 表示成功，非 0 表示失败
 *
 * @note 必须在 um_pwm_audio_init 之后调用
 * @warning data 参数不能为 NULL，len 不能为 0
 */
int um_pwm_audio_pcm_play(uint8_t* data, uint32_t len);

/**
 * @brief 停止 PWM 音频播放
 * @details 停止当前正在进行的 PWM 音频播放
 *
 * @return 操作结果，0 表示成功，非 0 表示失败
 *
 * @note 必须在 um_pwm_audio_init 之后调用
 */
int um_pwm_audio_stop(void);

int um_audio_set_volume(uint8_t vol);

uint8_t um_audio_get_volume(void);

int um_audio_volume_adjust(int16_t *pcm_buf, uint32_t frame_cnt);
/** @} */

#endif
