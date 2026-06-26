/*
 * Copyright (c) @CompanyNameMagicTag 2022-2023. All rights reserved.
 * Description: Application Core Platform Definitions
 * Author: @CompanyNameTag
 * Create:  2022-06-16
 */

#ifndef COMMON_REGS_H
#define COMMON_REGS_H

/* RESERVED. */
#define LAST_WORD_REGISTER0_BASE_ADDR 0x30062020

/* Record bankd veto enable:bit0 A level:bit1~bit3 C level:bit4~bit6. */
#define BANKD_CFG_BASE_ADDR 0x30062024

/* Record bankd veto enable:bit0 A level:bit1~bit3 C level:bit4~bit6.
    bit31:is forceburn but not burn complete */
#define BANKD_CFG_BASE_ADDR 0x30062024
#define BIT_FOR_FORCEBURN 31

/* Record the reset reason value. */
#define REBOOT_REASON_RECORD_BASE_ADDR 0x30062028

/* Record log index number of both cores. */
#define RECORD_SHARE_LOG_INDEX 0x3006202C

/* ACORE_GP_PTR. */
#define ACORE_GP_PTR_BASE_ADD 0x30062030

/* CCORE_GP_PTR. */
#define CCORE_GP_PTR_BASE_ADD 0x30062034

/* SLEEP TIme. */
#define SLEEP_TIME_BASE_ADDR 0x30062038

/* RESERVED. */
#define LAST_WORD_REGISTER7_BASE_ADDR 0x3006203C


/**
 * @}
 */
#endif
