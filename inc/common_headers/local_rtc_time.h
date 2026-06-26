/*
 * Copyright (c) CompanyNameMagicTag 2023-2024. All rights reserved.
 * Description:  local rtc file.
 * Author:
 * Create:
 */

#ifndef __LOCAL_RTC_TIME_H__
#define __LOCAL_RTC_TIME_H__
#include "soc_types.h"
#include "time.h"
#include "rtc.h"
#ifdef BUILD_APPLICATION_CORE
typedef struct {
    uint64_t rtc_time_ticks_of_last_update;
    uint64_t unix_time_of_last_update;
    int8_t   current_time_zone;
    uint8_t  daylight_saving_time;
} rtc_current_time_info;

extern uint32_t g_magic_num;
extern rtc_current_time_info g_current_time_info;

/**
 * @brief get current local rtc time.
 * @param
 * @return local rtc time.
 */
int64_t get_current_time(void);

/**
 * @brief get current local rtc time ms.
 * @param
 * @return local rtc time ms.
 */
uint64_t get_current_time_ms(void);

/**
 * @brief set current local rtc time.
 * @param current_time: current utc timestamp.
 * @param time_zone:  time zone info +-32.
 * @param daylight_saving_time: daylight saving time flag.
 * @param updated_time_fields: update daylight saving time or time zone flag, val updated_time_fields_mode.
 * @return.
 */
void rtc_set_current_time(uint64_t current_time, uint8_t time_zone, uint8_t daylight_saving_time,
                          uint8_t updated_time_fields);

/**
 * @brief set current local rtc time ms.
 * @param
 * @return current time zone info.
 */
int8_t rtc_get_time_zone(void);

/**
 * @brief set current local rtc time ms.
 * @param
 * @return current daylight saving time info.
 */
uint8_t rtc_get_daylight_saving_time(void);

void current_time_info_init(void);
#else
#define RTC_MAX_FREQUENCY 50000
#define RTC_MIN_FREQUENCY 20000
#define HAL_RTC_DEFAULT_REF_CLOCK_FREQ 32768
#define CAL_FREQ_BIT 16
#define CAL_FREQ_MASK 0xFFFF0000
#define CAL_INT_BIT 15
#define CAL_INT_MASK 0x00008000
#define CAL_FRAC_MASK 0x00007FFF
#define PROT_RTC_CALI_REG_ADDR (*(volatile unsigned long *)(0x30060030))
void rtc_calibration_for_protocol(uint32_t rtc_real_freq);
#endif
#endif
