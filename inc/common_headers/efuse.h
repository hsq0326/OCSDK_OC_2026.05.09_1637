/**
 * Copyright (c) @CompanyNameMagicTag 2022-2022. All rights reserved. \n
 *
 * Description: Provides efuse driver \n
 * Author: @CompanyNameTag \n
 * History: \n
 * 2022-07-26, Create file. \n
 */
#ifndef EFUSE_H
#define EFUSE_H

#include <stdint.h>
#include "errcode.h"
#include "hal_efuse.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif /* __cplusplus */
#endif /* __cplusplus */

#define EFUSE_WRITE_PROTECT_FLAG            0x5A5A5A5A
/**
 * @defgroup drivers_driver_efuse eFuse
 * @ingroup  drivers_driver
 * @{
 */

/**
 * @if Eng
 * @brief  Initialize the eFuse.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t.
 * @else
 * @brief  初始化eFuse。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_efuse_init(void);

/**
 * @if Eng
 * @brief  Deinitialize the eFuse.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t.
 * @else
 * @brief  去初始化eFuse。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_efuse_deinit(void);

#ifdef EFUSE_BIT_OPERATION
/**
 * @if Eng
 * @brief  Reads a bit from the eFuse.
 * @param  [out] value The value of the bit read.
 * @param  [in] byte_number The source OTP bit byte_number of the bit to be read.
 * @param  [in] bit_pos Position of the bit.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t.
 * @else
 * @brief  从eFuse中读取一位。
 * @param  [out] value 读取的位值。
 * @param  [in] byte_number 要读取位的源eFuse位地址。
 * @param  [in] bit_pos 位的位置。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_efuse_read_bit(uint8_t *value, uint32_t byte_number, uint8_t bit_pos);
#endif

/**
 * @if Eng
 * @brief  Reads multiple bytes from the eFuse into the provided buffer.
 * @param  [out] buffer The buffer to save the read data.
 * @param  [in] byte_number The source eFuse bit byte_number of the bit to be read.
 * @param  [in] length The length of the data, in bytes.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t.
 * @else
 * @brief  从eFuse中读取多个字节，进入提供的缓冲区。
 * @param  [out] buffer 保存读取数据的缓冲区。
 * @param  [in] byte_number 要读取的数据的初始源eFuse字节地址。
 * @param  [in] length 数据的长度，以字节为单位。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_efuse_read_buffer(uint8_t *buffer, uint32_t byte_number, uint16_t length);

#ifdef EFUSE_BIT_OPERATION
/**
 * @if Eng
 * @brief  Writes a bit to the eFuse.
 * @param  [in] byte_number The destination OTP bit byte_number of the bit to be written.
 * @param  [in] bit_pos A non-zero value indicates the bit will be set,
           a zero value indicates a write should not actually occur.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t.
 * @else
 * @brief  向eFuse写入一位。
 * @param  [in] byte_number 要写入位的目标OTP位地址。
 * @param  [in] bit_pos 非零值表示将设置该位。零值表示不应实际发生写入。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_efuse_write_bit(uint32_t byte_number, uint8_t bit_pos);

/**
 * @if Eng
 * @brief  Writes a bit to the eFuse when the protection flag is correct.
 * @param  [in] byte_number The destination OTP bit byte_number of the bit to be written.
 * @param  [in] bit_pos A non-zero value indicates the bit will be set,
           a zero value indicates a write should not actually occur.
 * @param  [in] flag protection flag.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t.
 * @else
 * @brief  在保护标志正确的情况下向eFuse写入一位。
 * @param  [in] byte_number 要写入位的目标OTP位地址。
 * @param  [in] bit_pos 非零值表示将设置该位。零值表示不应实际发生写入。
 * @param  [in] flag 保护标志。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_efuse_write_bit_with_flag(uint32_t byte_number, uint8_t bit_pos, uint32_t flag);
#endif

/**
 * @if Eng
 * @brief  Writes multiple bytes to the eFuse from the provided buffer.
 * @param  [in] byte_number The initial destination eFuse byte byte_number of the data to be written.
 * @param  [in] buffer A buffer containing the data to write.
 * @param  [in] length The length of the data, in bytes.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t.
 * @else
 * @brief  从提供的缓冲区向eFuse写入多个字节。
 * @param  [in] byte_number 要写入数据的初始目的eFuse字节地址。
 * @param  [in] buffer 包含要写入的数据的缓冲区。
 * @param  [in] length 数据的长度，以字节为单位。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_efuse_write_buffer(uint32_t byte_number, const uint8_t *buffer, uint16_t length);

/**
 * @if Eng
 * @brief  Writes multiple bytes to the eFuse from the provided buffer when the protection flag is correct.
 * @param  [in] byte_number The initial destination eFuse byte byte_number of the data to be written.
 * @param  [in] buffer A buffer containing the data to write.
 * @param  [in] length The length of the data, in bytes.
 * @param  [in] flag protection flag.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t.
 * @else
 * @brief  在保护标志正确的情况下从提供的缓冲区向eFuse写入多个字节。
 * @param  [in] byte_number 要写入数据的初始目的eFuse字节地址。
 * @param  [in] buffer 包含要写入的数据的缓冲区。
 * @param  [in] length 数据的长度，以字节为单位。
 * @param  [in] flag 保护标志。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_efuse_write_buffer_with_flag(uint32_t byte_number, const uint8_t *buffer,
                                            uint16_t length, uint32_t flag);

#if defined(CONFIG_EFUSE_USING_V152)
/**
 * @brief Register the handle for reading efuse from RAM.
 */
