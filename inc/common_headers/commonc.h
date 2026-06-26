/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef __COMMONC_H__
#define __COMMONC_H__

#include "stdint.h"
#include "stdbool.h"
#include "stddef.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif


#if defined(UT_TEST) || defined(ST_TEST) || defined(IT_TEST)
    #define STATIC_UT
    #define likely(x)     (x)
    #define unlikely(x)   (x)
#else
    #define STATIC_UT static
#endif

#ifdef ROBOT_TEST
#define STATIC_UNIT_TESTABLE
#else
#define STATIC_UNIT_TESTABLE static
#endif

#define MS_IN_1_SEC       1000
#define MS_IN_1_MIN       60000
#define MS_IN_1_DECIHOUR  360000
#define MS_IN_1_HOUR      3600000
#define MS_IN_15_MINS     (MS_IN_1_HOUR / 4)
#define MINS_IN_1_HOUR    60
#define MINS_IN_2_HOURS   120
#define SECS_IN_1_MIN     60

#define U8_INFINITY     0xFF
#define U16_INFINITY    0xFFFF
#define U32_INFINITY    0xFFFFFFFF
#define S16_MAX_VALUE   0x7FFF
#define S32_MAX_VALUE   0x7FFFFFFF

#ifndef EOK
#define EOK 0
#endif

#define ext_chk_securec(func) do { \
    if ((func) != EOK) {          \
        ext_assert(EXT_FALSE);      \
    }                             \
} while (0)

#define ext_chk_securec_no_ret(func) do { \
    if ((func) != EOK) {                  \
    }                                     \
} while (0)

#define ext_chk_securec_ret_void(func) do { \
    if ((func) != EOK) {                    \
    }                                       \
} while (0)

#define ext_chk_securec_snprintf_on_fail(func) do { \
    if ((func) <= 0) {                             \
        ext_assert(EXT_FALSE);                       \
    }                                              \
} while (0)

#ifndef offsetof
#define offsetof(TYPE, MEMBER) ((uint32_t) &((TYPE *)0)->MEMBER)
#endif
#ifndef AT_ATEXTERN_CMAKE
#ifndef NOMINMAX
#ifndef BUILD_WITH_ARMV9
#ifndef max
#define max(a, b) ((a) > (b) ? (a) : (b))
#endif
#ifndef min
#define min(a, b) ((a) < (b) ? (a) : (b))
#endif
#endif
#endif
#endif

#define base_min(x1, x2)                (((x1) > (x2)) ? (x2) : (x1))
#define base_max(x1, x2)                (((x1) > (x2)) ? (x1) : (x2))
#ifndef AT_ATEXTERN_CMAKE
#ifndef unused
#define unused(var) do { (void)(var); } while (0)
#endif
#endif

#define unused_define(var) do { int (unused_##var) = (int)(var); (void)(unused_##var);} while (0)

#define NIBBLE_SHIFT         4
#define BYTE_SHIFT           8
#define SHIFT_1              1
#define SHIFT_2              2
#define SHIFT_3              3
#define SHIFT_4              4
#define SHIFT_5              5
#define SHIFT_6              6
#define SHIFT_7              7
#define SHIFT_8              8
#define SHIFT_9              9
#define SHIFT_10             10
#define SHIFT_11             11
#define SHIFT_12             12
#define SHIFT_13             13
#define SHIFT_14             14
#define SHIFT_15             15
#define SHIFT_16             16
#define SHIFT_17             17
#define SHIFT_18             18
#define SHIFT_19             19
#define SHIFT_20             20
#define SHIFT_21             21
#define SHIFT_22             22
#define SHIFT_23             23
#define SHIFT_24             24
#define SHIFT_25             25
#define SHIFT_26             26
#define SHIFT_27             27
#define SHIFT_28             28
#define SHIFT_29             29
#define SHIFT_30             30
#define SHIFT_31             31
#define NUM_BITS_PER_BYTE   8
#define NUM_BYTES_PER_WORD  4

#define makeuint16(lo, hi)  ((uint16_t)(((lo) & 0xff) | (((hi) & 0xff) << 8)))
#define makeuint8(lo, hi)    ((uint8_t)(((lo) & 0x0f) | (((hi) & 0x0f) << NIBBLE_SHIFT)))

#define hiuint8(val)        ((uint8_t)(((val) >> 8) & 0xff))
#define louint8(val)        ((uint8_t)(((val) >> 0) & 0xff))
#define hiuint16(val)       ((uint16_t)(((val) >> 16) & 0xffff))
#define louint16(val)       ((uint16_t)(((val) >>  0) & 0xffff))

#define lonibble(val)        ((uint8_t)((val) & 0x0F))
#define hinibble(val)        ((uint8_t)(((val) >> NIBBLE_SHIFT) & 0x0F))
#define lo_to_hi_nibble(val) ((uint8_t)(((val) << NIBBLE_SHIFT) & 0xF0))
#define swap_nibbles(val) ((((val) << NIBBLE_SHIFT) & (0xF0)) | (((val) >> NIBBLE_SHIFT) & (0x0F)))

/* get byte after right shift */
#define shift_r0(val)       ((uint8_t)((val) & 0xFF))
#define shift_r8(val)       ((uint8_t)(((val) >> 8) & 0xFF))
#define shift_r16(val)      ((uint8_t)(((val) >> 16) & 0xFF))
#define shift_r24(val)      ((uint8_t)(((val) >> 24) & 0xFF))

#define shift_l0(val)       (((uint32_t)(val)) & 0x000000FF)
#define shift_l8(val)       ((((uint32_t)(val)) << 8) & 0x0000FF00)
#define shift_l16(val)      ((((uint32_t)(val)) << 16) & 0x00FF0000)
#define shift_l24(val)      ((((uint32_t)(val)) << 24) & 0xFF000000)

#define half(val)            ((val) / 2)
#define quarter(val)         ((val) / 4)
#define times_ten(val)       ((val) * 10)
#define tenth(val)           ((val) / 10)

#define preprocessor_argument_string(x)                 #x

#define bytes_to_bits(val)             ((val) * 8U)
#define bits_to_bytes(val)             ((val) / 8U)
#define bits_to_bytes_rounded_up(val)  (((val) + 7) / 8)

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif
