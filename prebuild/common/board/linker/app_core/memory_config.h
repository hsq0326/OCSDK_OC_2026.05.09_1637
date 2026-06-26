/*
 * Copyright (c) @CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description:  Default memory configurations
 * Author: @CompanyNameTag
 * Create: 2023-02-013
 */
#ifndef MEMORY_CONFIG_H
#define MEMORY_CONFIG_H

#include "memory_config_common.h"

#define APP_USER_STACK_BASEADDR APP_HW_RAM_START
#define APP_USER_STACK_LEN      0x800
#define APP_USER_STACK_LIMIT    (APP_USER_STACK_BASEADDR + APP_USER_STACK_LEN)

/* stack for irq 2k */
#define APP_IRQ_STACK_BASEADDR  APP_USER_STACK_LIMIT
#define APP_IRQ_STACK_LEN       0x800
#define APP_IRQ_STACK_LIMIT     (APP_IRQ_STACK_BASEADDR + APP_IRQ_STACK_LEN)

/* stack for exception 2k */
#define APP_EXCP_STACK_BASEADDR APP_IRQ_STACK_LIMIT
#define APP_EXCP_STACK_LEN      0x800
#define APP_EXCP_STACK_LIMIT    (APP_EXCP_STACK_BASEADDR + APP_EXCP_STACK_LEN)

/* stack for nmi 2k */
#define APP_NMI_STACK_BASEADDR  APP_EXCP_STACK_LIMIT
#define APP_NMI_STACK_LEN       0x800
#define APP_NMI_STACK_LIMIT     (APP_NMI_STACK_BASEADDR + APP_NMI_STACK_LEN)

#define APP_HW_STACK_LENGTH     (APP_USER_STACK_LEN + APP_IRQ_STACK_LEN + APP_EXCP_STACK_LEN + APP_NMI_STACK_LEN)

/* cpu trace with malloc */

/* hw bss */
#define APP_HW_BSS_BASEADDR     APP_NMI_STACK_LIMIT
#define APP_HW_BSS_LENGTH       0x1000
#define APP_HW_BSS_LIMIT        (APP_HW_BSS_BASEADDR + APP_HW_BSS_LENGTH)

/* powerdown heap */
#define APP_HW_RAM_HEAP_START   APP_HW_BSS_LIMIT
#define APP_HW_HEAP_LENGTH      (APP_HW_RAM_LENGTH - APP_HW_STACK_LENGTH - APP_HW_BSS_LENGTH)
#define APP_HW_HEAP_LIMIT       (APP_HW_RAM_HEAP_START + APP_HW_HEAP_LENGTH)

/* 512 bytes for app core patch region */
#define APP_PATCH_REGION_ORIGIN APP_DTCM_ORIGIN

#define PRESERVED_REGION_ORIGIN APP_PRESERVED_REGION_ORIGIN

#endif
