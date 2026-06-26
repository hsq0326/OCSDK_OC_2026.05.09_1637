#ifndef __WG_KEY_H__
#define __WG_KEY_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include "string.h"
#include "um_gpio.h"

#define WG_KEY_LOW                 1

#define KEY_BUFFER_MAX  11

extern uint8_t save_key_input[KEY_BUFFER_MAX];

typedef enum  {
	LED_RED = 0,
	LED_GREEN,
}led_type_e;

typedef enum WG_Bit_Typdef {
	WG_BIT_0 = 0,
	WG_BIT_1,
}WG_Bit_e;

typedef enum WG_IO_Typedef {
	WG_D0 = 0,
	WG_D1,
}WG_IO_e;

typedef int WGIO_NUM;

typedef struct wg_io {
	WGIO_NUM gpio_num;
}io_s;

typedef enum {
    DOOR_STATUS_CLOSE = 0,
    DOOR_STATUS_OPEN
}door_real_status;

void wg_key_int(void);
void wg_key_enable_irq(void);
void wg_key_disable_irq(void);
// void touch_sw_gpio_init(void);
void check_wg_gpio(WG_IO_e io, WG_Bit_e gpio_value, io_s *pwg_io);
uint32_t check_wg_ok(uint64_t data,uint32_t bitCount);

void app_check_wg_in_timer_handler(void);

uint32_t wg_key_get_bit_count(void);
uint64_t wg_key_get(void);

void card_log_Instruction(int state_ret, uint32_t card, uint32_t userid);

void led_control(led_type_e type, bool isOn, uint32_t time_ms);

void reader_io_check(void);

bool gpio_read_state(um_gpio_num_e num);

void wg_findcard(void);

void wg_encode(uint8_t *data, uint8_t size);

#ifdef __cplusplus
}
#endif

#endif