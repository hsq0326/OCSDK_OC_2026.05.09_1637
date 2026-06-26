/**
 * Copyright (c) @CompanyNameMagicTag 2023-2023. All rights reserved. \n
 *
 * Description: Provides pke driver header \n
 * Author: @CompanyNameTag \n
 * History: \n
 * 2023-03-14, Create file. \n
 */
#ifndef UNIFIED_CIPHER_PKE_H
#define UNIFIED_CIPHER_PKE_H

#include <stdint.h>
#include <stdbool.h>
#include "errcode.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

/**
 * @defgroup security_unified_pke PKE
 * @ingroup  drivers_driver_security_unified
 * @{
 */

/**
 * @if Eng
 * @brief ECC curve type
 * @note  TDES is not secure, and we advise not to use it.
 * @else
 * @brief ECC曲线类型
 * @note  TDES不安全，不建议使用。
 * @endif
 */
typedef enum {
    UAPI_DRV_CIPHER_PKE_ECC_TYPE_RFC5639_P256 = 0,      /* RFC 5639 - Brainpool P256/384/512 */
    UAPI_DRV_CIPHER_PKE_ECC_TYPE_RFC5639_P384,          /* RFC 5639 - Brainpool P256/384/512 */
    UAPI_DRV_CIPHER_PKE_ECC_TYPE_RFC5639_P512,          /* RFC 5639 - Brainpool P256/384/512 */
    UAPI_DRV_CIPHER_PKE_ECC_TYPE_FIPS_P256K,            /* NIST FIPS 186-4 P192/224/256/384/521, suggest not to use */
    UAPI_DRV_CIPHER_PKE_ECC_TYPE_FIPS_P192R,            /* NIST FIPS 186-4 P192/224/256/384/521, suggest not to use */
    UAPI_DRV_CIPHER_PKE_ECC_TYPE_FIPS_P224R,            /* NIST FIPS 186-4 P192/224/256/384/521, suggest not to use */
    UAPI_DRV_CIPHER_PKE_ECC_TYPE_FIPS_P256R,            /* NIST FIPS 186-4 P192/224/256/384/521, suggest not to use */
    UAPI_DRV_CIPHER_PKE_ECC_TYPE_FIPS_P384R,            /* NIST FIPS 186-4 P192/224/256/384/521, suggest not to use */
    UAPI_DRV_CIPHER_PKE_ECC_TYPE_FIPS_P521R,            /* NIST FIPS 186-4 P192/224/256/384/521, suggest not to use */
    UAPI_DRV_CIPHER_PKE_ECC_TYPE_RFC7748,               /* RFC 7748 - Curve25519 */
    UAPI_DRV_CIPHER_PKE_ECC_TYPE_RFC7748_448,           /* RFC 7748 - Curve448 */
    UAPI_DRV_CIPHER_PKE_ECC_TYPE_RFC8032,               /* RFC 8032 - ED25519 */
    UAPI_DRV_CIPHER_PKE_ECC_TYPE_SM2,                   /* GMT 0003.2-2012 */
    UAPI_DRV_CIPHER_DRV_PKE_ECC_TYPE_RFC5639_P160,      /* RFC 5639 - Brainpool P160r1 */
    UAPI_DRV_CIPHER_DRV_PKE_ECC_TYPE_RFC5639_P192,      /* RFC 5639 - Brainpool P192r1 */
    UAPI_DRV_CIPHER_DRV_PKE_ECC_TYPE_RFC5639_P224,      /* RFC 5639 - Brainpool P224r1 */
    UAPI_DRV_CIPHER_DRV_PKE_ECC_TYPE_RFC5639_P320,      /* RFC 5639 - Brainpool P320r1 */
    UAPI_DRV_CIPHER_PKE_ECC_TYPE_MAX,
    UAPI_DRV_CIPHER_PKE_ECC_TYPE_INVALID = 0xffffffff,
} uapi_drv_cipher_pke_ecc_curve_type_t;

/**
 * @if Eng
 * @brief Hash algorithm type used for RSA padding
 * @note  SHA1 and SHA224 is not secure, and we advise not to use it.
 * @else
 * @brief RSA填充使用的hash算法类型
 * @note  SHA1和SHA224不安全，不建议使用。
 * @endif
 */
typedef enum {
    UAPI_DRV_CIPHER_PKE_HASH_TYPE_SHA1 = 0x00,  /* not security, suggest not to use */
    UAPI_DRV_CIPHER_PKE_HASH_TYPE_SHA224,     /* not security, suggest not to use */
    UAPI_DRV_CIPHER_PKE_HASH_TYPE_SHA256,
    UAPI_DRV_CIPHER_PKE_HASH_TYPE_SHA384,
    UAPI_DRV_CIPHER_PKE_HASH_TYPE_SHA512,
    UAPI_DRV_CIPHER_PKE_HASH_TYPE_SM3,
    UAPI_DRV_CIPHER_PKE_HASH_TYPE_MAX,
    UAPI_DRV_CIPHER_PKE_HASH_TYPE_INVALID = 0xffffffff,
} uapi_drv_cipher_pke_hash_type_t;

