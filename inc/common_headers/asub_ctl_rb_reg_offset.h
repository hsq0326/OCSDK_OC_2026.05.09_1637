/**
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2024-2024. All rights reserved.
 *
 * Description: Provides asub ctrl register definition
 * Author: CompanyName
 * History:
 * 2024-09-25, Create file.
 */

#ifndef __ASUB_CTL_RB_REG_OFFSET_H__
#define __ASUB_CTL_RB_REG_OFFSET_H__

/* ASUB_CTL_RB Base address of Module's Register */
#define ASUB_CTL_RB_BASE                       (0x30006000)

/******************************************************************************/
/*                      ASUB_CTL_RB Registers' Definitions                            */
/******************************************************************************/

#define ASUB_CTL_RB_ASUB_GP_REG0_REG             (ASUB_CTL_RB_BASE + 0x10)  /* 通用寄存器0 */
#define ASUB_CTL_RB_ASUB_GP_REG1_REG             (ASUB_CTL_RB_BASE + 0x14)  /* 通用寄存器1 */
#define ASUB_CTL_RB_ASUB_GP_REG2_REG             (ASUB_CTL_RB_BASE + 0x18)  /* 通用寄存器2 */
#define ASUB_CTL_RB_ASUB_GP_REG3_REG             (ASUB_CTL_RB_BASE + 0x1C)  /* 通用寄存器3 */
#define ASUB_CTL_RB_ASUB_AHB_HREADY_MUX_REG      (ASUB_CTL_RB_BASE + 0x104) /* AHB hready模式配置寄存器 */
#define ASUB_CTL_RB_ASUB_AHB_PRIORITY_REG        (ASUB_CTL_RB_BASE + 0x108) /* ASUB_AHB优先级配置寄存器 */
#define ASUB_CTL_RB_PERP_AUTO_CG_BYPASS_REG      (ASUB_CTL_RB_BASE + 0x140) /* 外设自动门控bypass寄存器 */
#define ASUB_CTL_RB_PERP_STS_REG                 (ASUB_CTL_RB_BASE + 0x144) /* 外设状态寄存器 */
#define ASUB_CTL_RB_SPI0_MS_SELECT_REG           (ASUB_CTL_RB_BASE + 0x148) /* SPI0模式选择寄存器 */
#define ASUB_CTL_RB_SPI1_MS_SELECT_REG           (ASUB_CTL_RB_BASE + 0x14C) /* SPI1模式选择寄存器 */
#define ASUB_CTL_RB_SPI_SLEEP_STS_REG            (ASUB_CTL_RB_BASE + 0x150) /* SPI SLEEP状态寄存器 */
#define ASUB_CTL_RB_ASUB_TIMER_EN_REG            (ASUB_CTL_RB_BASE + 0x154) /* ASUB的TIMER使能寄存器 */
#define ASUB_CTL_RB_AWDT_STOP_EN_REG_REG         (ASUB_CTL_RB_BASE + 0x170) /* ASUB的WDT停止寄存器 */
#define ASUB_CTL_RB_ROM_PRIORITY_CFG_REG         (ASUB_CTL_RB_BASE + 0x200) /* SHARE_ROM优先级配置寄存器 */
#define ASUB_CTL_RB_ACPU_NMI_SOFT_INTR_REG       (ASUB_CTL_RB_BASE + 0x204) /* ACPU NMI 软中断寄存器 */
#define ASUB_CTL_RB_ACPU_DFX_SINGALS_REG         (ASUB_CTL_RB_BASE + 0x208) /* ACPU维测相关寄存器 */
#define ASUB_CTL_RB_ASUB_PCPU_LOAD_REG           (ASUB_CTL_RB_BASE + 0x220)
#define ASUB_CTL_RB_ASUB_RPT_MONITOR_ACPU_PC_REG (ASUB_CTL_RB_BASE + 0x224)
#define ASUB_CTL_RB_ASUB_RPT_MONITOR_ACPU_LR_REG (ASUB_CTL_RB_BASE + 0x228)
#define ASUB_CTL_RB_ASUB_RPT_MONITOR_ACPU_SP_REG (ASUB_CTL_RB_BASE + 0x22C)
#define ASUB_CTL_RB_ASUB_GLB_CLK_FORCE_ON_REG    (ASUB_CTL_RB_BASE + 0x240)
#define ASUB_CTL_RB_ASYS_SOFT_IRQ_IN_REG         (ASUB_CTL_RB_BASE + 0x260) /* A核软中断触发寄存器 */
#define ASUB_CTL_RB_ASYS_SOFT_IRQ_CLEAR_REG      (ASUB_CTL_RB_BASE + 0x264) /* A核软中断清零寄存器 */
#define ASUB_CTL_RB_ASYS_SOFT_IRQ_EN_REG         (ASUB_CTL_RB_BASE + 0x268) /* A核软中断使能寄存器 */
#define ASUB_CTL_RB_ASYS_SOFT_IRQ_MASK_REG       (ASUB_CTL_RB_BASE + 0x26C) /* A核软中断屏蔽寄存器 */
#define ASUB_CTL_RB_ASYS_SOFT_IRQ_STAT_REG       (ASUB_CTL_RB_BASE + 0x270) /* A核屏蔽前软中断查询寄存器 */
#define ASUB_CTL_RB_RETENTION_MEM_OBSERVE_REG    (ASUB_CTL_RB_BASE + 0x280) /* RETENTION MEM的观测信号 */

#endif // __ASUB_CTL_RB_REG_OFFSET_H__
