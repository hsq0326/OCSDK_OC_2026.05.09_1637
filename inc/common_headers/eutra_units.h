/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: E-UTRA units
 */
#ifndef EUTRA_UNITS_H
#define EUTRA_UNITS_H

#include <stdint.h>

/*
 * This file is for typedefs for things which express a quantity which has
 * units. Using Lint's strong typing (see the manual, section 9), we can make
 * sure that manipulations of these values don't do anything they shouldn't
 * (for example, setting a quantity with one set of units to another set.
 */
typedef int16_t decibels_t; /* int16_t because some of the numbers we deal with are < -127 dB. */

typedef int16_t centibels;

static inline decibels_t centibels_to_decibels(centibels c)
{
    return (decibels_t)(c / 10);  /* 10 centibels in a decibel */
}

static inline centibels decibels_to_centibels(decibels_t c)
{
    return ((centibels)c) * 10;   /* 10 centibels in a decibel */
}

#endif /* EUTRA_UNITS_H */
