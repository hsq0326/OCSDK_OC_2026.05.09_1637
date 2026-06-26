/************************************************************************************************
 * Copyright (C), 2020-2025, UNIONMAN Tech. Co., Ltd. 
 ************************************************************************************************
 * File Name  : um_uart_demo.c
 * Abstract   : 
 * Version    : 1.0.0
 * Author     : UM
 * Date       : 2025-07-21
 * Modifies   : [2025-07-21]新增[Author:UM]
************************************************************************************************/
#include "um_adc.h"
#include <stdio.h>
#include "um_sys.h"

int um_adc_demo_main(void)
{
    uint32_t voltage = 0;

    // 初始化ADC模块
    if (um_adc_init() != UM_ERR_OK) {
        um_uart_printf("ADC init failed\n");
        return -1;
    }

    // 读取ADC通道0电压
    if (um_adc_read(UM_ADC_0, &voltage) == UM_ERR_OK) {
        um_uart_printf("ADC0 voltage: %u mV\n", voltage);
    } else {
        um_uart_printf("ADC0 read failed\n");
    }

    // 读取ADC通道1电压
    if (um_adc_read(UM_ADC_1, &voltage) == UM_ERR_OK) {
        um_uart_printf("ADC1 voltage: %u mV\n", voltage);
    } else {
        um_uart_printf("ADC1 read failed\n");
    }

    // 读取电池电压
    if (um_adc_vbat_read(&voltage) == UM_ERR_OK) {
        um_uart_printf("VBAT voltage: %u mV\n", voltage);
    } else {
        um_uart_printf("VBAT read failed\n");
    }

    // 去初始化ADC模块
    um_adc_deinit();

    return 0;
}



