/**
 * Copyright (c) @CompanyNameMagicTag 2022-2022. All rights reserved. \n
 *
 * Description: Provides pmp port template \n
 * Author: @CompanyNameTag \n
 * History: \n
 * 2022-09-26， Create file. \n
 */
#ifndef REBOOT_PORTING_H
#define REBOOT_PORTING_H

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

#define HAL_REBOOT_REASON_MCPU_WDT      0x2002
#define HAL_REBOOT_REASON_DSP_WDT       0x4002
#define HAL_REBOOT_REASON_BCPU_WDT      0x8002
#define HAL_REBOOT_REASON_BCPU_CHIP_WDT 0x8004

#define HAL_CHIP_RESET_REG             (AON_CRG_BASE + CHIP_RESET_OFF)

#define HAL_CHIP_RESET_REG_OFFSET           0x0
#define HAL_CHIP_RESET_REG_ENABLE_RESET_BIT 0

#define HAL_RST_REASON_STATUS_REG      (AON_DIAG_BASE + 0x5C)
#define HAL_RST_REASON_STATUS_CLR_REG  (AON_DIAG_BASE + 0x40)
#define HAL_RST_REASON_CAUSE_REG       (AON_DIAG_BASE + 0x60)

// buck short circuit protection, if this case occur, cpu can't read, only ssi can read the status.
#define HAL_PMU_PROTECT_BUCK2_SCP_BIT 2
#define HAL_PMU_PROTECT_BUCK1_SCP_BIT 3
#define HAL_PMU_PROTECT_CHIP_WDG_BIT  1
#define HAL_PMU_PROTECT_CHIP_WDG_BIT_CLR  1

#define HAL_RESET_STS_CLEAR_REG          (AON_DIAG_BASE + 0x40)
#define HAL_RESET_STS_CLEAR_ALL          0x1

/**
 * @defgroup drivers_port_reboot REBOOT
 * @ingroup  drivers_port
 * @{
 */

/**
 * @}
 */

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */
#endif