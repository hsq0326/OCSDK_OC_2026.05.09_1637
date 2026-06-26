/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: E-UTRA Time Public Header
 */
#ifndef EUTRA_TIME_H
#define EUTRA_TIME_H

#include <stdint.h>

/* Here time related types are made "STRONG" in Lint
 * This generates warnings if they are Assigned To or From or compared
 * with things of a different type.
 * No check is made if the value is being Assigned to Zero
 * No check is made if the value is being Compared against Zero
 *
 * No check is made if they are being MULTIPLIED by something of a different type
 *
 * No Check is made if they are being ADDED to a different type. This is very annoying.
 * We would prefer to detect this but Lint is unable to do so without ALSO checking for
 * MULTIPLY. If you check for multiply, there is no way to multiply string types by
 * anything as even if they are the same type, the multiply results in type^2 which
 * is still a mismatch.
 */
/* Types which CAN be initialised or compared with constants
 * should allow this in addition to Zero.
 */
typedef uint8_t sf_index;

typedef uint16_t sfn_index;

/* These types indicate the VOLUME of frames & subframes for use in arithmetic
 * that goes outside of the maximum frame or subframe index
 */
/* Cannot assign sfn_count to sfn_index, but can assign sfn_index to sfn_count */
typedef uint32_t sfn_count;

/* Cannot assign sf_count to sf_index, but can assign sf_index to sf_count */
typedef uint32_t sf_count;

typedef uint16_t hfn_index;

/* These types indicate the VOLUME of frames & subframes for use in arithmetic
 * that goes outside of the maximum frame or subframe index
 */
/* Cannot assign sf_count to sf_index but can assign sf_index to sf_count */
typedef uint32_t hfn_count;

typedef uint32_t us;

typedef uint32_t ms;

typedef uint32_t secnds;

typedef uint32_t minuts;

typedef uint32_t hrs;

typedef uint64_t rtc_tick;

static inline ms seconds_to_ms(secnds a)
{
    return (ms)((a) * 1000U);
}

static inline secnds ms_to_seconds(ms a)
{
    return (secnds)((a) / 1000U);
}

/* Usage of this function is such that argument is usually uint16_t or uint32_t,
 * so it isn't declared to be ms which would require a lint exception on almost every call. */
static inline uint32_t ms_to_tenths_of_ms(uint32_t a)
{
    return a * 10U;
}

static inline secnds mins_to_seconds(minuts a)
{
    return (secnds)((a) * 60U);
}

static inline secnds hrs_to_minutes(hrs a)
{
    return (secnds)((a) * 60U);
}

static inline secnds hrs_to_seconds(hrs a)
{
    return (secnds)((a) * 3600U);
}

static inline minuts seconds_to_mins(secnds a)
{
    return (minuts)((a) / 60U);
}

static inline hrs seconds_to_hours(secnds a)
{
    return (hrs)((a) / 3600U);
}

#define EUTRA_MS_IN_1_SEC       1000
#define EUTRA_MS_IN_1_MIN       60000
#define EUTRA_MS_IN_1_DECIHOUR  360000
#define EUTRA_MS_IN_1_HOUR      3600000

#define EUTRA_HFN_MAX                 1024
#define EUTRA_SFN_MAX                 1024
#define EUTRA_SF_PER_FRAME            10     /*!< Number of sub-frames in a frame */
#define EUTRA_SF_DURATION_MS          1      /*!< Subframe time in milliseconds */
#define EUTRA_FRAME_DURATION_MS       (EUTRA_SF_PER_FRAME * EUTRA_SF_DURATION_MS)

#define EUTRA_FRAMES_PER_1_S          100
#define EUTRA_MS_PER_1_S              1000
#define EUTRA_US_PER_MS               1000   /*!< Microseconds per millisecond. */

#endif /* EUTRA_TIME_H */
