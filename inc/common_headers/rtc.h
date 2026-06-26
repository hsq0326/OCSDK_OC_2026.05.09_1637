/**
 * Copyright (c) @CompanyNameMagicTag 2024-2024. All rights reserved. \n
 *
 * Description: RTC DRIVER INTERFACE. \n
 * Author: @CompanyNameTag \n
 * History: \n
 * 2022-10-20, Create file. \n
 */

#ifndef __RTC_H__
#define __RTC_H__

#include <stdint.h>
#include <stddef.h>
#include "errcode.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif /* __cplusplus */
#endif /* __cplusplus */

#define RTC_CLOCK_SPEED   rtc_get_freq()
#define MINIMUM_RTC_DELAY 4
#define RTC_MS_IN_SECOND  1000
#define RTC_US_IN_MS      1000
#define RTC_100US_IN_MS   10

/* The max value the 48 bit RTC can be */
#define RTC_MAX 0x0000ffffffffffffull

/**
 * @brief Used to pass a timer handle around
 */
typedef void *rtc_handle;

typedef void (*rtc_timer_callback)(void);

typedef errcode_t (*rtc_timer_track)(uint16_t track_type, uint32_t entry, uint16_t data0, uint32_t data1);

/**
 * RTC flag for soc.
 */
typedef enum {
    RTC_FLAG_NORMAL = 0,
    RTC_FLAG_PERMANENT, /* the flag to make sure there is enough resource for caller */
    RTC_FLAG_PERIOD, /* the flag to make sure there is enough resource for caller */
    RTC_FLAG_MAX, /* the flag indicates if callback has params */
} rtc_flag;

/**
 * A linked list structure for the RTC timer
 */
typedef struct rtc_timer_info {
    uint64_t callback_delay;
    uint64_t callback_time;
    void *callback_func;
    rtc_handle timer_key;
    struct rtc_timer_info *prev;
    struct rtc_timer_info *next;
    uint8_t flag;
} rtc_timer_info;

typedef enum {
    CURRENT_TIME_FIELD_UPDATED = 0x01,
    CURRENT_TIME_ZONE_FIELD_UPDATED = 0x02,
    CURRENT_TIME_SAVING_TIME_FIELD_UPDATED = 0x04,
} updated_time_fields_mode;

/**
 * @brief Initialize the basic configuration of the RTC
 * @param rtc_timer_items the rtc timer items space
 * @param rtc_timer_count the rtc timer count
 * @param addr the rtc base regs addr.
 */
void rtc_device_init(rtc_timer_info *rtc_timer_items, uint32_t rtc_timer_count, uintptr_t addr);

/**
 * @brief Initialises the RTC timer
 */
void rtc_init(void);

/**
 * @brief Unlike the bellow functions this will add a timer at the specified RTC time
 * @param rtc_time The time rtc time to fire this timer
 * @param callback_func the function to call once the wait is done
 * @param flag the feature of rtc
 * @return the handler to the timer - NULL = failed
 */
rtc_handle rtc_add_at(uint64_t rtc_time, rtc_timer_callback callback_func, rtc_flag flag);

/**
 * @brief Add a new timer to the timer list
 * @param callback_delay - how many clock cycles to wait
 * @param callback_func the function to call once the wait is done
 * @param flag - the feature of rtc
 * @return the handler to the timer - NULL = failed
 */
rtc_handle rtc_add(uint64_t callback_delay, rtc_timer_callback callback_func, rtc_flag flag);

/**
 * @brief Reset a permanent timer to the timer list
 * @param timer_id The timer id that you wish to reset
 * @param callback_delay - how many clock cycles to wait
 * @param callback_func the function to call once the wait is done
 * @return 0 on success, -1 otherwise - a failure indicates that the timer did not exist
 */
errcode_t rtc_reset(rtc_handle timer_id, uint64_t callback_delay, rtc_timer_callback callback_func);

/**
 * @brief Reset a permanent timer to the timer list
 * @param timer_id The timer id that you wish to reset
 * @param callback_delay - how many 100us to wait
 * @param callback_func the function to call once the wait is done
 * @return 0 on success, -1 otherwise - a failure indicates that the timer did not exist
 */
errcode_t uapi_rtc_reset_100us(rtc_handle timer_id, uint32_t callback_delay, rtc_timer_callback callback_func);

/**
 * @brief Reset a permanent timer to the timer list
 * @param timer_id The timer id that you wish to reset
 * @param callback_delay - how many ms to wait
 * @param callback_func the function to call once the wait is done
 * @return 0 on success, -1 otherwise - a failure indicates that the timer did not exist
 */
