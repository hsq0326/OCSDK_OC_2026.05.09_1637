/*
 * Copyright (c) CompanyNameMagicTag 2024-2024. All rights reserved.
 * Description:
 * Author:
 * Create: 2024-7-3
 */

#ifndef _SOC_IDENTITY_H_
#define _SOC_IDENTITY_H_

#include "soc_ret.h"
#include "securec.h"
#include "soc_mem.h"
#include "errcode.h"
#include "nv.h"
#include "identity_etypes.h"

#define SERIALNUMBER_LENGTH                 IDENTITY_SERIAL_NUMBER_LEN
#define IMEI_PACKED_LENGTH                  IDENTITY_PACKED_IMEI_LEN
#define SVN_PACKED_LENGTH                   IDENTITY_PACKED_SVN_LEN
#define CHIP_TYPE_LENGTH                    IDENTITY_CHIP_TYPE_LEN

#define EXT_MAX_IMSI_LEN                        16
#define EXT_IMEI_LEN                            15
#define EXT_IMEISV_LEN                          16
#define EXT_SVN_LEN                              2
#define EXT_SVN_PACKED_LENGTH                    1
#define EXT_CCID_PACKED_LENGTH                  20
#define EXT_MAX_VERSION_STRING                  64
#define EXT_MAX_MANUFACTURER_IDENTIFIER_LENGTH  64
#define EXT_MAX_SERIAL_NUMBER_LEN               16

#define IMEI_BCD_MAX_DIGIT                  9
#define IMEI_HALF_BYTE                      4
#define IMEI_NECESS_ONE                     1
#define IMEI_EBEN_DOUBLE                    2
#define IMEI_NECESS_TEN                     10

typedef errcode_t (*id_op_fn)(uint8_t *, uint16_t);

typedef enum {
    /* The fetch and write functions don't have a length or attributes */
    ID_CALL_CONTEXT_FETCH_FN,
    ID_CALL_CONTEXT_WRITE_FN,
    /* The KV functions don't have an original function */
    ID_CALL_CONTEXT_GET_FN,
    ID_CALL_CONTEXT_SET_FN
} id_call_context;

/**
 * Save the IMEI in BCD format in the location pointed by imei.
 * IMEI is IMEI_PACKED_LENGTH bytes long.
 * @param imei pointer to the location where IMEI value will be copied.
 * @param len length of imei.
 * @param type permanent type.
 * @return SOC_RET_OK or error code.
 */
soc_ret uapi_get_imei(uint8_t *imei, uint16_t len, soc_ntpermid_type *type);

/**
 * Set the IMEI in BCD format.
 * @param imei pointer where the IMEI to set is stored. IMEI must be IMEI_PACKED_LENGTH bytes long.
 * @param buf_len length of buffer holding IMEI
 * @param imei_len length of imei data
 * @return SOC_RET_OK or error value.
 */
soc_ret uapi_set_imei(uint8_t imei_idx, uint8_t *imei, uint16_t buf_len, uint16_t imei_len);

/**
 * Save the serial number in the location pointed by serial number.
 * @param serialnumber pointer to the location where the serial number value will be copied.
 * @param len length of serialnumber.
 * It must be SERIALNUMBER_LENGTH bytes long.
 * @param type permanent type.
 * @return SOC_RET_OK or error code.
 */
soc_ret uapi_get_serial_number(uint8_t *serialnumber, uint16_t len, soc_ntpermid_type *type);

/**
 * Sets the value of the serial number.
 * @param serialnumber pointer where the serial number to set is stored.
 * @param len length of serialnumber.
 * serialnumber must be SERIALNUMBER_LENGTH bytes long.
 * @return SOC_RET_OK or error value
 */
soc_ret uapi_set_serial_number(uint8_t *serialnumber, uint16_t len);

/**
 * Sets the value of the IMEISV.
 * @param imeisv pointer to the location where the IMEISV will be copied.
 * @param len length of imeisv.
 * @return SOC_RET_OK or error value
 * @note imeisv is given BCD format.
 */
soc_ret uapi_get_imeisv(uint8_t *serialnumber, uint16_t len);

/**
 * Returns the value of the SVN.
 * @param svn pointer to the location where the SVN will be stored.
 * @param len length of svn.
 * @return SOC_RET_OK or error value.
 * @note svn is returned in BCD format.
 */
soc_ret uapi_get_svn(uint8_t *svn, uint16_t len);

/**
 * Sets the value of the SVN.
 * @param svn pointer to the location where the SVN to set is stored.
 * @param length of data buffer
 * @param svn_len length of svn.
 * @return SOC_RET_OK or error value
 * @note svn must be given BCD format.
 */
soc_ret uapi_set_svn(uint8_t *svn, uint16_t buf_len, uint16_t svn_len);

/**
 * Get the manufacturer model
 * @param mmodel buffer where the manufacturer model will be stored as a string.
 * @param mmodel_max_len buffer maximum length.
 * @param mmodel_len length of the manufacturer string copied.
 * @return SOC_RET_OK or error value
 */
soc_ret uapi_get_man_model(char *mmodel, uint16_t mmodel_max_len, uint16_t *mmodel_len);

/**
 * Get the manufacturer identifier
 * @param mident buffer where the manufacturer identifier will be stored as a string.
 * @param mident_max_len buffer length.
 * @param mident_len length of the manufacturer string copied.
 * @return SOC_RET_OK or error value
 */
soc_ret uapi_get_man_identifier(char *mident, uint16_t mident_max_len, uint16_t *mident_len);

/**
 * Migrate the serial number to permanent flash or OTP from flash.
 * @param dest destination where serial number set.
 * @return SOC_RET_OK or error value
 */
soc_ret uapi_set_serialnumber_permanence(soc_ntpermid_type dest);

/**
 * Migrate the imei to permanent flash or OTP from flash.
 * @param dest destination where imei set.
 * @return SOC_RET_OK or error value
 */
soc_ret uapi_set_imei_permanence(soc_ntpermid_type dest);

/**
 * Migrate the svn to permanent flash or OTP from flash.
 * @param dest destination where svn set.
 * @return SOC_RET_OK or error value
 */
soc_ret uapi_set_svn_permanence(soc_ntpermid_type dest);

/**
 * @brief Get dieid
 * @param dieid_length length of dieid data items returned
 * @param dieid a pointer to the pointer of a buffer of dieid
 * @return error or success
 */
soc_ret uapi_get_dieid(uint16_t *dieid_length, uint8_t **dieid);

/**
 * @brief Get chip type
 * @param chip_type chip type returned
 * @return SOC_RET_OK or success
 */
soc_ret uapi_get_chip_type(soc_chip_type *chip_type);

#endif /* _SOC_IDENTITY_H_ */