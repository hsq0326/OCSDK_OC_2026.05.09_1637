/************************************************************************************************
 * Copyright (C), 2020-2025, UNIONMAN Tech. Co., Ltd. 
 ************************************************************************************************
 * File Name  : um_gpio_demo.c
 * Abstract   : 
 * Version    : 1.0.0
 * Author     : UM
 * Date       : 2025-07-21
 * Modifies   : [2025-07-21]新增[Author:UM]
************************************************************************************************/
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <errno.h>
#include "um_os.h"
#include "soc_socket.h"
#include "um_gpio_demo.h"
#include "um_gpio.h"
#include "um_sys.h"
#include "um_uart.h"

void GPIO_isr_callback(um_gpio_num_e pin, uint32_t param)
{
    static int32_t change = 0;
    um_uart_printf("GPIO %d isr active，param=%u\n", pin, param);

    if(change % 2 == 0)
    {
        um_gpio_set_level(UM_GPIO_NUM_29, UM_GPIO_LEVEL_HIGH);
    }
    else
    {
        um_gpio_set_level(UM_GPIO_NUM_29, UM_GPIO_LEVEL_LOW);
    }
    change++;
}

int um_gpio_demo_main(void)
{
    int32_t ret;
    um_gpio_cfg_t cfg = {
        .mode = UM_GPIO_MODE_ALTERNATE_0, // 普通GPIO模式
        .direction = UM_GPIO_DIRECTION_OUTPUT,
        .pull = UM_GPIO_PULL_NONE
    };
    // 1. 初始化GPIO29
    ret = um_gpio_init(UM_GPIO_NUM_29, &cfg);
    if (ret != 0) {
        um_uart_printf("GPIO29 初始化失败，错误码：%d\n", ret);
        return -1;
    }
    // 2. 设置GPIO29为高电平
    ret = um_gpio_set_level(UM_GPIO_NUM_29, UM_GPIO_LEVEL_HIGH);
    if (ret != 0) {
        um_uart_printf("GPIO29 设置高电平失败，错误码：%d\n", ret);
    }
    
    // 3. 读取GPIO29电平
    um_gpio_level_e level;
    ret = um_gpio_get_level(UM_GPIO_NUM_29, &level);
    if (ret == 0) {
        um_uart_printf("GPIO29 level:%s\n", level == UM_GPIO_LEVEL_HIGH ? "h" : "l");
    } else {
        um_uart_printf("GPIO29 read level fail，ret:%d\n", ret);
    }
    
    cfg.mode = UM_GPIO_MODE_ALTERNATE_0;
    cfg.direction = UM_GPIO_DIRECTION_INPUT;
    cfg.pull = UM_GPIO_PULL_DOWN;
    ret = um_gpio_init(UM_GPIO_NUM_14, &cfg);
    if (ret != 0) {
        um_uart_printf("GPIO14 init fail，err code：%d\n", ret);
        return -1;
    }
    um_gpio_ie_set(UM_GPIO_NUM_14, UM_GPIO_IE_1);
    ret = um_gpio_register_isr(UM_GPIO_NUM_14, UM_GPIO_INT_TRIG_BOTH_EDGES, GPIO_isr_callback);
    if (ret != 0) {
        um_uart_printf("GPIO14 isr fail error code:%d\n", ret);
    } else {
        um_gpio_disable_isr(UM_GPIO_NUM_14);
        um_gpio_clear_isr(UM_GPIO_NUM_14);
        ret = um_gpio_enable_isr(UM_GPIO_NUM_14);
        if (ret != 0) {
            um_uart_printf("GPIO14 isr fail error code:%d\n", ret);
        }
    }

    return 0;
}

