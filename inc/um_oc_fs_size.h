
/**
 * @file um_oc_fs_size.h
 * @brief 定义文件系统分区大小
 * @details 
 * @version 1.0
 * @date 2025-08-13
 * @author unionman IOT
 *

 * @copyright Copyright (c) 2025
 */

#ifndef __UM_OC_FS_SIZE_H__
#define __UM_OC_FS_SIZE_H__
#include "memory_config_common.h"

#ifdef SUPPORT_APP_PROGRAM_A
#define UM_APP_PROGRAM_A_LENGTH (64 * 1024)
#else
#define UM_APP_PROGRAM_A_LENGTH 0
#endif

#ifdef SUPPORT_APP_PROGRAM_A
#ifdef CFG_JHL_OC_ENABLE
#define JHL_PROGRAM_FLASH_START (APP_PROGRAM_A_START + APP_PROGRAM_A_LENGTH)
#define JHL_PROGRAM_FLASH_LENGTH (32 * 1024)
#endif
#endif

#ifdef SUPPORT_4M_FLASH
#define UM_OC_ACPU_DATA_LFS_SIZE (1220 * 1024)
#else

#ifdef SUPPORT_APP_PROGRAM_A
#define UM_OC_ACPU_DATA_LFS_SIZE (156 * 1024)
#else
#define UM_OC_ACPU_DATA_LFS_SIZE (220 * 1024)
#endif

#endif

#ifdef CFG_UM_EXTERNAL_SPI_FLASH_ENABLE
#ifndef CFG_JHL_OC_ENABLE
#define UM_OC_EXTERNAL_FLASH_LFS_START_ADDR (0)
#define UM_OC_EXTERNAL_FLASH_LFS_SIZE (512 * 1024)
#else
#define UM_OC_EXTERNAL_FLASH_LFS_START_ADDR (0x32000)
#define UM_OC_EXTERNAL_FLASH_LFS_SIZE (1024 * 1024)
#endif
#endif

#endif /* __UM_OC_FS_SIZE_H__ */

/**
 * @}
 */
