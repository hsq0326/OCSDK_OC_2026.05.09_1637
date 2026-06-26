#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <errno.h>
#include "um_os.h"
#include "um_sys.h"
#include "um_log.h"
#include "um_gpio.h"
#include "um_uart.h"

#ifndef unused
#define unused(var) do { (void)(var); } while (0)
#endif

/* 
*  uart0 默认是debug口，可以通过debugkits 工具抓log。
*  uart2 是lp_uart ,默认是物理AT串口。
*  uart2 可以作为唤醒源，可以配置在低功耗下使用，uart0 和 uart1 不能在低功耗下使用
*/

//关闭测试接口功能 UM_UART_API_TEST
//#define UM_UART_API_TEST

#define UM_UART_DEBUG(fmt, args...) do { UM_LOG_DEBUG("[um_uart] "fmt, ##args); UM_LOG_DEBUG("\r\n");} while(0)
#define UM_UART_DEV0_DATA_BUFFER_SIZE 1500
#define UM_UART_DEV1_DATA_BUFFER_SIZE 1500
#define UM_UART_DEV2_DATA_BUFFER_SIZE 1500


static osEventFlagsId_t s_um_uart_dev0_event = NULL;
uint8_t *s_um_uart_dev0_rx_buffer = NULL;
static osEventFlagsId_t s_um_uart_dev1_event = NULL;
uint8_t *s_um_uart_dev1_rx_buffer = NULL;
static osEventFlagsId_t s_um_uart_dev2_event = NULL;
uint8_t *s_um_uart_dev2_rx_buffer = NULL;

void um_uart_dev0_create_queue(void)
{
    s_um_uart_dev0_event = osEventFlagsNew(NULL);
}

void um_uart_dev1_create_queue(void)
{
    s_um_uart_dev1_event = osEventFlagsNew(NULL);
}

void um_uart_dev2_create_queue(void)
{
    s_um_uart_dev2_event = osEventFlagsNew(NULL);
}

static void um_uart_dev_callback(um_uart_dev_e dev, void *param, uint32_t evt)
{
    unused(param);
    if ((evt & UM_UART_EVENT_TYPE_RX_ARRIVED) || (evt & UM_UART_EVENT_TYPE_RX_OVERFLOW)) {
        if (UM_UART_DEV_0 == dev) {
            osEventFlagsSet(s_um_uart_dev0_event, 0x1);
        } else if (UM_UART_DEV_1 == dev) {
            osEventFlagsSet(s_um_uart_dev1_event, 0x1);
        } else if (UM_UART_DEV_2 == dev) {
            osEventFlagsSet(s_um_uart_dev2_event, 0x1);
        }
    }
    return;
}

static void um_uart_dev0_callback(void *param, uint32_t evt)
{
    um_uart_dev_callback(UM_UART_DEV_0, param, evt);
    return;
}

static void um_uart_dev1_callback(void *param, uint32_t evt)
{
    um_uart_dev_callback(UM_UART_DEV_1, param, evt);
    return;
}

static void um_uart_dev2_callback(void *param, uint32_t evt)
{
    um_uart_dev_callback(UM_UART_DEV_2, param, evt);
    return;
}

static void um_uart_dev_recv_data(um_uart_dev_e dev, uint8_t* buf, uint32_t len)
{
    int32_t length = 0;
    char printfbuf[64] = {0x0};

    length = um_uart_read(dev, buf, len, 0);
    if ((length == 0) || (length < 0)) {
        return;
    }
    snprintf(printfbuf, sizeof(printfbuf) - 1, "uart%d recv len %d ,data is\n", dev, length);
    um_uart_write(dev, printfbuf, strlen(printfbuf), 0);
    um_uart_write(dev, buf, length, 0);
}

