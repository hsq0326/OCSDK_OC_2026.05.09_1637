/**
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2024-2024. All rights reserved.
 *
 * Description: Provides share ctrl register definition
 * Author: CompanyName
 * History:
 * 2024-09-25, Create file.
 */
#ifndef __SHARE_CTL_RB_REG_OFFSET_H__
#define __SHARE_CTL_RB_REG_OFFSET_H__

/* SHARE_CTL_RB Base address of Module's Register */
#define SHARE_CTL_RB_BASE                       (0x30021000)

/******************************************************************************/
/*                      HI2131V100 SHARE_CTL_RB Registers' Definitions                            */
/******************************************************************************/

#define SHARE_CTL_RB_GP_REG0_REG                    (SHARE_CTL_RB_BASE + 0x10)  /* 通用寄存器0 */
#define SHARE_CTL_RB_GP_REG1_REG                    (SHARE_CTL_RB_BASE + 0x14)  /* 通用寄存器1 */
#define SHARE_CTL_RB_GP_REG2_REG                    (SHARE_CTL_RB_BASE + 0x18)  /* 通用寄存器2 */
#define SHARE_CTL_RB_GP_REG3_REG                    (SHARE_CTL_RB_BASE + 0x1C)  /* 通用寄存器3 */
#define SHARE_CTL_RB_GP_REG4_REG                    (SHARE_CTL_RB_BASE + 0x20)  /* 通用寄存器4 */
#define SHARE_CTL_RB_GP_REG5_REG                    (SHARE_CTL_RB_BASE + 0x24)  /* 通用寄存器5 */
#define SHARE_CTL_RB_GP_REG6_REG                    (SHARE_CTL_RB_BASE + 0x28)  /* 通用寄存器6 */
#define SHARE_CTL_RB_GP_REG7_REG                    (SHARE_CTL_RB_BASE + 0x2C)  /* 通用寄存器7 */
#define SHARE_CTL_RB_SP_RAM_TMOD_L_REG              (SHARE_CTL_RB_BASE + 0x40)  /* SP RAM调速寄存器 */
#define SHARE_CTL_RB_SP_RAM_TMOD_H_REG              (SHARE_CTL_RB_BASE + 0x44)  /* SP RAM调速寄存器 */
#define SHARE_CTL_RB_TP_RAM_TMOD_REG                (SHARE_CTL_RB_BASE + 0x48)  /* TP RAM调速寄存器 */
#define SHARE_CTL_RB_ROM_CFG_REG                    (SHARE_CTL_RB_BASE + 0x4C)  /* ROM调速寄存器 */
#define SHARE_CTL_RB_SHARE_MEM_MONITOR_EN_REG       (SHARE_CTL_RB_BASE + 0x80)  /* SHARE_MEM写监测使能 */
#define SHARE_CTL_RB_SHARE_MEM_MONITOR_ADDR_L_REG   (SHARE_CTL_RB_BASE + 0x84)  /* SHARE_MEM写监测低地址 */
#define SHARE_CTL_RB_SHARE_MEM_MONITOR_ADDR_H_REG   (SHARE_CTL_RB_BASE + 0x88)  /* SHARE_MEM写监测高地址 */
#define SHARE_CTL_RB_SHARE_MEM_MONITOR_INT_MASK_REG (SHARE_CTL_RB_BASE + 0x8C)  /* SHARE_MEM写监测中断屏蔽 */
#define SHARE_CTL_RB_SHARE_MEM_MONITOR_INT_CLR_REG  (SHARE_CTL_RB_BASE + 0x90)  /* SHARE_MEM写监测中断清除 */
#define SHARE_CTL_RB_SHARE_MEM_MONITOR_INT_STS_REG  (SHARE_CTL_RB_BASE + 0x94)  /* SHARE_MEM写监测中断状态 */
#define SHARE_CTL_RB_CALI_CFG_REG                   (SHARE_CTL_RB_BASE + 0xB0)
#define SHARE_CTL_RB_CALI_CNT_CFG_REG               (SHARE_CTL_RB_BASE + 0xB4)
#define SHARE_CTL_RB_CALI_CNT_RESULT_REG            (SHARE_CTL_RB_BASE + 0xB8)
#define SHARE_CTL_RB_SHARE_AHB_HREADY_MODE_SEL_REG  (SHARE_CTL_RB_BASE + 0x104) /* AHB hready模式配置寄存器 */
#define SHARE_CTL_RB_SHARE_ICM_PRIORITY1_REG        (SHARE_CTL_RB_BASE + 0x108) /* SHARE_ICM优先级配置寄存器 */
#define SHARE_CTL_RB_SHARE_ICM_PRIORITY2_REG        (SHARE_CTL_RB_BASE + 0x10C) /* SHARE_ICM优先级配置寄存器 */
#define SHARE_CTL_RB_SHARE_ICM_PRIORITY3_REG        (SHARE_CTL_RB_BASE + 0x110) /* SHARE_ICM优先级配置寄存器 */
#define SHARE_CTL_RB_SHARE_ICM_PRIORITY4_REG        (SHARE_CTL_RB_BASE + 0x114) /* SHARE_ICM优先级配置寄存器 */
#define SHARE_CTL_RB_SHARE_ICM_PRIORITY5_REG        (SHARE_CTL_RB_BASE + 0x118) /* SHARE_ICM优先级配置寄存器 */
#define SHARE_CTL_RB_SHARE_EH2H_INT_REG             (SHARE_CTL_RB_BASE + 0x120) /* SHARE_EH2H中断查询寄存器 */
#define SHARE_CTL_RB_SHARE_CLK_FORCE_ON_REG         (SHARE_CTL_RB_BASE + 0x140) /* 时钟强制开启配置寄存器 */
#define SHARE_CTL_RB_FUNC_MBIST_CFG_REG             (SHARE_CTL_RB_BASE + 0x160) /* 功能MBIST配置寄存器 */
#define SHARE_CTL_RB_FUNC_MBIST_DATA_IN_REG         (SHARE_CTL_RB_BASE + 0x164) /* 功能MBIST数据寄存器0 */
#define SHARE_CTL_RB_FUNC_MBIST_DATA_OUT_REG        (SHARE_CTL_RB_BASE + 0x168) /* 功能MBIST数据寄存器1 */
#define SHARE_CTL_RB_FUNC_MBIST_CLK_DIV_REG         (SHARE_CTL_RB_BASE + 0x16C) /* 功能MBIST分频寄存器 */
#define SHARE_CTL_RB_IP_BUS_CUR_STS_REG             (SHARE_CTL_RB_BASE + 0x180) /* 外设总线维测寄存器 */
#define SHARE_CTL_RB_IP_AUTO_CG_BYPASS_REG          (SHARE_CTL_RB_BASE + 0x184) /* 外设自动门控寄存器 */
#define SHARE_CTL_RB_SEM0_STS_REG                   (SHARE_CTL_RB_BASE + 0x200) /* 互斥核间锁寄存器 */
#define SHARE_CTL_RB_SEM0_FORCE_CLR_REG             (SHARE_CTL_RB_BASE + 0x204) /* 互斥核间锁寄存器 */
#define SHARE_CTL_RB_SEM1_STS_REG                   (SHARE_CTL_RB_BASE + 0x208) /* 互斥核间锁寄存器 */
#define SHARE_CTL_RB_SEM1_FORCE_CLR_REG             (SHARE_CTL_RB_BASE + 0x20C) /* 互斥核间锁寄存器 */
#define SHARE_CTL_RB_SEM2_STS_REG                   (SHARE_CTL_RB_BASE + 0x210) /* 互斥核间锁寄存器 */
#define SHARE_CTL_RB_SEM2_FORCE_CLR_REG             (SHARE_CTL_RB_BASE + 0x214) /* 互斥核间锁寄存器 */
#define SHARE_CTL_RB_SEM3_STS_REG                   (SHARE_CTL_RB_BASE + 0x218) /* 互斥核间锁寄存器 */
#define SHARE_CTL_RB_SEM3_FORCE_CLR_REG             (SHARE_CTL_RB_BASE + 0x21C) /* 互斥核间锁寄存器 */
#define SHARE_CTL_RB_SEM4_STS_REG                   (SHARE_CTL_RB_BASE + 0x220) /* 互斥核间锁寄存器 */
#define SHARE_CTL_RB_SEM4_FORCE_CLR_REG             (SHARE_CTL_RB_BASE + 0x224) /* 互斥核间锁寄存器 */
#define SHARE_CTL_RB_SEM5_STS_REG                   (SHARE_CTL_RB_BASE + 0x228) /* 互斥核间锁寄存器 */
#define SHARE_CTL_RB_SEM5_FORCE_CLR_REG             (SHARE_CTL_RB_BASE + 0x22C) /* 互斥核间锁寄存器 */
#define SHARE_CTL_RB_A_TO_C_SOFT_IRQ_SET_REG        (SHARE_CTL_RB_BASE + 0x240) /* AtoC软中断触发寄存器 */
#define SHARE_CTL_RB_A_TO_C_SOFT_IRQ_CLEAR_REG      (SHARE_CTL_RB_BASE + 0x244) /* AtoC软中断清零寄存器 */
#define SHARE_CTL_RB_A_TO_C_SOFT_IRQ_EN_REG         (SHARE_CTL_RB_BASE + 0x248) /* AtoC软中断使能寄存器 */
#define SHARE_CTL_RB_A_TO_C_SOFT_IRQ_MASK_REG       (SHARE_CTL_RB_BASE + 0x24C) /* AtoC软中断屏蔽寄存器 */
#define SHARE_CTL_RB_A_TO_C_SOFT_IRQ_STAT_REG       (SHARE_CTL_RB_BASE + 0x250) /* AtoC原始软中断查询寄存器 */
#define SHARE_CTL_RB_C_TO_A_SOFT_IRQ_SET_REG        (SHARE_CTL_RB_BASE + 0x260) /* CtoA软中断触发寄存器 */
#define SHARE_CTL_RB_C_TO_A_SOFT_IRQ_CLEAR_REG      (SHARE_CTL_RB_BASE + 0x264) /* CtoA软中断清零寄存器 */
#define SHARE_CTL_RB_C_TO_A_SOFT_IRQ_EN_REG         (SHARE_CTL_RB_BASE + 0x268) /* CtoA软中断使能寄存器 */
#define SHARE_CTL_RB_C_TO_A_SOFT_IRQ_MASK_REG       (SHARE_CTL_RB_BASE + 0x26C) /* CtoA软中断屏蔽寄存器 */
#define SHARE_CTL_RB_C_TO_A_SOFT_IRQ_STAT_REG       (SHARE_CTL_RB_BASE + 0x270) /* CtoA原始软中断查询寄存器 */
#define SHARE_CTL_RB_A_TO_C_WAKEUP_IRQ_MASK_REG     (SHARE_CTL_RB_BASE + 0x274) /* AtoC唤醒中断屏蔽寄存器 */
#define SHARE_CTL_RB_C_TO_A_WAKEUP_IRQ_MASK_REG     (SHARE_CTL_RB_BASE + 0x278) /* CtoA唤醒中断屏蔽寄存器 */
#define SHARE_CTL_RB_EFUSE_STS_REG                  (SHARE_CTL_RB_BASE + 0x280) /* EFUSE查询寄存器 */
#define SHARE_CTL_RB_USB_REG0_REG                   (SHARE_CTL_RB_BASE + 0xA00) /* USB总线相关寄存器 */
#define SHARE_CTL_RB_USB_REG1_REG                   (SHARE_CTL_RB_BASE + 0xA04) /* USB控制相关寄存器 */
#define SHARE_CTL_RB_USB_REG2_REG                   (SHARE_CTL_RB_BASE + 0xA08) /* USB_VBS来源选择寄存器 */

#endif // __SHARE_CTL_RB_REG_OFFSET_H__
