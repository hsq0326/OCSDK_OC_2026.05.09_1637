/*
 * Copyright (c) @CompanyNameMagicTag 2021-2021. All rights reserved.
 * Description:  product config
 * Author: @CompanyNameTag
 * Create: 2021-06-16
 */
#ifndef PRODUCT_H
#define PRODUCT_H

#ifndef YES
#define YES (1)
#endif

#ifndef NO
#define NO (0)
#endif

#define USE_FN_PLL                          YES
#define USE_KV_MODE                         NO
#define APP_EXIST                           YES
#define DSP_EXIST                           NO
#define DUAL_DSP_EXIST                      NO
#define GNSS_EXIST                          NO
#define SECURITY_EXIST                      NO

#define IPC_SHARE_NUMS                      2
#define OTP_SET_CLK_PERIOD                  NO
#define SHA512_EXIST                        YES
#define SM4_EXIST                           YES
#define SHA_LAST_PACKAGE_IS_BIG_ENDIAN      YES
#define OTP_FIRST_REGION_BITS               1024
#define OTP_SECOND_REGION_BITS              0
#define RPC_PAYLOAD_MAX_SIZE                1024
#define USE_RPC_MODE                        NO
#define SEC_NEW_RSA                         YES
#define USE_LOAD_SWICH                      NO
#define CODELOADER_CHECK                    NO
#define SFC_FLASH_EXIST                     YES

#if !(defined APPLICATION_VERSION_STRING)
#define APPLICATION_VERSION_STRING "B000"
#endif

#if (defined XX31_PRODUCT_EVB)
#include "product_evb_standard.h"
#endif

#endif