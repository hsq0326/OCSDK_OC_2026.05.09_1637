#ifndef _PCF8563_H_
#define _PCF8563_H_


#include <time.h> 
#include <stdlib.h>

#define RTC_I2C_DEVICE_ADDR	    (0x51)

uint32_t rtc_get_time_pcf8563(struct tm *time);
void rtc_set_time_pcf8563(const uint8_t *time, bool bcd_flag);

uint32_t fdb_get_time_func(void);

uint32_t time_tm_to_stamp(struct tm *t);

struct tm *  time_string_to_tm(const char *string,struct tm *time);

time_t  time_string_to_stamp(const char *string);

void time_stamp_to_tm(time_t time,struct tm *tm);

void um_i2c_init(void);

#endif