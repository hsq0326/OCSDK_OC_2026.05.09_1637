#ifndef _USER_TIMER_H_
#define _USER_TIMER_H_

#ifdef __cplusplus
extern "C" {
#endif
#include "stdint.h"

uint32_t get_sys_time(void);
void ostimer_init(void);
void base_ostimer_init(void);
uint32_t get_sys_time(void);


#ifdef __cplusplus
}
#endif

#endif