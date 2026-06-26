/*
 * iic_key.h
 *
 *  Created on: May 13, 2026
 *      Author: Administrator
 */

#ifndef INCLUDE_IIC_KEY_H_
#define INCLUDE_IIC_KEY_H_

#include "stdint.h"

#define KEY_I2C_DEVICE_ADDR (0x38)

#define JR9016_KEY_I2C_DEVICE_ADDR  (0x53)

#define JR9016_READKEY_REG_ADDR (0xA7)

#define BS83B16C_READKEY_REG_ADDR  (0x08)

extern volatile char g_key_value;      // 存储读取到的键值

// void read_key_val(void);
char read_key_val(void);

void key_task(char key_value);

uint32_t i2c_key_event_wait(void);

void i2c_key_task(void);

void iic_key_init(void);

void touch_ic_detect(void);
#endif /* INCLUDE_IIC_KEY_H_ */
