#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <errno.h>
#include "time.h"
#include "um_os.h"
#include "um_sys.h"
#include "um_log.h"
#include "um_rtc.h"


#define UM_RTC_DEBUG(fmt, args...) do { UM_LOG_DEBUG("[um_rtc] "fmt, ##args); UM_LOG_DEBUG("\r\n");} while(0)

void rtc_alram_callback(void)
{
    UM_RTC_DEBUG("%s run", __func__);
}

void um_rtc_demo(void)
{
    int32_t ret = 0;
    uint64_t current_sec;
    int32_t current_timezone;
    time_t curr_sec;
    struct tm *curr_tm = NULL;
    um_rtc_handle handle = NULL;

    UM_RTC_DEBUG("%s begin", __func__);
    current_sec = um_rtc_get_current_time();
    current_timezone = um_rtc_get_timezone();
    UM_RTC_DEBUG("current_sec %llu", current_sec);
    UM_RTC_DEBUG("current_timezone %d", current_timezone);

    curr_sec = current_sec + current_timezone * 15* 60;
    curr_tm = gmtime(&curr_sec);
    UM_RTC_DEBUG("date %04d/%02d/%02d %02d:%02d:%02d", curr_tm->tm_year + 1900, curr_tm->tm_mon + 1, curr_tm->tm_mday, \
        curr_tm->tm_hour, curr_tm->tm_min, curr_tm->tm_sec);

    uint64_t rtc_time = um_rtc_get_time();
    uint64_t rtc_time_us = um_rtc_get_time_us();
    uint64_t rtc_time_ms = um_rtc_get_time_ms();
    uint32_t rtc_time_s = um_rtc_get_time_s();
    uint32_t os_ticks = osKernelGetTickCount();
    uint32_t os_freq = osKernelGetTickFreq();
    uint64_t os_ms = (uint64_t)os_ticks * 1000ULL / os_freq;
    UM_RTC_DEBUG("get rtc time %llu us %llu ms %llu s %u", rtc_time, rtc_time_us, rtc_time_ms, rtc_time_s);
    UM_RTC_DEBUG("rtc ticks %llu , %llu ", um_rtc_convert_time_to_ticks(rtc_time_us), um_rtc_ms_convert_to_rtc(rtc_time_ms));
    UM_RTC_DEBUG("os_ticks %u, os_freq %u, os_ms %llu", os_ticks, os_freq, os_ms);
    UM_RTC_DEBUG("osMs2Tick %llu", osMs2Tick(os_ms));

    ret = um_rtc_set_current_time(current_sec + 3600);
    UM_RTC_DEBUG("um_rtc_set_current_time ret %ld", ret);
    current_sec = um_rtc_get_current_time();
    UM_RTC_DEBUG("current_sec %llu", current_sec);
    ret = um_rtc_set_timezone(36);
    UM_RTC_DEBUG("um_rtc_set_timezone ret %ld", ret);

    current_sec = um_rtc_get_current_time();
    current_timezone = um_rtc_get_timezone();
    UM_RTC_DEBUG("current_sec %llu", current_sec);
    UM_RTC_DEBUG("current_timezone %d", current_timezone);

    ret = um_rtc_timer_create(&handle, UM_RTC_TIMEOUT_TYPE_MS, 60*1000, rtc_alram_callback, UM_RTC_FLAG_PERMANENT);
    UM_RTC_DEBUG("um_rtc_timer_create ret %ld", ret);
    osDelay(62*1000);

    ret = um_rtc_timer_reset(handle, UM_RTC_TIMEOUT_TYPE_MS, 3*1000, rtc_alram_callback);
    UM_RTC_DEBUG("um_rtc_timer_reset ret %ld", ret);
    osDelay(5*1000);

    ret = um_rtc_timer_stop(handle);
    UM_RTC_DEBUG("um_rtc_timer_stop ret %ld", ret);
    ret = um_rtc_timer_delete(handle);
    UM_RTC_DEBUG("um_rtc_timer_delete ret %ld", ret);

    UM_RTC_DEBUG("%s end", __func__);
    return;
}