errcode_t uapi_efuse_register_read_ram_handle(hal_efuse_read_byte_t handle);

/**
 * @brief Unregister the handle for reading efuse from RAM.
 */
errcode_t uapi_efuse_unregister_read_ram_handle(void);

/**
 * @if Eng
 * @brief  Reads a byte masked with bit shift from the eFuse.
 * @param  [out] value The value of the byte read.
 * @param  [in] byte_number The source eFuse byte_number of the byte to be read.
 * @param  [in] mask The mask.
 * @param  [in] shift The value to be shifted.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t.
 * @else
 * @brief  从eFuse中读取1个取移位掩码后的字节。
 * @param  [out] value 读取的eFuse字节的值。
 * @param  [in] byte_number 要读取的数据的初始源eFuse字节地址。
 * @param  [in] mask 掩码。
 * @param  [in] shift 移位值。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_efuse_read_byte_masked(uint8_t *value, uint32_t byte_number, uint8_t mask, int8_t shift);

/**
 * @if Eng
 * @brief  Read redundancy information of the EFUSE.
 * @param  [out] repair_info Redundancy information value.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t.
 * @else
 * @brief  读取EFUSE的冗余信息。
 * @param  [out] repair_info 冗余信息值。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_efuse_read_repair_info(uint64_t *repair_info);

/**
 * @if Eng
 * @brief  Reads multiple bytes from the eFuse IP directily into the provided buffer,
           which will lost redundancy information automatically.
 * @param  [out] buffer The buffer to save the read data.
 * @param  [in] byte_number The source eFuse bit byte_number of the bit to be read.
 * @param  [in] length The length of the data, in bytes.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t.
 * @else
 * @brief  直接从eFuse IP中读取多个字节，进入提供的缓冲区，这同时会导致冗余信息自动丢失。
 * @param  [out] buffer 保存读取数据的缓冲区。
 * @param  [in] byte_number 要读取的数据的初始源eFuse字节地址。
 * @param  [in] length 数据的长度，以字节为单位。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_efuse_read_raw_buffer(uint8_t *buffer, uint32_t byte_number, uint16_t length);

/**
 * @if Eng
 * @brief  Redundancy write a bit to the EFUSE.
 * @param  [in] byte_number The byte address of the bit to be repaired.
 * @param  [in] bit_pos The offset of the bit in its byte to be repaired.
 * @param  [in] write_val The write value of the bit to be repaired.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t
 * @else
 * @brief  冗余烧写efuse bit。
 * @param [in] byte_number 需要被修复的bit的字节偏移地址。
 * @param [in] bit_pos 需要被修复的bit在所在字节的位偏移。
 * @param [in] write_val 用来修复替换该bit的的写入值。
 * @retval ERRCODE_SUCC 成功
 * @retval Other        失败，参考 @ref errcode_t
 * @endif
 */
errcode_t uapi_efuse_rund_write_bit(uint32_t byte_number, uint8_t bit_pos, uint8_t write_val);

/**
 * @if Eng
 * @brief  Disable a RF to forbidden its repair function irreversibly.
 * @param  [in] rf_idx The index of the RF to be disabled.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t
 * @else
 * @brief  永久去使能一个RF以禁用其冗余修复功能。
 * @param  [in] rf_idx 待禁用的RF的序号。
 * @retval ERRCODE_SUCC 成功
 * @retval Other        失败，参考 @ref errcode_t
 * @endif
 */
errcode_t uapi_efuse_disable_repair(uint8_t rf_idx);

/**
 * @if Eng
 * @brief  Reboot repaired efuse data.
 * @else
 * @brief  Reboot修复后的efuse数据。
 * @endif
 */
errcode_t uapi_efuse_reboot(void);
#endif

/**
 * @if Eng
 * @brief  Calculate efuse zero-counting CRC for a block.
 * @param  [in] buffer A buffer containing the data to write.
 * @param  [in] length The length of the Chip-ID, in bytes.
 * @param  [in] crc Buffer for storing CRC values.
 * @retval ERRCODE_SUCC Success.
 * @retval Other        Failure. For details, see @ref errcode_t.
 * @else
 * @brief  计算efuse零计数CRC。
 * @param  [in] buffer 保存读取数据的缓冲区。
 * @param  [in] length 数据长度，以字节为单位。
 * @param  [in] crc 保存CRC值的缓冲区
 * @retval ERRCODE_SUCC 成功。
 * @retval Other        失败，参考 @ref errcode_t 。
 * @endif
 */
errcode_t uapi_efuse_calc_crc(const uint8_t *buffer, uint8_t length, uint8_t *crc);
/**
 * @}
 */

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif

