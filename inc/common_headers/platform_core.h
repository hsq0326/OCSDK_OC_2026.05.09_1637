/*
 * Copyright (c) @CompanyNameMagicTag 2022-2023. All rights reserved.
 * Description: Application Core Platform Definitions
 * Author: @CompanyNameTag
 * Create:  2022-06-16
 */

#ifndef PLATFORM_CORE_H
#define PLATFORM_CORE_H

#include "product.h"
#include "chip_core_definition.h"
#include "memory_config_common.h"

/**
 * @defgroup DRIVER_PLATFORM_CORE CHIP Platform CORE Driver
 * @ingroup DRIVER_PLATFORM
 * @{
 */
#define INT_PC_ACPU              0x30061030
#define INT_PC_CCPU              0x30061034
#define CORE_WAIT_CCPU           0x3006103C
#define ACORE_PU_CCORE           0x30061140
#define CRG_SHARE_DIV_RB_0       0x30023024
#define CRG_SHARE_SEL_RB_0       0x30023030

#define GLB_CTL_M_RB_BASE        0x57000000
#define GLB_CTL_A_RB_BASE        0x57000400
#define GLB_CTL_D_RB_BASE        0x57000800

#define A_CRG_BASE               0x30005000
#define C_CRG_BASE               0x40404000
#define AON_CRG_BASE             0x30064000
#define AON_DIAG_BASE            0x30062000

#define NMI_CTL_REG_BASE_ADDR    0x52000700

#define UICC_BASE_ADDR           0x30000404
#define DMA_BASE_ADDR            0x38040000 /* M_DMA */

/* I2C reg base addr */
#define I2C_BUS_0_BASE_ADDR      0x30000000
#define I2C_BUS_1_BASE_ADDR      0x30000700

/* spi reg base addr */
#define SPI_BUS_0_BASE_ADDR            0x30000100 // SPI_M0
#define SPI_BUS_1_BASE_ADDR            0x30000200 // SPI_MS_1
#define HAL_SPI0_DEVICE_MODE_SET_REG   0x30006148
#define HAL_SPI1_DEVICE_MODE_SET_REG   0x3000614C

#define I2S_BUS_0_BASE_ADDR 0x3000033C
#define I2S_MERGE_RX_DATA_ADDR 0x300003A0
#define I2S_MERGE_TX_DATA_ADDR 0x300003C0

#define DMA_HANDSHAKE_I2C_BUS_0_TX HAL_DMA_HANDSHAKING_I2C0_TX
#define DMA_HANDSHAKE_I2C_BUS_0_RX HAL_DMA_HANDSHAKING_I2C0_RX
#define DMA_HANDSHAKE_I2C_BUS_1_TX HAL_DMA_HANDSHAKING_I2C1_TX
#define DMA_HANDSHAKE_I2C_BUS_1_RX HAL_DMA_HANDSHAKING_I2C1_RX

#define LP_CTRL_CSYS_WAKE_SOURCE_ADDR       0x30066050
#define LP_CTRL_ASYS_WAKE_SOURCE_ADDR       0x3006504c

/* PWM reg base addr */
#ifdef BUILD_PROTOCOL_CORE
#define PWM_0_BASE 0x400F5000
#else
#define PWM_0_BASE 0x30000500
#endif
#define PWM_1_BASE 0x30000600

// GPIO regs
#define GPIO0_BASE_ADDR 0x40405000
#define GPIO1_BASE_ADDR 0x40406000
#define GPIO2_BASE_ADDR 0x30069000
#define GPIO3_BASE_ADDR 0x3006A000
#define GPIO4_BASE_ADDR 0x3006B000
#define GPIO5_BASE_ADDR 0x3006C000
#define GPIO6_BASE_ADDR 0x3006D000

#define SYSTICK_BASE_ADDR 0x5702C330

#define HAL_SOFT_RST_CTL_BASE               (GLB_CTL_M_RB_BASE)
#define HAL_GLB_CTL_M_ATOP1_L_REG_OFFSET    0x168
#define HAL_CHIP_WDT_ATOP1_RST_BIT          1

// Timer reg base addr.
#ifdef BUILD_PROTOCOL_CORE
#define TIMER_BASE_ADDR                         0x40400000
#define CHIP_WDT_BASE_ADDRESS                   0x40401000
#else
#define TIMER_BASE_ADDR                         0x30001000
#define CHIP_WDT_BASE_ADDRESS                   0x30004000
#endif

#define TIMER_0_BASE_ADDR                       (TIMER_BASE_ADDR + 0x100)
#define TIMER_1_BASE_ADDR                       (TIMER_BASE_ADDR + 0x200)
#define TICK_TIMER_BASE_ADDR                    TIMER_0_BASE_ADDR
// cpu trace memory
#define TRACE_MEM_REGION_START                  MCPU_TRACE_MEM_REGION_START
#define TRACE_MEM_REGION_LENGTH                 CPU_TRACE_MEM_REGION_LENGTH

/*
 * Maximum UART buses
 * Defined here rather than in the uart_bus_t enum, due to needing to use it for conditional compilation
 */
#define I2C_BUS_MAX_NUMBER  2  // !< Max number of I2C available
#define TIMER_MAX_AVAILABLE_NUMBER    4  // !< Max number of timer available
#define RTC_MAX_AVAILABLE_NUMBER      4  // !< Max number of rtc available

#define SPI_BUS_MAX_NUMBER  2  // !< Max number of SPI available
#define GPIO_MAX_NUMBER     3  // !< Max number of GPIO available
#define PWM_MAX_NUMBER      2  // !< Max number of PWM available
#define I2S_MAX_NUMBER      1
#define SIO_BUS_MAX_NUM     1

#define PDM_PIN_DATA          S_MGPIO10
#define PDM_PIN_CLK           S_MGPIO14

#define PDM_PIO_FUNC_DATA     HAL_PIO_DMIC_DIN
#define PDM_PIO_FUNC_CLK      HAL_PIO_DMIC_CLK

#define QDEC_CONFIG_PIO_A     S_MGPIO16
#define QDEC_CONFIG_PIO_B     S_MGPIO17
#define QDEC_CONFIG_PIO_LED   S_MGPIO18

#define QDEC_CONFIG_PINMUX_A     HAL_PIO_QDEC_A
#define QDEC_CONFIG_PINMUX_B     HAL_PIO_QDEC_B
#define QDEC_CONFIG_PINMUX_LED   HAL_PIO_QDEC_LED_OUT

#define CHIP_BCPU_SWDDIO  0
#define CHIP_BCPU_SWDCLK  0

#define TEST_SUITE_UART_BUS UART_BUS_2 // UART H0
#define TEST_SUITE_UART_TX_PIN S_MGPIO31
#define TEST_SUITE_UART_RX_PIN S_MGPIO30


#define UART_BUS_MAX_NUMBER 3
#define UART0_BASE     0x30002000 /* UART_0 */
#define UART1_BASE     0x30003000 /* UART_1 */
#define UART2_BASE     0x30060600 /* UART_2 */

#define SW_DEBUG_UART_BUS UART_BUS_0
#define CHIP_FIXED_UART_BUS UART_BUS_0
#define WVT_FIXED_UART_BAUDRATE 230400

#define CODELOADER_UART_BUS UART_BUS_0
#define CODELOADER_UART_RX_PIN S_MGPIO30
#define CODELOADER_UART_TX_PIN S_MGPIO31

#define LOGR_UART_BUS UART_BUS_1
#define LOG_UART_RX_PIN S_MGPIO27
#define LOG_UART_TX_PIN S_MGPIO26

#if defined(CAT1_FPGA_VERSION) && !defined(SUPPORT_VOLTE_IMSA)
#define LOG_UART_BUS       UART_BUS_1
#else
#define LOG_UART_BUS       UART_BUS_0
#endif

#define GNSS_UART_BUS  UART_BUS_1
/**
 * @brief  I2C bus.
 */
typedef enum {
    I2C_BUS_0,               // !< I2C0
    I2C_BUS_1,               // !< I2C1
    I2C_BUS_2,               // !< I2C2
#if I2C_BUS_MAX_NUMBER > 3  // !< I2C3
    I2C_BUS_3 = 3,
    I2C_BUS_4 = 4,
#endif
    I2C_BUS_NONE = I2C_BUS_MAX_NUMBER
} i2c_bus_t;
/**
 * @brief  Definition of SPI bus index.
 */
typedef enum {
    SPI_BUS_0 = 0,
    SPI_BUS_1,
    SPI_BUS_NONE = SPI_BUS_MAX_NUMBER
} spi_bus_t;

/**
 * @brief  PWM device.
 */
typedef enum {
    PWM_0,                  // !< PWM Peripheral 0
    PWM_1,                  // !< PWM Peripheral 1
    PWM_NONE = PWM_MAX_NUMBER
} pwm_channel_t;

/**
 * @brief SIO(I2S/PCM) Bus.
 *
 */
typedef enum {
    SIO_BUS_0,
    SIO_NONE = I2S_MAX_NUMBER
} sio_bus_t;

typedef enum {
    UART_BUS_0 = 0,  // !< UART L | UART L0
#if UART_BUS_MAX_NUMBER > 1
    UART_BUS_1 = 1,  // !< UART H | UART H0
#endif
#if UART_BUS_MAX_NUMBER > 2
    UART_BUS_2 = 2,  // !< M UART | UART H1
#endif
    UART_BUS_NONE = UART_BUS_MAX_NUMBER  // !< Value used as invalid/unused UART number
} uart_bus_t;

/* !< SLAVE CPU */
typedef enum {
    SLAVE_CPU_BT,
    SLAVE_CPU_MAX_NUM,
} slave_cpu_t;

/**********************************************************************/
/************************* MPU config base addr ***********************/
/**********************************************************************/

// ITCM region
#define MPU_ITCM_ADDR_BASE              0x80000
#define MPU_ITCM_ADDR_LEN               0x80000

// CHIP RESET offset address
#define CHIP_RESET_OFF          0x38

// Power on the flash memory on the FPGA
#define PMU_RESERV1      0x5700814c

// Sfc addr
#define HI_SFC_REG_BASE             0x30020000
#define HI_SFC_FLASH1_BASE          0x00400000
#define HI_SFC_MEM_SIZE             0x00200000

/**
 * @brief Definition of pin.
 */
#ifndef __NV_COMMON_H__
typedef enum {
    S_MGPIO0  = 0,         // GPIO0_0   C_PINMUX_CTL offset: 0x0300
    S_MGPIO1  = 1,         // GPIO0_1   C_PINMUX_CTL
    S_MGPIO2  = 2,         // GPIO0_2   C_PINMUX_CTL
    S_MGPIO3  = 3,         // GPIO0_3   C_PINMUX_CTL
    S_MGPIO4  = 4,         // GPIO0_4   C_PINMUX_CTL
    S_MGPIO5  = 5,         // GPIO0_5   C_PINMUX_CTL
    S_MGPIO6  = 6,         // GPIO0_6   C_PINMUX_CTL
    S_MGPIO7  = 7,         // GPIO0_7   C_PINMUX_CTL
    S_MGPIO8  = 8,         // GPIO0_8   C_PINMUX_CTL
    S_MGPIO9  = 9,         // GPIO0_9   C_PINMUX_CTL
    S_MGPIO10 = 10,        // GPIO0_10  C_PINMUX_CTL
    S_MGPIO11 = 11,        // GPIO0_11  C_PINMUX_CTL
    S_MGPIO12 = 12,        // GPIO0_12  C_PINMUX_CTL
    S_MGPIO13 = 13,        // GPIO0_13  C_PINMUX_CTL
    S_MGPIO14 = 14,        // GPIO0_14  C_PINMUX_CTL
    S_MGPIO15 = 15,        // GPIO0_15  C_PINMUX_CTL
    S_MGPIO16 = 16,        // GPIO0_16  C_PINMUX_CTL
    S_MGPIO17 = 17,        // GPIO0_17  C_PINMUX_CTL
    S_MGPIO18 = 18,        // GPIO0_18  C_PINMUX_CTL
    S_MGPIO19 = 19,        // GPIO0_19  C_PINMUX_CTL
    S_MGPIO20 = 20,        // GPIO0_20  C_PINMUX_CTL
    S_MGPIO21 = 21,        // GPIO0_21  C_PINMUX_CTL
    S_MGPIO22 = 22,        // GPIO0_22  C_PINMUX_CTL
    S_MGPIO23 = 23,        // GPIO0_23  C_PINMUX_CTL
    S_MGPIO24 = 24,        // GPIO0_24  C_PINMUX_CTL
    S_MGPIO25 = 25,        // GPIO0_25  C_PINMUX_CTL
    S_MGPIO26 = 26,        // GPIO0_26  C_PINMUX_CTL
    S_MGPIO27 = 27,        // GPIO0_27  C_PINMUX_CTL
    S_MGPIO28 = 28,        // GPIO0_28  C_PINMUX_CTL offset: 0x031C
    S_MGPIO29 = 29,        // GPIO0_29  C_PINMUX_CTL
    S_MGPIO30 = 30,        // GPIO0_30  C_PINMUX_CTL
    S_MGPIO31 = 31,        // GPIO0_31  C_PINMUX_CTL
    S_MGPIO32 = 32,        // GPIO0_32  C_PINMUX_CTL
    S_MGPIO33 = 33,        // GPIO0_33  C_PINMUX_CTL
    S_MGPIO34 = 34,        // GPIO0_34  C_PINMUX_CTL
    S_MGPIO35 = 35,        // GPIO0_35  C_PINMUX_CTL
    S_MGPIO36 = 36,        // GPIO0_36  C_PINMUX_CTL
    S_MGPIO37 = 37,        // GPIO0_37  C_PINMUX_CTL
    S_MGPIO38 = 38,        // GPIO0_38  C_PINMUX_CTL
    S_MGPIO39 = 39,        // GPIO0_39  C_PINMUX_CTL
    S_MGPIO40 = 40,        // GPIO0_40  C_PINMUX_CTL
    S_MGPIO41 = 41,        // GPIO0_41  C_PINMUX_CTL
    S_MGPIO42 = 42,        // GPIO0_42  C_PINMUX_CTL
    S_MGPIO43 = 43,        // GPIO0_43  C_PINMUX_CTL
    S_MGPIO44 = 44,        // GPIO0_44  C_PINMUX_CTL
    S_MGPIO45 = 45,        // GPIO0_45  C_PINMUX_CTL
    S_MGPIO46 = 46,        // GPIO0_46  C_PINMUX_CTL
    S_MGPIO47 = 47,        // GPIO0_47  C_PINMUX_CTL
    S_MGPIO48 = 48,        // GPIO0_48  C_PINMUX_CTL
    S_MGPIO49 = 49,        // IO0_49  XO_FREQ_SEL
    S_MGPIO50 = 50,        // IO0_50  SFC_CLK
    S_MGPIO51 = 51,        // IO0_51  SFC_CSN
    S_MGPIO52 = 52,        // IO0_52  SFC_IO0
    S_MGPIO53 = 53,        // IO0_53  SFC_IO1
    S_MGPIO54 = 54,        // IO0_54  SFC_IO2
    S_MGPIO55 = 55,        // IO0_55  SFC_IO3
    S_MGPIO56 = 56,        // IO0_56  SIM_HPD
    S_MGPIO57 = 57,        // IO0_57  JTAG_ENABLE
    S_MGPIO58 = 58,        // IO0_58  RSTN
    S_MGPIO59 = 59,        // IO0_59  USB_BOOT
    S_MGPIO60 = 60,        // IO0_60  USB_VBUS

    PIN_NONE =  61,       // used as invalid/unused PIN number
    ULP_PIN = PIN_NONE,
} pin_t;
#endif

#define TCXO_COUNT_ENABLE                 YES

#define PIN_MAX_NUMBER                    PIN_NONE // value USED to iterate in arrays

#define WATCHDOG_ROM_ENABLE               YES

#define GPIO_WITH_ULP                     YES
#define GPIO_FUNC                         HAL_PIO_FUNC_GPIO

#define I2C_AUTO_SEND_STOP_CMD            NO
#define I2C_WITH_BUS_RECOVERY             YES

#define SPI_WITH_OPI                      NO
#define SPI_DMA_TRANSFER_NUM_BY_BYTE      NO

#define DMA_TRANSFER_DEBUG                YES
#define DMA_USE_HIDMA                     NO
#define DMA_WITH_SMDMA                    YES // Small dma
#define DMA_WITH_MDMA                     NO // Small dma
#define DMA_TRANS_BY_LLI                  NO

#define XIP_WITH_OPI                      YES
#define XIP_INT_BY_NMI                    YES
#define FLASH_SLAVE_NOTIFY_MASTER_BOOTUP YES

#define ENABLE_CPU_TRACE                  2
#define ADC_WITH_AUTO_SCAN                YES

#define OTP_HAS_READ_PERMISSION           YES
#define OTP_HAS_WRITE_PERMISSION          YES
#define OTP_HAS_CLKLDO_VSET               NO

#define SEC_IAMGE_AES_DECRYPT_EN          NO
#define SEC_BOOT_SIGN_CHECK_EN            YES
#define SEC_SUB_RST_BY_SECURITY_CORE      NO
#define TRNG_WITH_SEC_COMMON              YES
#define IS_MAIN_CORE                      YES
#define EXTERNAL_CLOCK_CALIBRATION        YES
#define AON_SPECIAL_PIO                   YES

#define SUPPORT_HI_EMMC_PHY               NO

#define XIP_EXIST                         YES
#define CHIP_FLASH_ID                     0
#define USE_XIP_INDEX                     1
#define BCPU_INT0_ID                      26
#define UART_BAUD_RATE_DIV_8              NO
#define FIXED_IN_ROM                      NO
#define PMU_LPM_WAKEUP_SRC_NUM            16
#define ENABLE_GPIO_INTERRUPT             YES
#define CLK_AUTO_CG_ENABLE                NO
#if defined(BUILD_APPLICATION_ROM)
#define BOOT_ROM_DFR_PRINT                NO
#else
#define BOOT_ROM_DFR_PRINT                NO
#endif
#define FLASH_WRITE_CLK_DIV_AUTO_ADJ     NO
#define DMA_WITH_MUX_CHANNEL              YES
#define CRITICAL_INT_RESTORE              YES
#define SUPPORT_SEC_TRNG                  NO
#define TCXO_CLK_DYN_ADJUST              NO
#define DCACHE_IS_ENABLE                  NO
#define CODELOADER_SINGLE_PARTITION_EXP   YES
#define AUXLDO_ENABLE_FLASH               NO

/**
 * UICC standard PIN assignments, all from IO_BANK_B
 */

#define UICC_STD_RST_PIN           (S_MGPIO11)           /*!< Fixed UICC Reset pin */
#define UICC_STD_IO_PIN            (S_MGPIO12)           /*!< Fixed UICC I/O pin */
#define UICC_STD_CLK_PIN           (S_MGPIO10)           /*!< Fixed UICC Clock pin */
#define UICC_STD_PWR_PIN           (PIN_NONE)            /*!< UICC Power is direct from VDD_IO_BANK_B */

#define CRG_USB2CRG_CLKEN               ((0x3002B000 + 0x20))

/**
 * @}
 */
#endif
