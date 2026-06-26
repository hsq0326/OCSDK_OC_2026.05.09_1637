/**
 * @file um_spi_flash.h
 * @brief flash 操作接口
 * @details 提供flash 读写擦等API接口
 * @version 1.0
 * @date 2025-09-09
 * @author unionman IOT
 *
 *
 * @copyright Copyright (c) 2025
 */

#ifndef __UM_SPI_FLASH_H__
#define __UM_SPI_FLASH_H__

#include <stdint.h>
#include <stdbool.h>
#include "um_errno.h"


/**
 * @defgroup 函数接口
 * @{
 */

#ifdef __cplusplus
#define EXTERN extern "C"
extern "C"
{
#else
#define EXTERN extern
#endif

#ifdef CFG_UM_EXTERNAL_SPI_FLASH_ENABLE
/**
 * @brief 读外挂flash id
 * @details 读外挂flash id
 *
 * @param[out]  manu_id    主id
 * @param[out]  device_id  设备id
 *
 * @return 操作结果，参见 @ref um_err_code_e
 */
EXTERN int32_t um_get_external_spiflash_chipinfo(uint8_t *manu_id, uint8_t *device_id);

/**
 * @brief 读外挂flash操作
 * @details 读外挂flash内容
 *
 * @param[in]  addr   操作地址
 * @param[in]  data   读出的内容
 * @param[int] len    读的长度
 *
 * @return 操作结果，参见 @ref um_err_code_e
 */
EXTERN int32_t um_external_spiflash_read(uint32_t addr, uint8_t *data, uint32_t len);

/**
 * @brief 写外挂flash操作
 * @details 写外挂flash内容
 *
 * @param[in]  addr   操作地址
 * @param[in]  data   写入的内容
 * @param[int] len    写入的长度
 *
 * @return 操作结果，参见 @ref um_err_code_e
 */
EXTERN int32_t um_external_spiflash_write(uint32_t addr, uint8_t *data, uint32_t len);

/**
 * @brief 擦除外挂flash操作
 * @details 擦除外挂flash 的内容
 *
 * @param[in] addr 擦除的地址
 * @param[in] len  擦除的长度
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @note 
 */
EXTERN int32_t um_external_spiflash_erase(uint32_t addr, uint32_t len);

/**
 * @brief 读外挂flash id
 * @details 读外挂flash id
 *
 * @param[out]  chipid    芯片id的buf，分配空间必须大于或等于三个字节
 * @param[in]   buf_len  传入buf的长度,大小大于或等于三个字节
 *
 * @return 操作结果，参见 @ref um_err_code_e
 */

int32_t um_get_external_spiflash_chipid(uint8_t *chipid, uint32_t buf_len);

#endif /* CFG_UM_EXTERNAL_SPI_FLASH_ENABLE */
/** @} */

#undef EXTERN
#ifdef __cplusplus
}
#endif

#endif /* __UM_SPI_FLASH_H__ */

/**
 * @}
 */
