#ifndef __USER_H__
#define __USER_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "stdint.h"
#include "stdbool.h"
#include "time.h"

int32_t gpio_init(void);

uint8_t Judge_The_Current_State(uint8_t normally_op_or_cl);
void beep_open(uint32_t time_ms);
void beep_close(void);
void beep_serial(int times, uint32_t ms);
void beep_serial_handler(void);
void beep_serial_tick_handler(void);

void app_lock_close_timer_handler(void);
void relay_open(uint32_t time_s);
void Open_allow(void);
void Close_allow(void);
void check_relay_open(uint32_t time_s);
void Mode_Led_lock(uint8_t mode);
#if 1
uint8_t checkCardLevel(uint8_t * cardData, uint8_t devid);
#endif
bool check_admin_password(const uint8_t *password);
void ntohl(uint32_t *src,int n);
void memcpy_with_netorder(void *dst,const void *src,uint32_t n);
uint32_t my_atoi(const char* src);
void HexToStr(uint8_t *pbDest, uint8_t *pbSrc, int nLen);
void StrToHex(uint8_t *pbDest, uint8_t *pbSrc, int nLen);
void StrToDec(uint8_t *pbDest, uint8_t *pbSrc, int nLen);
void str2hex(char* str, char* hex);
void uppertolower(char* src, char* dest, uint32_t SrcLen);
int mfkey_decode(uint8_t *src_key, uint8_t *dest_key);

void delay_us(uint32_t us);

void um_set_cfun(uint8_t state);

void copy_time_funtion(uint8_t* time_n, struct tm *newtime);

char *time_tm_to_string( char *string,int32_t size,struct tm *time);

#ifdef __cplusplus
}
#endif

#endif