#ifdef UM_UART_API_TEST
static void um_uart_dev_recv_data_test(um_uart_dev_e dev, uint8_t* buf, uint32_t len)
{
    int32_t ret = 0;
    int32_t length = 0;
    ret = um_uart_get_rxrb_data_len(dev);
    UM_UART_DEBUG("read before get_rxrb_data_len %d", ret);
    if (ret > 10) {
        ret = um_uart_clean(dev);
        UM_UART_DEBUG("um_uart_clean %d", ret);
    }
    length = um_uart_read(dev, buf, len, 0);
    UM_UART_DEBUG("recv len %d", length);
    if ((length == 0) || (length < 0)) {
        return;
    }
    ret = um_uart_get_rxrb_data_len(dev);
    UM_UART_DEBUG("read after get_rxrb_data_len %d", ret);
}
#endif

void um_uart_dev0_recv_process(void *args)
{
    unused(args);
    if (s_um_uart_dev0_rx_buffer == NULL) {
        s_um_uart_dev0_rx_buffer = (uint8_t *)malloc(UM_UART_DEV0_DATA_BUFFER_SIZE);
        if (s_um_uart_dev0_rx_buffer == NULL) {
            return;
        }
    }
    for (;;) {
        uint32_t flags = (uint32_t)osEventFlagsWait(s_um_uart_dev0_event, 0x1, osFlagsWaitAny, osWaitForever);
        if (flags > 0) {
            #ifdef UM_UART_API_TEST
            um_uart_dev_recv_data_test(UM_UART_DEV_0, s_um_uart_dev0_rx_buffer, UM_UART_DEV0_DATA_BUFFER_SIZE);
            #else
            um_uart_dev_recv_data(UM_UART_DEV_0, s_um_uart_dev0_rx_buffer, UM_UART_DEV0_DATA_BUFFER_SIZE);
            #endif
        }
    }
}

void um_uart_dev1_recv_process(void *args)
{
    unused(args);
    if (s_um_uart_dev1_rx_buffer == NULL) {
        s_um_uart_dev1_rx_buffer = (uint8_t *)malloc(UM_UART_DEV1_DATA_BUFFER_SIZE);
        if (s_um_uart_dev1_rx_buffer == NULL) {
            return;
        }
    }
    for (;;) {
        uint32_t flags = (uint32_t)osEventFlagsWait(s_um_uart_dev1_event, 0x1, osFlagsWaitAny, osWaitForever);
        if (flags > 0) {
            um_uart_dev_recv_data(UM_UART_DEV_1, s_um_uart_dev1_rx_buffer, UM_UART_DEV1_DATA_BUFFER_SIZE);
        }
    }
}

void um_creat_uart_dev_0_task(void)
{
    osThreadAttr_t attr;
    memset(&attr, 0, sizeof(osThreadAttr_t));
    attr.name ="uart0_recv";
    attr.stack_size = 2048;
    attr.priority = 27;
    osThreadNew(um_uart_dev0_recv_process, 0, &attr);
    return;
}

void um_creat_uart_dev_1_task(void)
{
    osThreadAttr_t attr;
    memset(&attr, 0, sizeof(osThreadAttr_t));
    attr.name ="uart1_recv";
    attr.stack_size = 2048;
    attr.priority = 27;
    osThreadNew(um_uart_dev1_recv_process, 0, &attr);
    return;
}

void um_uart0_init_demo(void)
{
    int32_t ret = 0;
    um_uart_dev_e uart_dev = UM_UART_DEV_0;
    um_uart_cfg_t cfg = {
        .byte_size = UM_UART_BYTE_SIZE_8,
        .parity = UM_UART_PARITY_NONE,
        .stop_bit = UM_UART_STOP_BIT_ONE,
        .flow_ctrl = UM_UART_FLOW_CTRL_NONE,
        .baudrate = UM_UART_BAUDRATE_115200,
        .is_lpuart = 0,
        .rxrb_buf_size = UM_UART_DEV0_DATA_BUFFER_SIZE
    };
    um_uart_dev0_create_queue();
    um_creat_uart_dev_0_task();
    osDelay(2000);
    um_uart_close(uart_dev);
    ret = um_uart_register_event(uart_dev, um_uart_dev0_callback);
    ret = um_uart_open(uart_dev, &cfg);
    if (ret != UM_ERR_OK) {
        UM_UART_DEBUG("uart%d open fial %d",uart_dev, ret);
        return;
    }
}

