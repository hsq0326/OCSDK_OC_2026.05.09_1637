/*
 * Copyright (c) @CompanyNameMagicTag 2021-2021. All rights reserved.
 * Description:   Chip core irq >= 0 define.
 * Author: @CompanyNameTag
 * Create:  2021-06-16
 */

#ifndef CHIP_CORE_IRQ_H
#define CHIP_CORE_IRQ_H

#include "chip_core_definition.h"

#define LOCAL_INTERRUPT0 16
#if  CORES==APPLICATION
typedef enum core_irq {
/* -------------------  Processor Interrupt Numbers  ------------------------------ */
    I2C_1_IRQN                  = LOCAL_INTERRUPT0 + 0,
    UART_0_IRQN                 = LOCAL_INTERRUPT0 + 1,
    UART_1_IRQN                 = LOCAL_INTERRUPT0 + 2,
    PWM_0_IRQN                  = LOCAL_INTERRUPT0 + 3,
    DMA_INT_IRQN                = LOCAL_INTERRUPT0 + 4,
    RESERVED_IRQN               = LOCAL_INTERRUPT0 + 5,
    SHARE_MEM_MON_IRQN          = LOCAL_INTERRUPT0 + 6,
    SPI_0_IRQN                  = LOCAL_INTERRUPT0 + 7,
    SPI_1_IRQN                  = LOCAL_INTERRUPT0 + 8,
    I2S_INTR_SIO                = LOCAL_INTERRUPT0 + 9,
    I2S_INTR_SIO_TX             = LOCAL_INTERRUPT0 + 10,
    I2S_INTR_SIO_RX             = LOCAL_INTERRUPT0 + 11,
    I2C_0_IRQN                  = LOCAL_INTERRUPT0 + 12,
    LSADC_IRQN                  = LOCAL_INTERRUPT0 + 13,
    LP_UART_TX_IRQ              = LOCAL_INTERRUPT0 + 14,
    LP_UART_RX_IRQ              = LOCAL_INTERRUPT0 + 15,
    CALI_CAL_IRQN               = LOCAL_INTERRUPT0 + 16,
    CIPHER_IRQN                 = LOCAL_INTERRUPT0 + 17,
    IPC_MAILBOX_IRQN            = LOCAL_INTERRUPT0 + 18,
    AON_GPIO_IRQN               = LOCAL_INTERRUPT0 + 19,
    APPS_IRQ0_IRQN              = LOCAL_INTERRUPT0 + 20,
    APPS_IRQ1_IRQN              = LOCAL_INTERRUPT0 + 21,
    CCORE_IRQ0_IRQN             = LOCAL_INTERRUPT0 + 22,
    CCORE_IRQ1_IRQN             = LOCAL_INTERRUPT0 + 23,
    TIMER_0_IRQN                = LOCAL_INTERRUPT0 + 24,
    TIMER_1_IRQN                = LOCAL_INTERRUPT0 + 25,
    RTC_0_IRQN                  = LOCAL_INTERRUPT0 + 26,
    RTC_1_IRQN                  = LOCAL_INTERRUPT0 + 27,
    USB_IRQN                    = LOCAL_INTERRUPT0 + 28,
    UICC_IRQN                   = LOCAL_INTERRUPT0 + 29,
    UICC_ETU_IRQN               = LOCAL_INTERRUPT0 + 30,
    PWM1_IRQN                   = LOCAL_INTERRUPT0 + 31,
    TSENSOR_IRQN                = LOCAL_INTERRUPT0 + 32,
    KM_REE_RPK_IRQN             = LOCAL_INTERRUPT0 + 33,
    KM_REE_KLAD_IRQN            = LOCAL_INTERRUPT0 + 34,
    PKE_INT_REE_IRQN            = LOCAL_INTERRUPT0 + 35,
    SFC_IRQN                    = LOCAL_INTERRUPT0 + 36,
    WAKEUP_IRQ                  = LOCAL_INTERRUPT0 + 41,
    USB_VBUS_IRQN               = LOCAL_INTERRUPT0 + 42,
    SIM_HPD_IRQN                = LOCAL_INTERRUPT0 + 43,
    BUTT_IRQN                   = LOCAL_INTERRUPT0 + 63
} core_irq_t;
#else
typedef enum core_irq {
/* -------------------  Processor Interrupt Numbers  ------------------------------ */
    SFC_IRQN                    = LOCAL_INTERRUPT0 + 0,
    GPIO_IRQN                   = LOCAL_INTERRUPT0 + 1,
    TSENSOR_IRQN                = LOCAL_INTERRUPT0 + 2,
    RESERVED0_IRQN              = LOCAL_INTERRUPT0 + 3,
    DMA_INT_IRQN                = LOCAL_INTERRUPT0 + 4,
    CALI_CAL_IRQN               = LOCAL_INTERRUPT0 + 5,
    SHARE_MEM_MON_IRQN          = LOCAL_INTERRUPT0 + 6,
    RESERVED2_IRQN              = LOCAL_INTERRUPT0 + 7,
    CAT1_ABR_IRQN               = LOCAL_INTERRUPT0 + 8,
    MIPI_RFFE_IRQN              = LOCAL_INTERRUPT0 + 9,
    RF_PWM_IRQN                 = LOCAL_INTERRUPT0 + 10,
    PHY_MONITOR_IRQN            = LOCAL_INTERRUPT0 + 11,
    PHY_OVER_RANGE_IRQN         = LOCAL_INTERRUPT0 + 12,
    RF_REG_MONITOR_IRQN         = LOCAL_INTERRUPT0 + 13,
    CLKPLL_IRQN                 = LOCAL_INTERRUPT0 + 14,
    WAKEUP_IRQ                  = LOCAL_INTERRUPT0 + 15,
    LSADC_IRQN                  = LOCAL_INTERRUPT0 + 16,
    CIPHER_IRQN                 = LOCAL_INTERRUPT0 + 17,
    IPC_MAILBOX_IRQN            = LOCAL_INTERRUPT0 + 18,
    AON_GPIO_IRQN               = LOCAL_INTERRUPT0 + 19,
    APPS_IRQ0_IRQN              = LOCAL_INTERRUPT0 + 20,
    APPS_IRQ1_IRQN              = LOCAL_INTERRUPT0 + 21,
    CCORE_IRQ0_IRQN             = LOCAL_INTERRUPT0 + 22,
    CCORE_IRQ1_IRQN             = LOCAL_INTERRUPT0 + 23,
    TIMER_0_IRQN                = LOCAL_INTERRUPT0 + 24,
    TIMER_1_IRQN                = LOCAL_INTERRUPT0 + 25,
    RTC_0_IRQN                  = LOCAL_INTERRUPT0 + 26,
    RTC_1_IRQN                  = LOCAL_INTERRUPT0 + 27,
    CAT1_IRQN                   = LOCAL_INTERRUPT0 + 28,
    TPU_IRQN                    = LOCAL_INTERRUPT0 + 29,
    CAT1_DCI_IRQN               = LOCAL_INTERRUPT0 + 30,
    HDRX_WAKE_IRQN              = LOCAL_INTERRUPT0 + 31,
    BUTT_IRQN                   = LOCAL_INTERRUPT0 + 63,
} core_irq_t;
#endif /* CORES==APPLICATION */
#endif
