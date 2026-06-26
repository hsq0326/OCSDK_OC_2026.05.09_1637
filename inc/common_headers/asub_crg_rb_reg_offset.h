/*
 * Copyright (c) @CompanyNameMagicTag 2024-2024. All rights reserved.
 * Description: asub_crg_rb_reg_offset.h
 * Author: @CompanyNameTag
 * Create:  2024-04-16
 */

#ifndef __ASUB_CRG_RB_REG_OFFSET_H__
#define __ASUB_CRG_RB_REG_OFFSET_H__

/* ASUB_CRG_RB Base address of Module's Register */
#define ASUB_CRG_RB_BASE                       (0x30005000)

/******************************************************************************/
/*                       ASUB_CRG_RB Registers' Definitions                            */
/******************************************************************************/

#define ASUB_CRG_RB_ACRG_ID_REG    (ASUB_CRG_RB_BASE + 0x0)  /* ACRG_CTLID寄存器 */
#define ASUB_CRG_ACRG_CLKEN_REG    (ASUB_CRG_RB_BASE + 0x20) /* CRG_ACRG_CLKEN_RB_0 */
#define ASUB_CRG_APB_DIV_REG       (ASUB_CRG_RB_BASE + 0x24) /* CRG_ACRG_DIV_RB_0 */
#define ASUB_CRG_I2C0_DIV_REG      (ASUB_CRG_RB_BASE + 0x28) /* CRG_ACRG_DIV_RB_1 */
#define ASUB_CRG_SPI0_DIV_REG      (ASUB_CRG_RB_BASE + 0x2C) /* CRG_ACRG_DIV_RB_2 */
#define ASUB_CRG_SPI1_DIV_REG      (ASUB_CRG_RB_BASE + 0x30) /* CRG_ACRG_DIV_RB_3 */
#define ASUB_CRG_TIMER_DIV_REG     (ASUB_CRG_RB_BASE + 0x34) /* CRG_ACRG_DIV_RB_4 */
#define ASUB_CRG_WDT_DIV_REG       (ASUB_CRG_RB_BASE + 0x38) /* CRG_ACRG_DIV_RB_5 */
#define ASUB_CRG_UART0_DIV_REG     (ASUB_CRG_RB_BASE + 0x3C) /* CRG_ACRG_DIV_RB_6 */
#define ASUB_CRG_UART1_DIV_REG     (ASUB_CRG_RB_BASE + 0x40) /* CRG_ACRG_DIV_RB_7 */
#define ASUB_CRG_I2C1_DIV_REG      (ASUB_CRG_RB_BASE + 0x44) /* CRG_ACRG_DIV_RB_8 */
#define ASUB_CRG_ACRG0_DIV_REG      (ASUB_CRG_RB_BASE + 0x48) /* CRG_ACRG_DIV_RB_9 */
#define ASUB_CRG_ACRG1_DIV_REG      (ASUB_CRG_RB_BASE + 0x4C) /* CRG_ACRG_DIV_RB_10 */
#define ASUB_CRG_I2S_DIV_REG       (ASUB_CRG_RB_BASE + 0x50) /* CRG_ACRG_DIV_RB_11 */
#define ASUB_CRG_PWM0_DIV_REG      (ASUB_CRG_RB_BASE + 0x54) /* CRG_ACRG_DIV_RB_12 */
#define ASUB_CRG_PWM1_DIV_REG      (ASUB_CRG_RB_BASE + 0x58) /* CRG_ACRG_DIV_RB_13 */
#define ASUB_CRG_ACRG_SOFT_RST0_REG (ASUB_CRG_RB_BASE + 0x80) /* CRG_ACRG_SOFT_RST_RB_0 */
#define ASUB_CRG_ACRG_SOFT_RST1_REG (ASUB_CRG_RB_BASE + 0x84) /* CRG_ACRG_SOFT_RST_RB_1 */
#define ASUB_CRG_ACRG_SOFT_RST2_REG (ASUB_CRG_RB_BASE + 0x88) /* CRG_ACRG_SOFT_RST_RB_2 */
#define ASUB_CRG_ACRG_SEL_REG      (ASUB_CRG_RB_BASE + 0x8C) /* CRG_ACRG_SEL_RB_0 */
#define ASUB_CRG_ACRG_STS_REG      (ASUB_CRG_RB_BASE + 0x90) /* CRG_ACRG_STS_RB_1 */

#endif // __ASUB_CRG_RB_REG_OFFSET_H__
