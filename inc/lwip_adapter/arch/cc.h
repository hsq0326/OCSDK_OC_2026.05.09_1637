/*
 * Copyright (c) CompanyNameMagicTag 2023-2024. All rights reserved.
 * Description: LWIP architecture and platform definitions
 */

#ifndef CC_H_
#define CC_H_

#include <stdlib.h>
#include "soc_types.h"
#include "soc_mem_internal.h"
#if defined(TEST_SUITE)
#include "test_suite_log.h"
#endif

#define LWIP_NO_STDINT_H 1
#define LWIP_NO_UNISTD_H 1
#define LWIP_TIMERS_CUSTOM 1
/*

#ifndef AUTOSTAR_LINUX
typedef int ssize_t;
#endif
*/

/**
 *  Typedefs for the types used by lwip -
 *    u8_t, s8_t, u16_t, s16_t, u32_t, s32_t, mem_ptr_t
 */
typedef uint8_t   u8_t;
typedef uint16_t  u16_t;
typedef uint32_t  u32_t;
typedef int8_t    s8_t;
typedef int16_t   s16_t;
typedef int32_t   s32_t;
typedef uint64_t  u64_t;
typedef int64_t   s64_t;
typedef unsigned long mem_ptr_t;

/**
 * Compiler hints for packing lwip's structures
 */

/**
 * Platform specific diagnostic output -
 *   LWIP_PLATFORM_DIAG(x)    - non-fatal, print a message.
 *   LWIP_PLATFORM_ASSERT(x)  - fatal, print message and abandon execution.
 *   Portability defines for printf formatters:
 *   U16_F, S16_F, X16_F, U32_F, S32_F, X32_F, SZT_F
 */
#define LWIP_NO_INTTYPES_H  1

#define X8_F  "02x"
#define U8_F "u"
#define U16_F "u"
#define U32_F "u"
#define X32_F "x"
#define X16_F "x"
#define S16_F "d"
#define S32_F "d"
#define SZT_F ""
/**
 * We are a little endian platform
 *
 */
#define BYTE_ORDER LITTLE_ENDIAN

/**
 * Platform byte swaps.
 * We could use LWIP_PLATFORM_BYTESWAP = 0 and the functions in def.c provided by lwIP.
 */
#define LWIP_PLATFORM_BYTESWAP 1
#define LWIP_PLATFORM_HTONS(x) ((((u16_t)(x))>>8) | (((x)&0xFF)<<8))
#define LWIP_PLATFORM_HTONL(x) ((((u32_t)(x))>>24) | (((x)&0xFF0000)>>8) \
                               | (((x)&0xFF00)<<8) | (((x)&0xFF)<<24))

#if !defined(TEST_SUITE)
#define LWIP_PLATFORM_DIAG(x) do {} while (0)
#define LWIP_PLATFORM_ASSERT(x) do {} while (0)
#else
#define LWIP_PLATFORM_ASSERT(x) do {} while (0)

__attribute__((always_inline))  static inline int __get_BASEPRI_s(void)
{
    int result = 0;
#if !defined(TEST_SUITE)
    __asm volatile ("MRS %0, basepri" : "=r" (result));
#endif
    return (result);
}

/**
 * Used as a runtime (rather than build) control of debug output
 * If the standard LWIP debug defines are set to 'off' then this will
 * not do much (see LWIP_DEBUG and PPP_DEBUG)
 */
extern osal_bool g_lwip_uart_debug_enabled;

#define LWIP_PLATFORM_DIAG(x) do {  \
        if (g_lwip_uart_debug_enabled) \
        { \
            if (__get_BASEPRI_s() != 0) \
                    test_suite_log_stringf_isr x; \
                else \
                    test_suite_log_stringf x; \
        } \
        } while (0)
#endif

/**
 * Computing checksums:
 * 1. load byte by byte, construct 16 bits word and add: not efficient for most platforms
 * 2. load first byte if odd address, loop processing 16 bits words, add last byte.
 * 3. load first byte and word if not 4 byte aligned, loop processing 32 bits words, add last word/byte.
 *
 * 3 looks like the sensible choice, however we have an assembler version so we don't want any.
 */
#if defined (TARGET_CPU_LPC2468)
#define LWIP_CHKSUM_ALGORITHM 0
#else
#define LWIP_CHKSUM_ALGORITHM 3
#endif

#if defined (TARGET_CPU_LPC2468)
/**
 * Assembler version of lwip_standard_chksum which generates TCP checksums.
 * @param data data to checksum (does not need to be aligned)
 * @param length length to checksum
 * @return the checksum
 */
extern unsigned short lwip_standard_chksum_arm(void *data, int length);

/** Function to use for computing the checksum */
#define LWIP_CHKSUM lwip_standard_chksum_arm
#endif


/**
 * We want lwIP to provide error numbers - not the system.
 */
#define LWIP_PROVIDE_ERRNO

/**
 * Map LWIP_RAND straight onto rand() from nlibc.
 */
#define LWIP_RAND() rand()

#endif /* CC_H_ */
