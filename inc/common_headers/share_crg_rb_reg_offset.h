/*
 * Copyright (c) @CompanyNameMagicTag 2024-2024. All rights reserved.
 * Description: Share crg definitions
 * Author: @CompanyNameTag
 * History:
 * 2024-12-18, Create file.
 */

#ifndef __SHARE_CRG_RB_REG_OFFSET_H__
#define __SHARE_CRG_RB_REG_OFFSET_H__

/* SHARE_CRG_RB Base address of Module's Register */
#define SHARE_CRG_RB_BASE                       (0x30023000)

/******************************************************************************/
/*                      SHARE_CRG_RB Registers' Definitions                            */
/******************************************************************************/

#define SHARE_CRG_RB_SHARE_CTL_ID_REG              (SHARE_CRG_RB_BASE + 0x0)  /* SHARE_CTLID寄存器 */
#define SHARE_CRG_RB_CRG_SHARE_CLKEN_RB_0_REG      (SHARE_CRG_RB_BASE + 0x20) /* CRG_SHARE_CLKEN_RB_0 */
#define SHARE_CRG_RB_CRG_SHARE_DIV_RB_0_REG        (SHARE_CRG_RB_BASE + 0x24) /* CRG_SHARE_DIV_RB_0 */
#define SHARE_CRG_RB_CRG_SHARE_STS_RB_0_REG        (SHARE_CRG_RB_BASE + 0x28) /* CRG_SHARE_STS_RB_0 */
#define SHARE_CRG_RB_CRG_SHARE_SOFT_RST_RB_0_REG   (SHARE_CRG_RB_BASE + 0x2C) /* CRG_SHARE_SOFT_RST_RB_0 */
#define SHARE_CRG_RB_CRG_SHARE_SEL_RB_0_REG        (SHARE_CRG_RB_BASE + 0x30) /* CRG_SHARE_SEL_RB_0 */
#define SHARE_CRG_RB_CRG_SHARE_DIV_RB_1_REG        (SHARE_CRG_RB_BASE + 0x34) /* CRG_SHARE_DIV_RB_1 */
#define SHARE_CRG_RB_HW_SHARE_FNPLL_CLKEN_STS_REG  (SHARE_CRG_RB_BASE + 0x40) /* FNPLL门控状态寄存器 */
#define SHARE_CRG_RB_HW_SHARE_BUS_MUX_STS_REG      (SHARE_CRG_RB_BASE + 0x44) /* 系统时钟档位状态寄存器 */
#define SHARE_CRG_RB_HW_SHARE_FNPLL_CLKEN_ASYS_REG (SHARE_CRG_RB_BASE + 0x60) /* FNPLL门控A核投票寄存器 */
#define SHARE_CRG_RB_HW_SHARE_BUS_MUX_ASYS_REG     (SHARE_CRG_RB_BASE + 0x64) /* 系统时钟档位A核投票寄存器 */
#define SHARE_CRG_RB_HW_SHARE_FNPLL_CLKEN_CSYS_REG (SHARE_CRG_RB_BASE + 0x80) /* FNPLL门控C核投票寄存器 */
#define SHARE_CRG_RB_HW_SHARE_BUS_MUX_CSYS_REG     (SHARE_CRG_RB_BASE + 0x84) /* 系统时钟档位C核投票寄存器 */

#endif // __SHARE_CRG_RB_REG_OFFSET_H__
