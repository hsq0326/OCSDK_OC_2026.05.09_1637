#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <errno.h>
#include "um_os.h"
#include "um_sys.h"
#include "um_tts.h"
#include "um_audio.h"


#define TTS_PLAY_BUF_8BIT_LEN   1024*20
#define TTS_PLAY_BUF_MAX_CNT    10

static uint8_t* s_play_buf = NULL;
static int s_tts_frame_cnt = 0;
static int s_tts_buf_size = 0;


extern void uart_log(const char * fmt, ...);

static void pcm_i16_to_u8(uint8_t *input, uint8_t *output, uint32_t len_bytes) 
{
    uint8_t low_byte = 0;
    uint8_t high_byte = 0;
    int16_t sample = 0;
    uint32_t num_samples = 0;
    uint32_t i = 0;
    int32_t temp = 0;
    uint8_t value = 0;
    
    num_samples = len_bytes / 2;

    for (i = 0; i < num_samples; i++) 
    {
        low_byte = input[2 * i];
        high_byte = input[2 * i + 1];
        
        sample = (int16_t)((high_byte << 8) | low_byte);
        
        temp = (int32_t)sample + 32768;
        value = (uint8_t)(temp >> 8);
        
        output[i] = value;
    }
}

static int tts_data_callback(int size, void *buffer)
{
    int ret = 0;
    uint8_t* pcm_data = (uint8_t*)buffer;

    pcm_i16_to_u8(pcm_data, s_play_buf + s_tts_buf_size, size);
    s_tts_frame_cnt++;
    s_tts_buf_size += size/2;
    
    uart_log("s_tts_frame_cnt %d",s_tts_frame_cnt);
    
    if(s_tts_frame_cnt >= TTS_PLAY_BUF_MAX_CNT)
    {
        ret = um_pwm_audio_pcm_play(s_play_buf, s_tts_buf_size);
        if(ret != UM_ERR_OK)
        {
            uart_log("tts_data_callback um_pwm_audio_pcm_play fail: %d", ret);
        }
        s_tts_frame_cnt = 0;
        s_tts_buf_size = 0;
    }

    return ret;
}

static void tts_status_cb(int status)
{
    if(status == UM_TTS_STATUS_FAIL)
    {
        uart_log("UM_TTS_STATUS_FAIL");
    }
    else if(status == UM_TTS_STATUS_SUCCESS)
    {
        uart_log("UM_TTS_STATUS_SUCCESS");
        if(s_tts_frame_cnt > 0 && s_tts_buf_size > 0)
        {
            int ret = um_pwm_audio_pcm_play(s_play_buf, s_tts_buf_size);
            if(ret != UM_ERR_OK)
            {
                uart_log("tts_status_cb um_pwm_audio_pcm_play fail: %d", ret);
            }
            s_tts_frame_cnt = 0;
            s_tts_buf_size = 0;
        }
    }
    else
    {
        return;
    }
}

void tts_demo_task(void)
{
    int ret = 0;
    char ttsdata[] = "讯飞语音播放测试123456";

    ret = um_pwm_audio_init();
    uart_log("um_pwm_audio_init ret %d", ret);
    if(ret != UM_ERR_OK)
    {
        return;
    }

    s_play_buf = malloc(TTS_PLAY_BUF_8BIT_LEN);
    if(s_play_buf == NULL)
    {
        um_pwm_audio_deinit();
        return;
    }
    memset(s_play_buf, 0, TTS_PLAY_BUF_8BIT_LEN);
    
    ret = um_tts_init(tts_data_callback);
    uart_log("um_tts_init ret %d", ret);
    if(ret != UM_ERR_OK)
    {
        free(s_play_buf);
        um_pwm_audio_deinit();
        return;
    }

    s_tts_frame_cnt = 0;
    s_tts_buf_size = 0;
    ret = um_tts_play(ttsdata, strlen(ttsdata), UM_TTS_LANGUAGE_AUTO, 
                    UM_TTS_CODETYPE_UTF8, UM_TTS_ROLE_XIAOYAN, UM_TTS_READDIGIT_NUMBER, 
                    TTS_VOICE_SPEED_DEFAULT, TTS_VOICE_PITCH_DEFAULT, tts_status_cb);
    uart_log("um_tts_play ret %d", ret);
}

void um_tts_demo_init(void)
{
    osThreadAttr_t attr;
    memset(&attr, 0, sizeof(osThreadAttr_t));
    attr.name = "um_tts_demo";
    attr.stack_size = 4096;
    attr.priority = osPriorityNormal;
    osThreadNew((osThreadFunc_t)tts_demo_task, 0, &attr);
    return;
}
