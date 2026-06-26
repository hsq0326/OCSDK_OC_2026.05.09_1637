/*
 * Copyright (c) @CompanyNameMagicTag 2024-2024. All rights reserved.
 * Description: This file contains the AES interface functions
 */
#ifndef AES_FUNC_H
#define AES_FUNC_H
#include "crypto_common.h"

#define LEN_16_BYTES          (16)
/*
 * F8/F9 Inputs
 * count: 32-bit Count, Frame dependent input.
 * fresh: 5-bit Bearer identity (in the LSB side).
 * dir :1 bit, direction of transmission.
 * key: 128 bit Confidentiality Key.
 * key_len: key length in bytes.
 */
typedef struct {
    uint8_t key[LEN_16_BYTES];
    uint8_t iv[LEN_16_BYTES];
    uint8_t *data;
    uint16_t data_16_byte_length;
} eea2_preprocessor_outputs;

typedef struct {
    uint8_t key[LEN_16_BYTES];
    uint16_t remainder;
    uint8_t *input_stream;
    uint16_t data_16_byte_length;
} eia2_preprocessor_outputs;

/**
 * F8 using AES.
 *
 * @param  data_pdu         data to be ciphered
 * @param  in               inputs for F8 - see crypto_inputs
 *
 */
void eea2_f8(data_pdu_t *data_pdu, crypto_inputs *in);

/**
 * F9 using AES.
 *
 * @param  mac_i            calculated MAC-I
 * @param  mac_i_len        length of calculated MAC-I in bytes
 * @param  data_pdu         data on which to calculate MAC-I
 * @param  in               inputs for F9 - see crypto_inputs
 *
 */
void eia2_f9(uint8_t *mac_i, uint8_t mac_i_len, data_pdu_t *data_pdu, crypto_inputs *in);

#ifdef FOR_CHIP_TEST
int eea2_f8_pre_for_v_test(uint8_t *data_bits, uint32_t data_bits_len, crypto_inputs *in);
int eia2_f9_pre_for_v_test(uint8_t *data_bits, uint32_t data_bits_len, crypto_inputs *in);
#endif
int eea2_f8_preprocessor(uint8_t *data, uint32_t data_bytes_len, crypto_inputs *in,
    uint32_t max_data_bytes_len, eea2_preprocessor_outputs *output);
int eia2_f9_preprocessor(uint8_t *data, uint32_t data_bytes_len, crypto_inputs *in,
    uint32_t max_data_bytes_len, eia2_preprocessor_outputs *output);
#endif