/**
 * @if Eng
 * @brief Buffer security attribute for RSA input messages
 * @else
 * @brief RSA输入消息的缓冲区安全属性
 * @endif
 */
typedef enum {
    UAPI_DRV_CIPHER_PKE_BUF_NONSECURE = 0x00,
    UAPI_DRV_CIPHER_PKE_BUF_SECURE,
    UAPI_DRV_CIPHER_PKE_BUF_INVALID = 0xffffffff,
} uapi_drv_cipher_pke_buffer_secure_t;

/**
 * @if Eng
 * @brief  Common PKE data structure
 * @else
 * @brief PKE通用数据结构体
 * @endif
 */
typedef struct {
    uint32_t  length;   /*!< @if Eng PKE common data buffer length.
                             @else   PKE通用数据缓冲区长度。 @endif */
    uint8_t  *data;     /*!< @if Eng PKE common data buffer.
                             @else   PKE通用数据缓冲区。 @endif */
} uapi_drv_cipher_pke_data_t;

/**
 * @if Eng
 * @brief  ECC public key structure
 * @else
 * @brief ECC公钥结构体
 * @endif
 */
typedef struct {
    uint8_t *x;    /*!< @if Eng X coordinates of the generated public key, the caller ensures it is padded with leading
                                zeros if the effective size of this key is smaller than ecc key size.
                        @else   公钥的X坐标，调用方确保如果此密钥的有效大小小于ecc密钥大小，则用前导零填充。 @endif */
    uint8_t *y;    /*!< @if Eng Y coordinates of the generated public key, the caller ensures it is padded with leading
                                zeros if the effective size of this key is smaller than ecc key size.
                        @else   公钥的Y坐标，调用方确保如果此密钥的有效大小小于ecc密钥大小，则用前导零填充。 @endif */
    uint32_t length;    /*!< @if Eng ECC public key length.
                             @else   RCC公钥长度。 @endif */
} uapi_drv_cipher_pke_ecc_point_t;

/**
 * @if Eng
 * @brief  ECC signature structure
 * @else
 * @brief ECC签名结构体
 * @endif
 */
typedef struct {
    uint8_t *r;    /*!< @if Eng ECC signature R.
                        @else   ECC签名值R。 @endif */
    uint8_t *s;    /*!< @if Eng ECC signature S.
                        @else   ECC签名值S。 @endif */
    uint32_t length;    /*!< @if Eng Length of the ECC signature.
                             @else   ECC签名数据长度。 @endif */
} uapi_drv_cipher_pke_ecc_sig_t;

/**
 * @if Eng
 * @brief  ECC input message structure
 * @else
 * @brief ECC输入消息结构体
 * @endif
 */
typedef struct {
    uint32_t  length;    /*!< @if Eng Length of the ECC input message buffer.
                              @else   ECC输入消息缓冲区长度。 @endif */
    uint8_t  *data;      /*!< @if Eng ECC input message buffer.
                             @else   ECC输入消息缓冲区。 @endif */
    uapi_drv_cipher_pke_buffer_secure_t buf_sec;
} uapi_drv_cipher_pke_msg_t;

