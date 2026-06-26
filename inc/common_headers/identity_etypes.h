/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef ETYPES_SHARED_IDENTITY_ETYPES_H_
#define ETYPES_SHARED_IDENTITY_ETYPES_H_

#include "soc_types.h"

#define IDENTITY_MAX_VALUE_LEN               32

#define IDENTITY_SERIAL_NUMBER_LEN           16
#define IDENTITY_PACKED_IMEI_LEN             8
#define IDENTITY_PACKED_SVN_LEN              1
#define IDENTITY_DIEID_LEN                   8
#define IDENTITY_SEC_ROM_VER_LEN             0
#define IDENTITY_SEC_DIGITAL_VER_LEN         4
#define IDENTITY_SEC_RPC_VER_LEN             4
#define IDENTITY_IMAGE_VER_LEN               32
#define IDENTITY_CHECKSUM_LEN                4
#define IDENTITY_CHIP_TYPE_LEN               1


typedef enum {
    /* Serial number may be written to OTP */
    SOC_ID_TYPE_SERIAL_NUMBER = 0,
    /* IMEI may be written to OTP */
    SOC_ID_TYPE_PACKED_IMEI,
    /* SVN is written in KV */
    SOC_ID_TYPE_PACKED_SVN,
    SOC_ID_MAX_SETTABLE = SOC_ID_TYPE_PACKED_SVN,
    /* Die ID is read only */
    SOC_ID_TYPE_DIEID,
    /* Security ROM ID is read only - prevented by the H/W */
    SOC_ID_SEC_ROM_VER,
    /* Security digital version is read only */
    SOC_ID_SEC_DIGITAL_VER,
    /* SEMain oldest supported RPC version is read only */
    SOC_ID_SEC_SUPPORTED_RPC_VER,
    /* SEMain newest local RPC version is read only */
    SOC_ID_SEC_CURRENT_RPC_VER,
    /* SEBL firmware version is read only */
    SOC_ID_SEBL_VER,
    /* SEMain firmware version is read only */
    SOC_ID_SEMAIN_VER,
    /* SERecovery firmware version is read only */
    SOC_ID_SERECOVERY_VER,
    /* PCPU firmware version is read only */
    SOC_ID_PCPU_VER,
    /* ACPU firmware version is read only */
    SOC_ID_ACPU_VER,
    /* Params area checksum */
    SOC_ID_PARAM_CHK,
    /* SEBL code area header checksum is read only */
    SOC_ID_SEBL_CODE_HDR_CHK,
    /* SEMain code area header checksum is read only */
    SOC_ID_SEMAIN_CODE_HDR_CHK,
    /* SERecovery code area header checksum is read only */
    SOC_ID_SERECOVERY_CODE_HDR_CHK,
    /* PCPU code area header checksum is read only */
    SOC_ID_PCPU_CODE_HDR_CHK,
    /* ACPU code area header checksum is read only */
    SOC_ID_ACPU_CODE_HDR_CHK,
    /* SEBL signing area checksum is read only */
    SOC_ID_SEBL_SIGN_CHK,
    /* SEMain signing area checksum is read only */
    SOC_ID_SEMAIN_SIGN_CHK,
    /* SERecovery signing area checksum is read only */
    SOC_ID_SERECOVERY_SIGN_CHK,
    /* PCPU signing area checksum is read only */
    SOC_ID_PCPU_SIGN_CHK,
    /* ACPU signing area checksum is read only */
    SOC_ID_ACPU_SIGN_CHK,
    /* Chip type in OTP, is read only */
    SOC_ID_CHIP_TYPE,

    /* The number of supported IDs */
    SOC_ID_NUM,
    /* Not known */
    SOC_ID_UNKNOWN
} soc_id_type;

typedef enum {
    SOC_ID_CONFIG_FLASH_NON_PERM = 0,
    SOC_ID_CONFIG_FLASH_PERM,
    SOC_ID_CONFIG_EFUSE
} soc_ntpermid_type;

typedef enum {
    SOC_ID_CAT1 = 0,
    SOC_ID_CAT1_IMS,
    SOC_ID_CAT1_TTS
} soc_chip_type;


/* This is a bit-field of all the implemented id types fir this security core build. */
#define IDENTITIY_SUPPORTED_TYPES   ((1 << SOC_ID_TYPE_SERIAL_NUMBER) | \
                                     (1 << SOC_ID_TYPE_PACKED_IMEI) | \
                                     (1 << SOC_ID_TYPE_PACKED_SVN) | \
                                     (1 << SOC_ID_TYPE_DIEID) | \
                                     (1 << SOC_ID_SEC_DIGITAL_VER) | \
                                     (1 << SOC_ID_SEC_SUPPORTED_RPC_VER) | \
                                     (1 << SOC_ID_SEC_CURRENT_RPC_VER) | \
                                     (1 << SOC_ID_CHIP_TYPE))

#endif /* ETYPES_SHARED_IDENTITY_ETYPES_H_ */
