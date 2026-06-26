#include "um_tts_res_config.h"

const uint8_t* oc_get_tts_res(void)
{
    #if UM_OC_TTS_RES_8K_SAMPLE_EN
        return get_tts_8k_res();
    #elif UM_OC_TTS_RES_16K_SAMPLE_EN
        return get_tts_16k_res();
    #else
        return NULL;
    #endif
}

