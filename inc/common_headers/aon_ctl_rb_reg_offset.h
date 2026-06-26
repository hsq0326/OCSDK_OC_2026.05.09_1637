/*
 * Copyright (c) CompanyNameMagicTag 2024-2024. All rights reserved.
 * Description:
 * Author:
 * Create: 2024-7-8
 */

#ifndef __AON_CTL_RB_REG_OFFSET_H__
#define __AON_CTL_RB_REG_OFFSET_H__

/* AON_CTL_RB Base address of Module's Register */
#define AON_CTL_RB_BASE                       (0x30061000)

/******************************************************************************/
/*                      V100 AON_CTL_RB Registers' Definitions                            */
/******************************************************************************/

#define AON_CTL_RB_USB_BOOT_REG                 (AON_CTL_RB_BASE + 0x10)  /* usb_boot */
#define AON_CTL_RB_PAD_IN_REG                   (AON_CTL_RB_BASE + 0x14)  /* pad_in */
#define AON_CTL_RB_SSI_CFG_WAIT_TIME_REG        (AON_CTL_RB_BASE + 0x20)  /* ssi_cfg_wait_time */
#define AON_CTL_RB_AON_GLB_CLK_FORCE_EN_REG     (AON_CTL_RB_BASE + 0x24)  /* aon_glb_clk_force_en */
#define AON_CTL_RB_SWD_DISABLE_REG              (AON_CTL_RB_BASE + 0x28)  /* swd_disable */
#define AON_CTL_RB_GPIO_CURRENT_STS_REG         (AON_CTL_RB_BASE + 0x2C)  /* GPIO_CURRENT_STS */
#define AON_CTL_RB_INT_PC_ACPU_REG              (AON_CTL_RB_BASE + 0x30)  /* INT_PC_ACPU */
#define AON_CTL_RB_INT_PC_CCPU_REG              (AON_CTL_RB_BASE + 0x34)  /* INT_PC_CCPU */
#define AON_CTL_RB_CORE_WAIT_ACPU_REG           (AON_CTL_RB_BASE + 0x38)  /* CORE_WAIT_ACPU */
#define AON_CTL_RB_CORE_WAIT_CCPU_REG           (AON_CTL_RB_BASE + 0x3C)  /* CORE_WAIT_CCPU */
#define AON_CTL_RB_A_GPIO_INT_EN_REG            (AON_CTL_RB_BASE + 0x40)  /* A_GPIO_INT_EN */
#define AON_CTL_RB_C_GPIO_INT_EN_REG            (AON_CTL_RB_BASE + 0x44)  /* C_GPIO_INT_EN */
#define AON_CTL_RB_A_GPIO_INT_STS_REG           (AON_CTL_RB_BASE + 0x48)  /* A_GPIO_INT_STS */
#define AON_CTL_RB_C_GPIO_INT_STS_REG           (AON_CTL_RB_BASE + 0x4C)  /* C_GPIO_INT_STS */
#define AON_CTL_RB_CMU_FNPLL_CFG0_REG           (AON_CTL_RB_BASE + 0x50)
#define AON_CTL_RB_CMU_FNPLL_CFG1_REG           (AON_CTL_RB_BASE + 0x54)
#define AON_CTL_RB_CMU_FNPLL_CFG2_REG           (AON_CTL_RB_BASE + 0x58)
#define AON_CTL_RB_CMU_FNPLL_CFG3_REG           (AON_CTL_RB_BASE + 0x5C)
#define AON_CTL_RB_CMU_FNPLL_STATE0_REG         (AON_CTL_RB_BASE + 0x60)
#define AON_CTL_RB_CMU_FNPLL_SIG_REG            (AON_CTL_RB_BASE + 0x64)
#define AON_CTL_RB_CMU_FBDIV_REG                (AON_CTL_RB_BASE + 0x68)
#define AON_CTL_RB_CMU_FRAC_REG                 (AON_CTL_RB_BASE + 0x6C)
#define AON_CTL_RB_EXCEP_CFG_RG_REG             (AON_CTL_RB_BASE + 0x70)
#define AON_CTL_RB_EXCEP_CLR_RG_REG             (AON_CTL_RB_BASE + 0x74)
#define AON_CTL_RB_EXCEP_RO_RG_REG              (AON_CTL_RB_BASE + 0x78)  /* OVP和UVLO和pll_unlock异常观测 */
#define AON_CTL_RB_FNPLL_CTRL_SEL_REG           (AON_CTL_RB_BASE + 0x80)  /* BFNPLL_CTRL_SEL */
#define AON_CTL_RB_FNPLL_CTRL_REG_REG           (AON_CTL_RB_BASE + 0x84)  /* BFNPLL_CTRL_REG */
#define AON_CTL_RB_FNPLL_CTRL_HW_EN_REG         (AON_CTL_RB_BASE + 0x88)  /* BFNPLL_CTRL_HW_EN */
#define AON_CTL_RB_EFUSE0_DATA0_REG             (AON_CTL_RB_BASE + 0x100) /* EFUSE0数据寄存器 */
#define AON_CTL_RB_EFUSE0_DATA1_REG             (AON_CTL_RB_BASE + 0x104) /* EFUSE1数据寄存器 */
#define AON_CTL_RB_EFUSE0_DATA2_REG             (AON_CTL_RB_BASE + 0x108) /* EFUSE2数据寄存器 */
#define AON_CTL_RB_EFUSE0_DATA3_REG             (AON_CTL_RB_BASE + 0x10C) /* EFUSE3数据寄存器 */
#define AON_CTL_RB_EFUSE0_DATA4_REG             (AON_CTL_RB_BASE + 0x110) /* EFUSE4数据寄存器 */
#define AON_CTL_RB_EFUSE0_DATA5_REG             (AON_CTL_RB_BASE + 0x114) /* EFUSE5数据寄存器 */
#define AON_CTL_RB_EFUSE0_DATA6_REG             (AON_CTL_RB_BASE + 0x118) /* EFUSE6数据寄存器 */
#define AON_CTL_RB_EFUSE0_DATA7_REG             (AON_CTL_RB_BASE + 0x11C) /* EFUSE7数据寄存器 */
#define AON_CTL_RB_EFUSE0_DATA8_REG             (AON_CTL_RB_BASE + 0x120) /* EFUSE8数据寄存器 */
#define AON_CTL_RB_EFUSE0_DATA9_REG             (AON_CTL_RB_BASE + 0x124) /* EFUSE9数据寄存器 */
#define AON_CTL_RB_RFPLL_UNLOCK_WAKEUP_EN_REG   (AON_CTL_RB_BASE + 0x128) /* RFPLL_UNLOCK_WAKEUP_EN */
#define AON_CTL_RB_USB_VBUS_IN_GRM_TIME_REG     (AON_CTL_RB_BASE + 0x12C) /* USB_VBUS_IN_GRM_TIME */
#define AON_CTL_RB_SIM_HPD_IN_GRM_TIME_REG      (AON_CTL_RB_BASE + 0x130) /* SIM_HPD_IN_GRM_TIME */
#define AON_CTL_RB_JTAG_WAKEUP_EN_REG           (AON_CTL_RB_BASE + 0x134) /* JTAG_WAKEUP_EN */
#define AON_CTL_RB_A_GPIO_WAKEUP_EN_REG         (AON_CTL_RB_BASE + 0x138) /* A_GPIO_WAKEUP_EN */
#define AON_CTL_RB_C_GPIO_WAKEUP_EN_REG         (AON_CTL_RB_BASE + 0x13C) /* C_GPIO_WAKEUP_EN */
#define AON_CTL_RB_A_PU_C_REG                   (AON_CTL_RB_BASE + 0x140) /* A核唤醒C核 */
#define AON_CTL_RB_GLB_RST_DELAY_REG            (AON_CTL_RB_BASE + 0x148) /* GLB_RST_DELAY */
#define AON_CTL_RB_EFUSE_PWR_MASK_REG           (AON_CTL_RB_BASE + 0x150) /* EFUSE烧写模拟电钳位信号 */
#define AON_CTL_RB_EFUSE_PWR_STS_REG            (AON_CTL_RB_BASE + 0x154) /* EFUSE状态信号 */
#define AON_CTL_RB_BUCK1_VSET_AUTO_ECO_REG      (AON_CTL_RB_BASE + 0x158) /* BUCK1_VSET_AUTO_ECO */
#define AON_CTL_RB_BUCK_ECO_OTP_CTRL0_REG       (AON_CTL_RB_BASE + 0x15C) /* BUCK_ECO_OTP_CTRL0 */
#define AON_CTL_RB_BUCK_ECO_OTP_CTRL1_REG       (AON_CTL_RB_BASE + 0x160) /* BUCK_ECO_OTP_CTRL1 */
#define AON_CTL_RB_BUCK_ECO_OTP_CTRL2_REG       (AON_CTL_RB_BASE + 0x164) /* BUCK_ECO_OTP_CTRL0 */
#define AON_CTL_RB_BANKAD_HDRX_CTRL_REG         (AON_CTL_RB_BASE + 0x178) /* BANKAD_HDRX_CTRL */
#define AON_CTL_RB_SHARE_BUS_AUTO_CG_BYPASS_REG (AON_CTL_RB_BASE + 0x200) /* SHARE总线自动门控寄存器 */
#define AON_CTL_RB_ASUB_BUS_AUTO_CG_BYPASS_REG  (AON_CTL_RB_BASE + 0x204) /* ASUB总线自动门控寄存器 */
#define AON_CTL_RB_CSUB_BUS_AUTO_CG_BYPASS_REG  (AON_CTL_RB_BASE + 0x208) /* CSUB总线自动门控寄存器 */

#endif // __AON_CTL_RB_REG_OFFSET_H__