void um_uart1_init_demo(void)
{
    int32_t ret = 0;
    um_uart_dev_e uart_dev = UM_UART_DEV_1;
    um_uart_cfg_t cfg = {
        .byte_size = UM_UART_BYTE_SIZE_8,
        .parity = UM_UART_PARITY_NONE,
        .stop_bit = UM_UART_STOP_BIT_ONE,
        .flow_ctrl = UM_UART_FLOW_CTRL_NONE,
        .baudrate = UM_UART_BAUDRATE_115200,
        .is_lpuart = 0,
        .rxrb_buf_size = UM_UART_DEV1_DATA_BUFFER_SIZE
    };
    um_uart_dev1_create_queue();
    um_creat_uart_dev_1_task();
    osDelay(2000);
    um_uart_close(uart_dev);
    /* uart1 需要配置管脚复用，uart0和uart2 配过了,不用再次配置；
    *  uart0 默认是debug口，可以通过debugkits 工具抓log。
    *  uart2 是lp_uart ,默认是物理AT串口。
    */
    um_gpio_cfg_t gpio_cfg = {0x0};
    gpio_cfg.direction = UM_GPIO_DIRECTION_OUTPUT;
    gpio_cfg.pull = UM_GPIO_PULL_NONE;
    gpio_cfg.mode = UM_GPIO_MODE_ALTERNATE_1;
    um_gpio_init(UM_GPIO_NUM_46, &gpio_cfg);
    um_gpio_init(UM_GPIO_NUM_47, &gpio_cfg);
    um_gpio_ie_set(UM_GPIO_NUM_47, 1);//2026.05.09版本下添加
    ret = um_uart_register_event(uart_dev, um_uart_dev1_callback);
    ret = um_uart_open(uart_dev, &cfg);
    if (ret != UM_ERR_OK) {
        UM_UART_DEBUG("uart%d open fial %d",uart_dev, ret);
        return;
    }
}

#ifdef UM_UART_API_TEST
void um_uart_test(void)
{
    int32_t ret = 0;
    um_uart_cfg_t tmp_cfg = {0x0};
    um_uart_dev_e test_uart_dev = UM_UART_DEV_0;
    osDelay(2000);
    UM_UART_DEBUG("um_uart_demo begin");
    um_uart_dev0_create_queue();
    um_creat_uart_dev_0_task();
    ret = um_uart_get_cfg(test_uart_dev, &tmp_cfg);
    UM_UART_DEBUG("um_uart_get_cfg %d", ret);
    UM_UART_DEBUG("baudrate %d", tmp_cfg.baudrate);
    osDelay(2000);

    // set pin func
    if (UM_UART_DEV_1 == test_uart_dev) {
        um_gpio_cfg_t gpio_cfg = {0x0};
        gpio_cfg.direction = UM_GPIO_DIRECTION_OUTPUT;
        gpio_cfg.pull = UM_GPIO_PULL_NONE;
        gpio_cfg.mode = UM_GPIO_MODE_ALTERNATE_1;
        um_gpio_init(UM_GPIO_NUM_46, &gpio_cfg);
        um_gpio_init(UM_GPIO_NUM_47, &gpio_cfg);
    }
    ret = um_uart_close(test_uart_dev);
    //UM_UART_DEBUG("um_uart_close %d", ret);

    um_uart_cfg_t cfg = {
        .byte_size = UM_UART_BYTE_SIZE_8,
        .parity = UM_UART_PARITY_NONE,
        .stop_bit = UM_UART_STOP_BIT_ONE,
        .flow_ctrl = UM_UART_FLOW_CTRL_NONE,
        .baudrate = UM_UART_BAUDRATE_115200,
        .is_lpuart = 0,
        .rxrb_buf_size = UM_UART_DEV0_DATA_BUFFER_SIZE
        };
    um_uart_register_event(test_uart_dev, um_uart_dev0_callback);
    ret = um_uart_open(test_uart_dev, &cfg);
    UM_UART_DEBUG("um_uart_open %d", ret);
    if (ret != UM_ERR_OK)
        return;

    ret = um_uart_write(test_uart_dev, "hello um_uart_demo\r\n", strlen("hello um_uart_demo\r\n"), 0);
    UM_UART_DEBUG("um_uart_write %d", ret);
    ret = um_uart_is_sending(test_uart_dev);
    UM_UART_DEBUG("um_uart_is_sending %d", ret);

    return;
}
#endif

static void um_lp_uart_dev_recv_data(um_uart_dev_e dev, uint8_t* buf, uint32_t len)
{
    int32_t length = 0;
    char printfbuf[64] = {0x0};

    length = um_uart_read(dev, buf, len, 0);
    if ((length == 0) || (length < 0)) {
        return;
    }
    snprintf(printfbuf, sizeof(printfbuf) - 1, "uart%d recv len %d ,data is\n", dev, length);
    um_uart_write(dev, printfbuf, strlen(printfbuf), 0);
    um_uart_write(dev, buf, length, 0);
}

void um_lp_uart_dev_recv_process(void *args)
{
    unused(args);
    if (s_um_uart_dev2_rx_buffer == NULL) {
        s_um_uart_dev2_rx_buffer = (uint8_t *)malloc(UM_UART_DEV2_DATA_BUFFER_SIZE);
        if (s_um_uart_dev2_rx_buffer == NULL) {
            return;
        }
    }
    for (;;) {
        uint32_t flags = (uint32_t)osEventFlagsWait(s_um_uart_dev2_event, 0x1, osFlagsWaitAny, osWaitForever);
        if (flags > 0) {
            um_lp_uart_dev_recv_data(UM_UART_DEV_2, s_um_uart_dev2_rx_buffer, UM_UART_DEV2_DATA_BUFFER_SIZE);
        }
    }
}

void um_creat_lp_uart_dev_task(void)
{
    osThreadAttr_t attr;
    memset(&attr, 0, sizeof(osThreadAttr_t));
    attr.name ="lpuart_recv";
    attr.stack_size = 2048;
    attr.priority = 27; // uart 接收的优先级需要比较高。
    osThreadNew(um_lp_uart_dev_recv_process, 0, &attr);
    return;
}

void um_lp_uart_init_demo(void)
{
    int32_t ret = 0;
    um_uart_dev_e lp_uart_dev = UM_UART_DEV_2; // 只有uart2 支持低功耗串口，最大波特率是230400
    um_uart_cfg_t cfg = {
        .byte_size = UM_UART_BYTE_SIZE_8,
        .parity = UM_UART_PARITY_NONE,
        .stop_bit = UM_UART_STOP_BIT_ONE,
        .flow_ctrl = UM_UART_FLOW_CTRL_NONE,
        .baudrate = UM_UART_BAUDRATE_115200,
        .is_lpuart = 1, // 配置 is_lpuart 为1 后，进入低功耗后，可以正常接收到数据,不会丢失数据 , 只有uart2 支持
        .rxrb_buf_size = UM_UART_DEV2_DATA_BUFFER_SIZE
    };
    um_uart_dev2_create_queue();
    um_creat_lp_uart_dev_task();
    osDelay(2000);
    um_uart_close(lp_uart_dev);
    ret = um_uart_register_event(lp_uart_dev, um_uart_dev2_callback);
    ret = um_uart_open(lp_uart_dev, &cfg);
    if (ret != UM_ERR_OK) {
        UM_UART_DEBUG("lp uart open fial %d", ret);
        return;
    }
}

void um_uart_demo(void)
{
#ifdef UM_UART_API_TEST
    um_uart_test();
#else
    um_uart0_init_demo();
#endif
    um_lp_uart_init_demo();
}


