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
#include "um_spi.h"
#include <stdio.h>
#include <string.h>
#include "um_sys.h"
#include "um_gpio.h"

#define SPI1_TXD_PIN UM_GPIO_NUM_43
#define SPI1_RXD_PIN UM_GPIO_NUM_41
#define SPI1_CLK_PIN UM_GPIO_NUM_40
#define SPI1_CSN_PIN UM_GPIO_NUM_42

int um_spi_demo_main(void)
{
    um_spi_cfg_t spi_cfg;
    memset(&spi_cfg, 0, sizeof(spi_cfg));

    // 配置SPI参数
    spi_cfg.mode = UM_SPI_MODE_MASTER;
    spi_cfg.work_mode = UM_SPI_WORK_MODE_0;
    spi_cfg.data_width = UM_SPI_DATA_WIDTH_8BIT;
    spi_cfg.clk = UM_SPI_CLK_1MHZ;
    spi_cfg.timeout_ms = 1000;
    
    um_gpio_cfg_t cfg = {
        .mode = UM_GPIO_MODE_ALTERNATE_1,
        .direction = UM_GPIO_DIRECTION_OUTPUT,
        .pull = UM_GPIO_PULL_NONE
    };

    um_gpio_init(SPI1_TXD_PIN, &cfg);
    um_gpio_init(SPI1_RXD_PIN, &cfg);
    um_gpio_init(SPI1_CLK_PIN, &cfg);
    um_gpio_init(SPI1_CSN_PIN, &cfg);
    um_gpio_ie_set(SPI1_RXD_PIN, UM_GPIO_IE_1);

    if (um_spi_open(UM_SPI_DEV_1, &spi_cfg) != UM_ERR_OK) {
        um_uart_printf("Failed to open SPI0\n");
        return -1;
    }

    uint8_t tx_buf[] = {"hello,spi write in waitting for response"};
    if (um_spi_write(UM_SPI_DEV_1, tx_buf, sizeof(tx_buf)) != UM_ERR_OK) {
        um_uart_printf("SPI write failed\n");
        um_spi_close(UM_SPI_DEV_1);
        return -1;
    }
    um_uart_printf("SPI write success\n");

    uint8_t rx_buf[4] = {0};
    if (um_spi_read(UM_SPI_DEV_1, rx_buf, sizeof(rx_buf)) != UM_ERR_OK) {
        um_uart_printf("SPI read failed\n");
        um_spi_close(UM_SPI_DEV_1);
        return -1;
    }
    um_uart_printf("SPI read success, data: %02X %02X %02X %02X\n", rx_buf[0], rx_buf[1], rx_buf[2], rx_buf[3]);

    uint8_t reg_addr = 0x10;
    uint8_t reg_val = 0;
    if (um_spi_write_then_read(UM_SPI_DEV_1, &reg_addr, 1, &reg_val, 1) != UM_ERR_OK) {
        um_uart_printf("SPI write_then_read failed\n");
        um_spi_close(UM_SPI_DEV_1);
        return -1;
    }
    um_uart_printf("SPI write_then_read success, reg[0x10]=0x%02X\n", reg_val);

    // 获取SPI设备信息
    um_spi_cfg_t info;
    if (um_spi_get_info(UM_SPI_DEV_1, &info) == UM_ERR_OK) {
        um_uart_printf("SPI info: mode=%d, work_mode=%d, data_width=%d, clk=%d, timeout_ms=%d\n",
            info.mode, info.work_mode, info.data_width, info.clk, info.timeout_ms);
    }

    // 关闭SPI
    um_spi_close(UM_SPI_DEV_1);
    return 0;
}


