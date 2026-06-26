/*
 * Copyright (c) CompanyNameMagicTag 2024-2024. All rights reserved.
 * Description:
 * Author:
 * Create: 2024-7-8
 */

#ifndef __AON_DIAG_RB_REG_OFFSET_H__
#define __AON_DIAG_RB_REG_OFFSET_H__

/* AON_DIAG_RB Base address of Module's Register */
#define CAT1_AON_DIAG_RB_BASE                       (0x30062000)

/******************************************************************************/
/*                      CAT1 AON_DIAG_RB Registers' Definitions                            */
/******************************************************************************/

#define CAT1_AON_DIAG_RB_GP_RESERVE0_REG               (CAT1_AON_DIAG_RB_BASE + 0x20)  /* gp_reserve0 */
#define CAT1_AON_DIAG_RB_GP_RESERVE1_REG               (CAT1_AON_DIAG_RB_BASE + 0x24)  /* gp_reserve1 */
#define CAT1_AON_DIAG_RB_GP_RESERVE2_REG               (CAT1_AON_DIAG_RB_BASE + 0x28)  /* gp_reserve2 */
#define CAT1_AON_DIAG_RB_GP_RESERVE3_REG               (CAT1_AON_DIAG_RB_BASE + 0x2C)  /* gp_reserve3 */
#define CAT1_AON_DIAG_RB_GP_RESERVE4_REG               (CAT1_AON_DIAG_RB_BASE + 0x30)  /* gp_reserve4 */
#define CAT1_AON_DIAG_RB_GP_RESERVE5_REG               (CAT1_AON_DIAG_RB_BASE + 0x34)  /* gp_reserve5 */
#define CAT1_AON_DIAG_RB_GP_RESERVE6_REG               (CAT1_AON_DIAG_RB_BASE + 0x38)  /* gp_reserve6 */
#define CAT1_AON_DIAG_RB_GP_RESERVE7_REG               (CAT1_AON_DIAG_RB_BASE + 0x3C)  /* gp_reserve7 */
#define CAT1_AON_DIAG_RB_AON_DIAG_CLR_REG              (CAT1_AON_DIAG_RB_BASE + 0x40)  /* AON_DIAG_CLR */
#define CAT1_AON_DIAG_RB_ACORE_PC0_LOCKED_REG          (CAT1_AON_DIAG_RB_BASE + 0x44)  /* ACORE_PC0_LOCKED */
#define CAT1_AON_DIAG_RB_ACORE_PC1_LOCKED_REG          (CAT1_AON_DIAG_RB_BASE + 0x48)  /* ACORE_PC1_LOCKED */
#define CAT1_AON_DIAG_RB_ACORE_NEXT_PC_LOCKED_REG      (CAT1_AON_DIAG_RB_BASE + 0x4C)  /* ACORE_NEXT_PC_LOCKED */
#define CAT1_AON_DIAG_RB_CCORE_PC0_LOCKED_REG          (CAT1_AON_DIAG_RB_BASE + 0x50)  /* CCORE_PC0_LOCKED */
#define CAT1_AON_DIAG_RB_CCORE_PC1_LOCKED_REG          (CAT1_AON_DIAG_RB_BASE + 0x54)  /* CCORE_PC1_LOCKED */
#define CAT1_AON_DIAG_RB_CCORE_NEXT_PC_LOCKED_REG      (CAT1_AON_DIAG_RB_BASE + 0x58)  /* CCORE_NEXT_PC_LOCKED */
#define CAT1_AON_DIAG_RB_REASON_RST_LOCKED_REG         (CAT1_AON_DIAG_RB_BASE + 0x5C)  /* REASON_RST_LOCKED */
#define CAT1_AON_DIAG_RB_HISTORY_REASON_RST_LOCKED_REG (CAT1_AON_DIAG_RB_BASE + 0x60)  /* REASON_RST_LOCKED */
#define CAT1_AON_DIAG_RB_EFUSE_BOOT_RD_EN_REG          (CAT1_AON_DIAG_RB_BASE + 0x70)  /* EFUSE读控制信号 */
#define CAT1_AON_DIAG_RB_CLK_XO_32K_EN_REG             (CAT1_AON_DIAG_RB_BASE + 0x78)  /* XO_32K时钟使能 */
#define CAT1_AON_DIAG_RB_CLK_32K_CLK_SEL_REG           (CAT1_AON_DIAG_RB_BASE + 0x7C)  /* CLK_32K_CLK_SEL */
#define CAT1_AON_DIAG_RB_CLK_32K_CLK_EN_REG            (CAT1_AON_DIAG_RB_BASE + 0x80)  /* CLK_32K_CLK_EN */
#define CAT1_AON_DIAG_RB_CLK_XO_32K_EN_LOCK_REG        (CAT1_AON_DIAG_RB_BASE + 0x84)  /* XO_32K时钟使能锁定寄存器 */
#define CAT1_AON_DIAG_RB_CLK_32K_SEL_LOCK_REG          (CAT1_AON_DIAG_RB_BASE + 0x88)  /* 32K时钟切换锁定寄存器 */
#define CAT1_AON_DIAG_RB_PMU_SYS_OUT_SEL_MAN_CTRL_REG  (CAT1_AON_DIAG_RB_BASE + 0x98)  /* PMU_SYS_OUT_SEL_MAN_CTRL */
#define CAT1_AON_DIAG_RB_XO_CLOAD_LOCK_CLR_REG         (CAT1_AON_DIAG_RB_BASE + 0x9C)  /* XO_CLOAD_LOCK_CLR */
#define CAT1_AON_DIAG_RB_BANKB_IO_MS_REG               (CAT1_AON_DIAG_RB_BASE + 0xD0)  /* BANKB_IO_MS */
#define CAT1_AON_DIAG_RB_BANKC_IO_MS_REG               (CAT1_AON_DIAG_RB_BASE + 0xD4)  /* BANKC_IO_MS */
#define CAT1_AON_DIAG_RB_ULP_PD_DELAY0_REG             (CAT1_AON_DIAG_RB_BASE + 0x100) /* ULP_PD_DELAY0 */
#define CAT1_AON_DIAG_RB_ULP_PD_DELAY1_REG             (CAT1_AON_DIAG_RB_BASE + 0x104) /* ULP_PD_DELAY1 */
#define CAT1_AON_DIAG_RB_ULP_DFX_REG                   (CAT1_AON_DIAG_RB_BASE + 0x108) /* ULP_DFX */
#define CAT1_AON_DIAG_RB_ULP_SYSLDO_ADJ_STEP_REG       (CAT1_AON_DIAG_RB_BASE + 0x10C) /* ULP_SYSLDO_ADJ_STEP */
#define CAT1_AON_DIAG_RB_ULP_DFX1_REG                  (CAT1_AON_DIAG_RB_BASE + 0x110) /* ULP_DFX1 */

#endif // __AON_DIAG_RB_REG_OFFSET_H__
