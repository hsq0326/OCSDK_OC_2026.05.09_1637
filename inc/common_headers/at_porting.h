/**
 * Copyright (c) @CompanyNameMagicTag 2024-2024. All rights reserved. \nPDM
 *
 * Description: Provides at_porting \n
 * Author: @CompanyNameTag \n
 * History: \n
 * 2024-01-03, Create file. \n
 */

#ifndef AT_PORTING_H
#define AT_PORTING_H

#include "at_config.h"
#include "at_base.h"

#define AT_NV_URC_CTRL_MAXNUM    4

typedef enum {
    AT_NV_BYTE_0                = 0,
    AT_NV_BYTE_1                = 1,
    AT_NV_BYTE_2                = 2,
    AT_NV_BYTE_3                = 3,
    AT_NV_BYTE_4                = 4,
    AT_NV_BYTE_5                = 5,
    AT_NV_BYTE_6                = 6,
    AT_NV_BYTE_7                = 7,
    AT_NV_BYTE_8                = 8,
    AT_NV_BYTE_9                = 9,
    AT_NV_BYTE_10               = 10,
    AT_NV_BYTE_11               = 11,
    AT_NV_BYTE_12               = 12,
    AT_NV_BYTE_13               = 13,
    AT_NV_BYTE_14               = 14,
    AT_NV_BYTE_15               = 15,
    AT_NV_BYTE_16               = 16,
    AT_NV_BYTE_17               = 17,
    AT_NV_BYTE_18               = 18,
    AT_NV_BYTE_19               = 19,
    AT_NV_BYTE_20               = 20,
    AT_NV_BYTE_21               = 21,
    AT_NV_BYTE_22               = 22,
    AT_NV_BYTE_23               = 23,
    AT_NV_BYTE_24               = 24,
    AT_NV_BYTE_25               = 25,
    AT_NV_BYTE_26               = 26,
    AT_NV_BYTE_27               = 27,
    AT_NV_BYTE_28               = 28,
    AT_NV_BYTE_29               = 29,
    AT_NV_BYTE_30               = 30,
    AT_NV_BYTE_31               = 31,
    AT_NV_MAX_NUMBER            = 31,
} at_nv_urc_ctrl_offset_t;

/** Entry for the initialization to Register AT basic functions.
 * @param    None
 * @return   None.
 */
void at_base_api_register(void);

#endif