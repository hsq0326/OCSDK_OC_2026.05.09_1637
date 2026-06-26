/*
 * Copyright (c) @CompanyNameMagicTag 2024-2024. All rights reserved.
 * Description: This file contains the crypto common interface functions
 */
#ifndef CRYPTO_COMMON_H
#define CRYPTO_COMMON_H

#include <stdint.h>

#if defined(UT_TEST)
    #define STATIC_UT
#elif !defined STATIC_UT
    #define STATIC_UT static
#endif

/* Start of the input data should be 4-byte aligned. */
#define CRYPTO_INPUT_WORD_ALIGNED            4
/* Input data length for EEA1/EEA3 should be in multiples of 4. */
#define CRYPTO_EEA1_EEA3_INPUT_LEN_MULTIPLE  4
/* Input data length for EEA2 should be in multiples of 16. */
#define CRYPTO_EEA2_INPUT_LEN_MULTIPLE       16
/* Least Common Multiple for requirements across different ciphering algorithms. */
#define CRYPTO_EEA_INPUT_LEN_LCM             16

typedef struct {
    uint32_t count;        /* COUNT */
    uint32_t fresh_bearer; /* FRESH or BEARER */
    uint32_t dir;          /* DIR */
    uint8_t  *key;         /* Key */
    uint8_t  key_len;      /* Length of key in bytes */
} crypto_inputs;

typedef struct {
    uint16_t total_len;    /* mem size alloc */
    uint16_t data_len;     /* valid data length used size */
    uint8_t *data_ptr;     /* valid data ptr */
    uint8_t *ptr_free;     /* mem allocated ptr */
} data_pdu_t;

void crypto_init_interrupt(void);
void crypto_init(void);
void crypto_deinit(void);

#endif
