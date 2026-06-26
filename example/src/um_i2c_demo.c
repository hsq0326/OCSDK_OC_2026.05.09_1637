#include "um_i2c.h"
#include <stdio.h>
#include <string.h>
#include "um_sys.h"
#include "um_gpio.h"

#define I2C_DEV         UM_I2C_DEV_0
#define SLAVE_ADDR      0x50        // 示例从设备地址
#define WRITE_LEN       4
#define READ_LEN        4
#define I2C_SDA_PIN     UM_GPIO_NUM_39
#define I2C_SCL_PIN     UM_GPIO_NUM_38

int um_i2c_demo_main(void)
{
    int32_t ret = 0;
    uint8_t write_buf[WRITE_LEN] = {0x01, 0x02, 0x03, 0x04};
    uint8_t read_buf[READ_LEN] = {0};
    um_i2c_cfg_t cfg = {
        .addr_type = UM_I2C_ADDR_TYPE_7BIT,
        .mode = UM_I2C_MODE_MASTER,
        .clk = UM_I2C_CLK_100KHZ,
        .timeout_ms = 1000
    };

    um_gpio_cfg_t gpio_cfg = {
        .mode = UM_GPIO_MODE_ALTERNATE_1, 
        .direction = UM_GPIO_DIRECTION_OUTPUT,
        .pull = UM_GPIO_PULL_UP
    };

    um_gpio_init(I2C_SDA_PIN, &gpio_cfg);
    um_gpio_init(I2C_SCL_PIN, &gpio_cfg);
    um_gpio_ie_set(I2C_SDA_PIN, UM_GPIO_IE_1);
    um_gpio_ie_set(I2C_SCL_PIN, UM_GPIO_IE_1);

    // 打开I2C设备
    if (um_i2c_open(I2C_DEV, &cfg) != UM_I2C_OK) {
        um_uart_printf("I2C open failed!\n");
        return -1;
    }

    // 写数据到从设备
    if ((ret = um_i2c_write(I2C_DEV, SLAVE_ADDR, write_buf, WRITE_LEN)) != UM_I2C_OK) {
        um_uart_printf("I2C write failed! ret = %d\n", ret);
        um_i2c_close(I2C_DEV);
        return -1;
    }
    um_uart_printf("I2C write success!\n");

    // 读数据从从设备
    if (um_i2c_read(I2C_DEV, SLAVE_ADDR, read_buf, READ_LEN) != UM_I2C_OK) {
        um_uart_printf("I2C read failed!\n");
        um_i2c_close(I2C_DEV);
        return -1;
    }
    um_uart_printf("I2C read success! Data: ");
    for (int i = 0; i < READ_LEN; i++) {
        um_uart_printf("%02X ", read_buf[i]);
    }
    um_uart_printf("\n");

    // 关闭I2C设备
    um_i2c_close(I2C_DEV);

    return 0;
}
