/**
 * @file um_tts_res_config.h
 * @brief TTS (Text-to-Speech) resource configuration header file
 * 
 * This file provides configuration macros and function declarations for TTS resource management.
 * It supports both 8kHz and 16kHz sample rate configurations.
 */

#ifndef UM_TTS_RES_CFG_H
#define UM_TTS_RES_CFG_H

#include <stdint.h>
#include <stdio.h>

/**
 * @brief Enable 8kHz sample rate TTS resource support
 * @value 1: Enabled, 0: Disabled
 */
#define UM_OC_TTS_RES_8K_SAMPLE_EN 0

/**
 * @brief Enable 16kHz sample rate TTS resource support
 * @value 1: Enabled, 0: Disabled
 */
#define UM_OC_TTS_RES_16K_SAMPLE_EN 1

/**
 * @brief Get TTS resource for 8kHz sample rate
 * @return Pointer to the 8kHz TTS resource data
 */
const uint8_t* get_tts_8k_res(void);

/**
 * @brief Get TTS resource for 16kHz sample rate
 * @return Pointer to the 16kHz TTS resource data
 */
const uint8_t* get_tts_16k_res(void);

/**
 * @brief Get TTS resource based on current configuration
 * 
 * This function returns the appropriate TTS resource pointer based on the
 * enabled sample rate configuration (8kHz or 16kHz).
 * 
 * @return Pointer to the configured TTS resource data
 */
const uint8_t* oc_get_tts_res(void);

#endif