errcode_t rtc_reset_ms(rtc_handle timer_id, uint32_t callback_delay, rtc_timer_callback callback_func);

/**
 * @brief Reset a permanent timer to the timer list
 * @param timer_id The timer id that you wish to reset
 * @param callback_delay - how many seconds to wait
 * @param callback_func the function to call once the wait is done
 * @return 0 on success, -1 otherwise - a failure indicates that the timer did not exist
 */
errcode_t rtc_reset_s(rtc_handle timer_id, uint32_t callback_delay, rtc_timer_callback callback_func);

/**
 * @brief Add a new timer to the timer list
 * @param callback_delay - how many 100us to wait
 * @param callback_func the function to call once the wait is done
 * @param flag - the feature of rtc
 * @return the handler to the timer - NULL = failed
 */
rtc_handle uapi_rtc_add_100us(uint32_t callback_delay, rtc_timer_callback callback_func, rtc_flag flag);

/**
 * @brief Add a new timer to the timer list
 * @param callback_delay - how many ms to wait
 * @param callback_func the function to call once the wait is done
 * @param flag - the feature of rtc
 * @return the handler to the timer - NULL = failed
 */
rtc_handle rtc_add_ms(uint32_t callback_delay, rtc_timer_callback callback_func, rtc_flag flag);

/**
 * @brief Add a new timer to the timer list
 * @param callback_delay - how many seconds to wait
 * @param callback_func the function to call once the wait is done
 * @param flag - the feature of rtc
 * @return the handler to the timer - NULL = failed
 */
rtc_handle rtc_add_s(uint32_t callback_delay, rtc_timer_callback callback_func, rtc_flag flag);

/**
 * @param timer_id The timer id that you wish to stop
 * @return 0 on success, -1 otherwise - a failure indicates that the timer did not exist
 */
errcode_t rtc_stop(rtc_handle timer_id);
/**
 * @param timer_id The timer id that you wish to delete
 * @return 0 on success, -1 otherwise - a failure indicates that the timer did not exist
 */
errcode_t rtc_delete(rtc_handle timer_id);

/**
 * @brief Read lower 32 bits of RTC
 * @return lower 32 bits of RTC
 */
uint32_t rtc_get_time_lsbs(void);

/**
 * @brief Gets the current RTC time value
 * @return the RTC time
 */
uint64_t rtc_get_time(void);

/**
 * @brief Gets the current RTC time in us
 * @return the RTC time in us
 */
uint64_t rtc_get_time_us(void);

/**
 * @brief Gets the current RTC time in ms
 * @return the RTC time in ms
 */
uint64_t rtc_get_time_ms(void);

/**
 * @brief Gets the current RTC time in whole seconds
 * @return the RTC time in whole seconds
 */
uint32_t rtc_get_time_s(void);

/**
 * @brief Converts the given time period, in microseconds, to the number of RTC ticks which are guaranteed
 * to cover that time period.  Takes into account that the request can occur anywhere within
 * the current RTC timer tick.
 * @param time_period_in_us The time period, in microseconds, to convert into RTC ticks
 * @return The number of RTC ticks required to cover the specified timer period
 */
uint64_t rtc_convert_time_to_ticks(uint64_t time_period_in_us);

/**
 * @brief Obtains the RTC clock tick for some specified time in the future
 * @param time_period_in_ticks How long into the future to obtain an RTC time
 * @return The future RTC time, in ticks
 */
uint64_t rtc_get_future_time(uint64_t time_period_in_ticks);

/**
 * @brief get rtc frequency
 * @return current rtc frequency
 */
uint32_t rtc_get_freq(void);

/**
 * @brief used to convert from MS to RTC
 * @param rtc_ms input MS
 * @return RTC ticks
 */
uint64_t rtc_ms_convert_to_rtc(uint32_t rtc_ms);

/**
 * @brief used to convert from 100US to RTC
 * @param rtc_ms input US
 * @return RTC ticks
 */
uint64_t rtc_100us_convert_to_rtc(uint32_t rtc_100us);

/**
 * @brief set next interrupt rtc counter
 */
void set_next_rtc_timer_interrupt(void);

/* uapi start */
#define uapi_rtc_stop      rtc_stop
#define uapi_rtc_delete    rtc_delete
#define uapi_rtc_add_ms    rtc_add_ms
#define uapi_rtc_add_s     rtc_add_s
#define uapi_rtc_reset_ms  rtc_reset_ms
#define uapi_rtc_reset_s   rtc_reset_s

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif
