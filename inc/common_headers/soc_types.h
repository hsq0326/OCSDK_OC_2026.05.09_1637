/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef _SOC_TYPES_H_
#define _SOC_TYPES_H_
#include "stdbool.h"
#include "stdlib.h"
#include "stdint.h"
#include "assert.h"
#include "string.h"

#ifdef __cplusplus
#define EXT_NULL nullptr
#else
#define EXT_NULL ((void *) 0)
#endif

#define EXT_TRUE ((bool) 1)
#define EXT_FALSE ((bool) 0)
#define EXT_U64_MAX            0xFFFFFFFFFFFFFFFFULL
#define EXT_U32_MAX            0xFFFFFFFF
#define EXT_U16_MAX            0xFFFF
#define EXT_U8_MAX             0xFF

#define EXT_S64_MAX            0x7FFFFFFFFFFFFFFFLL
#define EXT_S32_MAX            0x7FFFFFFF
#define EXT_S16_MAX            0x7FFF
#define EXT_S8_MAX             0x7F

#define EXT_S64_MIN	(-9223372036854775808LL)
#define EXT_S32_MIN	(-2147483648)
#define EXT_S16_MIN	(-32768)
#define EXT_S8_MIN	(-128)

#ifndef EOK
#define EOK 0
#endif
#define ext_bit(x)             (1UL << (x))

#define ext_unused(var) do { (void)(var); } while (0)
#ifndef ext_assert
#define ext_assert(x) assert(x)
#endif

#define EXT_SECTION_PROT_RAM_TEXT       __attribute__((section(".l2_critical.text")))
#define PHY_COMMON_RAM_TEXT             __attribute__((section(".phy_common.text")))
#define PHY_DCI_RAM_TEXT                __attribute__((section(".phy_dci.text")))
#define PHY_TPU_RAM_TEXT                __attribute__((section(".phy_tpu.text")))
#define PHY_MEAS_RAM_TEXT                __attribute__((section(".phy_meas.text")))

/* This section is used to store the functions required for wakeup&recovery process in IDLE DRX. */
#define PHY_LPM_RET_RAM_TEXT                __attribute__((section(".phy_lpm_ret.text")))
/* This section is used to store the functions required for resync&paging in IDLE DRX.
 * This section is transferred by DMA, and the transfer operation is performed concurrently
 * with the code execution in the LPM_RET section. Therefore, the time required for
 * transferring the code cannot exceed 4 ms.
 */
#define PHY_LPM_RAM_TEXT                __attribute__((section(".phy_lpm.text")))

#define MAC_HW_DOWN_RAM_BSS             __attribute__((section(".mac_hw_down_ram_bss")))

#endif