/**
 * @if Eng
 * @brief  Generate an ECC Key Pair.
 * @param  [in]    curve_type ECC Curve Type.
 * @param  [in]    input_priv_key Input private key, which can be a null pointer.
 * @param  [out]   output_priv_key Output private key.
 * @param  [out]   output_pub_key Output public key.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t
 * @else
 * @brief  生成ECC秘钥对。
 * @param  [in]    curve_type ECC曲线类型。
 * @param  [in]    input_priv_key 输入私钥，可以为空指针。
 * @param  [out]   output_priv_key 输出私钥。
 * @param  [out]   output_pub_key 输出公钥。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_drv_cipher_pke_ecc_gen_key(uapi_drv_cipher_pke_ecc_curve_type_t curve_type,
    const uapi_drv_cipher_pke_data_t *input_priv_key,
    const uapi_drv_cipher_pke_data_t *output_priv_key,
    const uapi_drv_cipher_pke_ecc_point_t *output_pub_key);

/**
 * @if Eng
 * @brief  ECC Signature.
 * @param  [in]    curve_type ECC Curve Type.
 * @param  [in]    priv_key Input private key.
 * @param  [in]    hash Input digest.
 * @param  [out]   sig Output Signature.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t
 * @else
 * @brief  椭圆曲线数字签名。
 * @param  [in]    curve_type ECC曲线类型。
 * @param  [in]    priv_key 输入私钥。
 * @param  [in]    hash 输入摘要。
 * @param  [out]   sig 输出签名。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_drv_cipher_pke_ecdsa_sign(uapi_drv_cipher_pke_ecc_curve_type_t curve_type,
    const uapi_drv_cipher_pke_data_t *priv_key,
    const uapi_drv_cipher_pke_data_t *hash,
    const uapi_drv_cipher_pke_ecc_sig_t *sig);

/**
 * @if Eng
 * @brief  ECC signature verification.
 * @param  [in]    curve_type ECC Curve Type.
 * @param  [in]    pub_key Input public key.
 * @param  [in]    hash Input digest.
 * @param  [in]    sig Input Signature.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t
 * @else
 * @brief  椭圆曲线数字ECC验签。
 * @param  [in]    curve_type ECC曲线类型。
 * @param  [in]    pub_key 输入公钥。
 * @param  [in]    hash 输入摘要。
 * @param  [in]    sig 输入签名。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_drv_cipher_pke_ecdsa_verify(uapi_drv_cipher_pke_ecc_curve_type_t curve_type,
    const uapi_drv_cipher_pke_ecc_point_t *pub_key,
    const uapi_drv_cipher_pke_data_t *hash,
    const uapi_drv_cipher_pke_ecc_sig_t *sig);

/**
 * @if Eng
 * @brief  Elliptical Curve Diffie-Helman(ECDH) for key exchange.
 * @param  [in]    curve_type ECC Curve Type.
 * @param  [in]    input_pub_key Input public key.
 * @param  [in]    input_priv_key Input private key.
 * @param  [out]   output_shared_key Output exchanged key .
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t
 * @else
 * @brief  椭圆曲线迪菲-赫尔曼秘钥协商。
 * @param  [in]    curve_type ECC曲线类型。
 * @param  [in]    input_pub_key 输入公钥。
 * @param  [in]    input_priv_key 输入私钥。
 * @param  [out]   output_shared_key 输出协商秘钥。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_drv_cipher_pke_ecc_gen_ecdh_key(uapi_drv_cipher_pke_ecc_curve_type_t curve_type,
    const uapi_drv_cipher_pke_ecc_point_t *input_pub_key,
    const uapi_drv_cipher_pke_data_t *input_priv_key,
    const uapi_drv_cipher_pke_data_t *output_shared_key);

/**
 * @if Eng
 * @brief  Check whether the point is on the elliptic curve.
 * @param  [in]    curve_type ECC Curve Type.
 * @param  [in]    pub_key Input public key.
 * @param  [out]   is_on_curve Output result.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t
 * @else
 * @brief  检查点是否在椭圆曲线上。
 * @param  [in]    curve_type ECC曲线类型。
 * @param  [in]    pub_key 输入公钥。
 * @param  [out]   is_on_curve 输出结果。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_drv_cipher_pke_check_dot_on_curve(uapi_drv_cipher_pke_ecc_curve_type_t curve_type,
    const uapi_drv_cipher_pke_ecc_point_t *pub_key, bool *is_on_curve);

/**
 * @if Eng
 * @brief  SM3 digest calculation for SM2.
 * @param  [in]    sm2_id SM2 ID.
 * @param  [in]    pub_key Input public key.
 * @param  [in]    msg Input message.
 * @param  [out]   hash Output digest.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t
 * @else
 * @brief  SM2杂凑的SM3摘要计算。
 * @param  [in]    sm2_id SM2 ID。
 * @param  [in]    pub_key 输入公钥。
 * @param  [in]    msg 输入消息。
 * @param  [out]   hash 输出摘要。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_drv_cipher_pke_sm2_dsa_hash(const uapi_drv_cipher_pke_data_t *sm2_id,
    const uapi_drv_cipher_pke_ecc_point_t *pub_key,
    const uapi_drv_cipher_pke_msg_t *msg,
    uapi_drv_cipher_pke_data_t *hash);

/**
 * @if Eng
 * @brief  SM2 public key encryption.
 * @param  [in]    pub_key Input public key.
 * @param  [in]    plain_text Input plain text.
 * @param  [out]   cipher_text Output cipher text.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t
 * @else
 * @brief  SM2公钥加密。
 * @param  [in]    pub_key 输入公钥。
 * @param  [in]    plain_text 输入明文。
 * @param  [out]   cipher_text 输出密文。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_drv_cipher_pke_sm2_public_encrypt(const uapi_drv_cipher_pke_ecc_point_t *pub_key,
    const uapi_drv_cipher_pke_data_t *plain_text,
    const uapi_drv_cipher_pke_data_t *cipher_text);

/**
 * @if Eng
 * @brief  SM2 private key decryption.
 * @param  [in]    priv_key Input private key.
 * @param  [in]    cipher_text Input cipher text.
 * @param  [out]   plain_text Output plain text.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t
 * @else
 * @brief  SM2私钥解密。
 * @param  [in]    priv_key 输入私钥。
 * @param  [in]    cipher_text 输入密文。
 * @param  [out]   plain_text 输出明文。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_drv_cipher_pke_sm2_private_decrypt(const uapi_drv_cipher_pke_data_t *priv_key,
    const uapi_drv_cipher_pke_data_t *cipher_text,
    const uapi_drv_cipher_pke_data_t *plain_text);

/**
 * @}
 */

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif