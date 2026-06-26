/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef SOC_SECURITY_H
#define SOC_SECURITY_H
#ifndef BUILD_WITH_ARMV9
#include "crypto_common.h"
#endif
#include "soc_security_etypes.h"

#define NB_IOT_SECURITY_K_ENB_SIZE 32 /* 256 bits */
#define NB_IOT_SECURITY_K_NH_SIZE NB_IOT_SECURITY_K_ENB_SIZE /* 256 bits */
#define NB_IOT_SECURITY_K_RRC_SIZE 16 /* 128 bits */

#define NBIOT_SECURITY_DIRECTION_UPLINK   0
#define NBIOT_SECURITY_DIRECTION_DOWNLINK 1

#define NBIOT_SECURITY_F9_MAC_SIZE 4

#define SOC_SECURITY_F8_KEY_SIZE_BYTES 16
#define SOC_SECURITY_F9_KEY_SIZE_BYTES 16

typedef uint8_t  sec_k_enb[NB_IOT_SECURITY_K_ENB_SIZE];
typedef sec_k_enb  sec_nh;
typedef uint8_t  sec_k_rrc[NB_IOT_SECURITY_K_RRC_SIZE];  /* To be used for Kup_enc, Krrc_int and Krrc_enc */

#ifdef BUILD_WITH_ARMV9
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
#endif

typedef struct {
    uint32_t count; /* Count used for f8() or f9() */
    uint32_t dir; /* Direction used for f8() or f9() */
    data_pdu_t data_pdu; /* Data pdu to be ciphered or checked for integrity */
    uint8_t mac_code[NBIOT_SECURITY_F9_MAC_SIZE]; /* This is only applicable to integrity. */
} ciph_int_common_params;

void soc_security_disable_crypto_auto_cg_bypass(void);

void soc_security_init(void);

void soc_security_deinit(void);

void f8(secu_ciph_alg_t ciph_algo, uint8_t *key, uint32_t bearer, ciph_int_common_params *ci_params);

void f9(secu_int_alg_t integ_algo, uint8_t *key, uint32_t fresh, ciph_int_common_params *ci_params);

void soc_init_cipher_integrity_params(ciph_int_common_params *ci_params, uint32_t count,
    uint8_t *data, uint32_t dir, uint32_t data_len);
/* Key derivation function - generates Kasme, Knasenc, Knasint from input key and parameter string
 *
 * @param *in_key      Pointer to input key
 * @param in_key_len   Input key length (number of bytes)
 * @param msg          Pointer to input parameter octet string S for KDF
 * @param msg_len      Length of string S, in bytes
 *
 * @return *derived_key Pointer to output key (32 bytes, 256 bits)
 */
void key_derivation_function(const uint8_t *in_key,
                             uint8_t in_key_len,
                             const uint8_t *msg,
                             uint8_t msg_len,
                             uint8_t *derived_key);
#endif /* SOC_SECURITY_H */
