/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: PANIC module interface.
 */

#ifndef LIB_PANIC_PANIC_H
#define LIB_PANIC_PANIC_H

#include "soc_types.h"

/** @defgroup libSOC_PANIC Panic Reporting
 * Panic Reporting
 * @ingroup CAT1_MODULES
 * @{
 * */
typedef enum panic_id {
    /* No panic */
    PANIC_NONE,

    /* Library related panics (other than RTOS) */
    PANIC_ARM_CORE,
    PANIC_AT_CMD,
    PANIC_HAL,
    PANIC_ICENI,
    PANIC_CBB,
    PANIC_IRMALLOC_FAIL,
    PANIC_UART,
    PANIC_LPUART,
    PANIC_QUEUE_SLL,
    PANIC_IFLASH,
    PANIC_FLASH_DATA,
    PANIC_ADC,
    PANIC_WATCHDOG,
    PANIC_LOG,
    PANIC_LAYER2,
    PANIC_UTIL,
    PANIC_RADIOTEST,
    PANIC_MAC,
    PANIC_RADIO,
    PANIC_SERVICE_LAYER,
    PANIC_SIM,
    PANIC_LWIP,
    PANIC_ASSERT,
    PANIC_STATS,
    PANIC_UICC,
    PANIC_LL1,
    PANIC_AT,
    PANIC_SPI,
    PANIC_SSP0,
    PANIC_SSP1,
    PANIC_REBOOT,
    PANIC_UPDATEPKG,
    PANIC_NVRAM,
    PANIC_I2C0,
    PANIC_I2C1,
    PANIC_LWIP_SUPPORT,
    PANIC_DMA,
    PANIC_CRYPTO,
    /* Someone calling abort() / exit() */
    PANIC_EXIT,

    /* RTOS related panics */
    PANIC_TASK_STACK_OVERFLOW,
    PANIC_TASK_CREATE_FAILED,
    PANIC_INIT_FAILED,

    /* Application panics */
    PANIC_MAIN,
    PANIC_NONIP,
    PANIC_PING,
    PANIC_CIPHER,

    /*
     * Development panics (these symbols will come and go from the code-base;
     * if they have value beyond temporary debugging then they should be in a category above)
     */
    PANIC_TEMPORARY_DEBUG,
    CCWW_FAULT,
    PANIC_ACTIVITY_INDICATION,
    PANIC_MEMCPY_BUFFER_OVERLAP,

    PANIC_QUEUE_FULL_PDCP,
    PANIC_QUEUE_FULL_L2_DL,
    PANIC_QUEUE_FULL_L2_UL,
    PANIC_QUEUE_FULL_LPP,
    PANIC_QUEUE_FULL_EMMSM,
    PANIC_QUEUE_FULL_AT,
    PANIC_QUEUE_FULL_MN,
    PANIC_QUEUE_FULL_PDH,
    PANIC_QUEUE_FULL_SIM,
    PANIC_QUEUE_FULL_SMS,
    PANIC_QUEUE_FULL_RRC,
    PANIC_QUEUE_FULL_LL1,
    PANIC_QUEUE_FULL_LWIP,

    PANIC_ESM,
    PANIC_TAF,
    PANIC_TIMER,
    PANIC_ROHC,
    PANIC_IMSA,
    PANIC_LPP,
    PANIC_SMS,
    PANIC_RRC,
    PANIC_NAS,
    PANIC_SOFT_INT_INVALID_DATA,
    PANIC_SOFT_INT_TIMEOUT,
    PANIC_SW_MEM,
    PANIC_FORCEBURN_ERR
} panic_id;

typedef struct {
    panic_id   origin;
    uint32_t   code;
    uint32_t   timestamp_ms;
} panic_desc;


/** Enter into infinite loop so that a debugger can break in and see the stack trace
 * @param source the origin of the panic
 * @param code panic origin specific information
 * @note This can be called before the panic_init is called to support panics during start-up and it will cope
 */
#ifndef BUILD_WITH_ARMV9
extern void panic(panic_id source, uint32_t code);
#endif
/** @} end of group libSOC_PANIC */
#endif  /* LIB_PANIC_PANIC_H */
