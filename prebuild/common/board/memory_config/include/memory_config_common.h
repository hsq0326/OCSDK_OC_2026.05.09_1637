/*
 * Copyright (c) @CompanyNameMagicTag 2021-2021. All rights reserved.
 * Description:  Default memory configurations
 * Author: @CompanyNameTag
 * Create:  2021-06-16
 */

#ifndef MEMORY_CONFIG_COMMON_H
#define MEMORY_CONFIG_COMMON_H

#include "product.h"
#include "chip_definitions.h"
#include "chip_core_definition.h"
#ifdef CFG_UM_OC_ENABLE
#include "um_oc_fs_size.h"
#endif

/**
 * @defgroup connectivity_config_memory MEMORY
 * @ingroup  connectivity_config
 * @{
 */
/* Standard lengths */
#define APP_VECTORS_LENGTH    360
#define VERSION_LENGTH        88
#define CHANGE_ID_LENGTH      16

#ifdef MASTER_LOAD_SLAVE
#define BUILD_INFO_LENGRH    408
#else
#define BUILD_INFO_LENGRH    0
#endif

#define FILL_4_BYTE           4

/*
 * ********************* ROM ALLOCATION ***********************
 *
 * ROM image built into the chip.
 */

#define ACORE_ROM_LENGTH 0x24000
/* 64K BOOTROM */
#define BOOTROM_START  0x100000
#define BOOTROM_LENGTH 0xE000
/* APP ROM */
#define APP_ROM_START   (BOOTROM_START + BOOTROM_LENGTH)
#define APP_ROM_LENGTH  (ACORE_ROM_LENGTH - BOOTROM_LENGTH)
/* 128K SHAREROM */
#define SHARE_ROM_START  0x140000
#define SHARE_ROM_LENGTH 0x20000

/************************ um add  ************************/
#ifdef SUPPORT_APP_PROGRAM_A
#define APP_DTCM_A_LENGTH (16 * 1024)
#else
#define APP_DTCM_A_LENGTH 0
#endif


#ifdef SUPPORT_APP_PROGRAM_A
#ifndef CFG_UM_OC_ENABLE
#define APP_PROGRAM_A_LENGTH (64 * 1024)
#else
#define APP_PROGRAM_A_LENGTH UM_APP_PROGRAM_A_LENGTH
#endif
#else
#define APP_PROGRAM_A_LENGTH 0
#endif
/************************ um add end************************/

/*
 * ********************* RAM ALLOCATION ***********************
 *
 * RAM image built into the chip.
 * 兼用现有软件使用，将用户RETENTION空间划分到DTCM与ITCM中
 */
/* APP SRAM config for PMP */
#define APP_SRAM_ORIGIN         0x200000
#define APP_SRAM_LENGTH         0xC0000
#define APP_SRAM_PMP_CFG_LENGTH 0x80000
#define APP_DTCM_ROM_ORIGIN     APP_SRAM_ORIGIN
#define APP_DTCM_ROM_LENGTH     0x2010
/* APP ITCM config (RAM TEXT config) */
#define APP_ITCM_ORIGIN         0x202010
#define APP_ITCM_LENGTH         0x7FF0
#define APP_ITCM_END            (APP_ITCM_ORIGIN + APP_ITCM_LENGTH) // 0x20A000
/* APP DTCM config */
#define APP_DTCM_ORIGIN         APP_ITCM_END
#define APP_DTCM_END            0x260000    // default:0x220000 optional:0x230000 0x240000 0x250000 0x260000
#define APP_DTCM_LENGTH         (APP_DTCM_END - APP_DTCM_ORIGIN- APP_DTCM_A_LENGTH) //um modify
/* APP CUSTOM DTCM config */
#define APP_CUSTOM_DTCM_ORIGIN  APP_DTCM_END  // 0x220000
#define APP_CUSTOM_DTCM_END     0x260000
#define APP_CUSTOM_DTCM_LENGTH  (APP_CUSTOM_DTCM_END - APP_CUSTOM_DTCM_ORIGIN)  // 0x40000

/*********************************ATTENTION  HW_MEM******************************************************/
/* APP HW RAM config */
#define APP_HW_RAM_START        APP_CUSTOM_DTCM_END        // 0x260000
#define APP_HW_RAM_LENGTH       0x1B000
#define APP_HW_RAM_END          (APP_HW_RAM_START + APP_HW_RAM_LENGTH) // 0x27B000
/* LOG Region */
/* All logs in both cores stored in one region */
#define REGION_CTRL_LOGGING_LENGTH  sizeof(log_memory_region_control_t)
#define PROT_LOGGING_LENGTH     0x0
#define APP_LOGGING_LENGTH      0x5000  /* Actual available: APP_LOGGING_LENGTH - REGION_CTRL_LOGGING_LENGTH */
#define BT_LOGGING_LENGTH       PROT_LOGGING_LENGTH // 0x0

#define LOGGING_REGION_START    APP_HW_RAM_END      // 0x27A000
#define LOGGING_REGION_LENGTH   (APP_LOGGING_LENGTH + BT_LOGGING_LENGTH) // 0x6000
#define LOGGING_REGION_END      (LOGGING_REGION_START + LOGGING_REGION_LENGTH) // 0x280000

/* APP SHARE RAM BSS config */
#define APP_SHARE_RAM_BSS_START     LOGGING_REGION_END  // 0x280000
#define APP_SHARE_RAM_BSS_LENGTH    0x1000
#define APP_SHARE_RAM_BSS_END       (APP_SHARE_RAM_BSS_START + APP_SHARE_RAM_BSS_LENGTH) // 0x281000

/* PROT SRAM config for PMP */
#define PROT_SRAM_START         APP_SHARE_RAM_BSS_END   // 0x281000
#define PROT_SRAM_LENGTH        0xAF000

/* PROT SHARE RAM config */
#define PROT_SHARE_RAM_BSS_START    PROT_SRAM_START     // 0x281000
#define PROT_SHARE_RAM_BSS_LENGTH   0x2000
#define PROT_SHARE_RAM_BSS_END      (PROT_SHARE_RAM_BSS_START + PROT_SHARE_RAM_BSS_LENGTH) // 0x283000

/* SHARE RAM HEAP config */
#define SHARE_RAM_HEAP_START         PROT_SHARE_RAM_BSS_END  // 0x283000
#define SHARE_RAM_HEAP_LENGTH        0x3D000
#define SHARE_RAM_HEAP_END           (SHARE_RAM_HEAP_START + SHARE_RAM_HEAP_LENGTH) // 0x2C0000

/*
 * ********************* FLASH ALLOCATION *********************
 * Flash is shared between the cores, and also handles a limited number of
 * non-volatile storage areas.
 *
 * Flash is split into 2 main areas
 * IMAGE Area
 *  This contains, in order from the bottom of Flash:
 *      flashtboot_Image - starts in the page after the SSB.
 *      CCORE_Image      - starts in the page after the BT_Image
 *      APP_Image        - starts in the page after the DSP_Image
 *      System On-demand region - dynamically allocated flash for FOTA etc
 * NV Area
 *  Ends at the last page of flash, is configurable in size above a minimum allocation.
 *  NV Area, of 11 pages, is allocated, from the lowest address:
 *      5 pages of general use (pages are not fixed and self-identifying)5
 *      1 Page for Asset Store defragmentation
 *      5 pages for backup Store
 */
#define FLASH_START                 0x400000
#if defined(BUILD_LOADBOOT) || defined(BUILD_FLASHBOOT)
#define FLASH_LENGTH                0x400000
#else
#ifdef SUPPORT_4M_FLASH
#define FLASH_LENGTH                0x400000
#else
#define FLASH_LENGTH                0x200000
#endif
#endif
#define FLASH_MAX_END               (FLASH_START + FLASH_LENGTH)
#define FLASH_PAGE_SIZE             4096
#define FLASH_PAGES                 (FLASH_LENGTH / FLASH_PAGE_SIZE)

#define SFC_FLASH_START             FLASH_START
#define SFC_FLASH_LEN               FLASH_LENGTH
#define SFC_FLASH_MAX_END           (SFC_FLASH_START + SFC_FLASH_LEN)

#define PROGRAM_STARTUP_LENGTH      0x600
/* Param Region */
#define PARTITION_REGION_START      (SFC_FLASH_START)
#define PARTITION_REGION_LENGTH     FLASH_PAGE_SIZE

/* Flashboot Region */
#define FLASHBOOT_REGION_START      (PARTITION_REGION_START + PARTITION_REGION_LENGTH)
#define FLASHBOOTA_REGION_LENGTH    0x18000
#define FLASHBOOTB_REGION_LENGTH    0x18000
#define CODE_INFO_OFFSET            0x300
#define BUILD_VERSION_OFFSET        0x500

/* Prot Region */
#define PROT_PROGRAM_FULL_LENGTH    0x50000
#define PROT_PROGRAM_ORIGIN         (FLASHBOOT_REGION_START + FLASHBOOTA_REGION_LENGTH + \
                                     FLASHBOOTB_REGION_LENGTH + CODE_INFO_OFFSET)
#define PROT_PROGRAM_LENGTH         (PROT_PROGRAM_FULL_LENGTH - CODE_INFO_OFFSET)

/* RF Region */
#define RF_PROGRAM_LENGTH           0x8000

#ifndef CFG_UM_OC_ENABLE
#ifdef SUPPORT_4M_FLASH
#define ACPU_DATA_MAX_SIZE        (1220 * 1024) /* The value must be a multiple of 1M. */
#define ACPU_DATA_LFS_SIZE        (1220 * 1024)
#define ACPU_DATA_FLASH_SIZE      (ACPU_DATA_MAX_SIZE - ACPU_DATA_LFS_SIZE)
#else
#ifdef CFG_SHANKE_ENABLE
#define ACPU_DATA_MAX_SIZE        (80 * 1024)  /* The value must be a multiple of 4K. */
#define ACPU_DATA_LFS_SIZE        (80 * 1024)
#define ACPU_DATA_FLASH_SIZE      (ACPU_DATA_MAX_SIZE - ACPU_DATA_LFS_SIZE)
#elif (defined CFG_YUNDU_ENABLE)
#define ACPU_DATA_MAX_SIZE        (300 * 1024)  /* The value must be a multiple of 4K. */
#define ACPU_DATA_LFS_SIZE        (300 * 1024)
#define ACPU_DATA_FLASH_SIZE      (ACPU_DATA_MAX_SIZE - ACPU_DATA_LFS_SIZE)
#elif (defined CFG_RUKU_ENABLE)
#define ACPU_DATA_MAX_SIZE        (60 * 1024)  /* The value must be a multiple of 4K. */
#define ACPU_DATA_LFS_SIZE        (60 * 1024)
#define ACPU_DATA_FLASH_SIZE      (ACPU_DATA_MAX_SIZE - ACPU_DATA_LFS_SIZE)
#else
#define ACPU_DATA_MAX_SIZE        (180 * 1024)  /* The value must be a multiple of 4K. */
#define ACPU_DATA_LFS_SIZE        (180 * 1024)
#define ACPU_DATA_FLASH_SIZE      (ACPU_DATA_MAX_SIZE - ACPU_DATA_LFS_SIZE)
#endif
#endif
#else
#define UM_OC_ACPU_DATA_MAX_SIZE  (UM_OC_ACPU_DATA_LFS_SIZE)
#define ACPU_DATA_MAX_SIZE        (um_get_oc_fs_size())
#define ACPU_DATA_LFS_SIZE        (ACPU_DATA_MAX_SIZE)
#define ACPU_DATA_FLASH_SIZE      (0)
#endif
#ifdef CFG_UM_EXTERNAL_SPI_FLASH_ENABLE
#ifndef CFG_UM_OC_ENABLE
#define ACPU_DATA_LFS_SIZE2       (512*1024)
#else
#define ACPU_DATA_LFS_SIZE2       (um_get_oc_external_flash_fs_size())
#endif
#endif


/* APP Region */
#ifdef SUPPORT_4M_FLASH
#define APP_PROGRAM_FULL_LENGTH     0x362000
#else
#define APP_PROGRAM_FULL_LENGTH     0x162000
#endif
#define APP_PROGRAM_ORIGIN          (PROT_PROGRAM_ORIGIN + PROT_PROGRAM_LENGTH + \
                                     RF_PROGRAM_LENGTH + CODE_INFO_OFFSET)
#ifndef CFG_UM_OC_ENABLE
#define APP_PROGRAM_LENGTH          (APP_PROGRAM_FULL_LENGTH - CODE_INFO_OFFSET - ACPU_DATA_MAX_SIZE - APP_PROGRAM_A_LENGTH)
#else
#define APP_PROGRAM_LENGTH          (APP_PROGRAM_FULL_LENGTH - CODE_INFO_OFFSET - UM_OC_ACPU_DATA_MAX_SIZE - APP_PROGRAM_A_LENGTH)
#endif

/************************ um add  ************************/
#ifdef SUPPORT_APP_PROGRAM_A
#define APP_PROGRAM_A_START (APP_PROGRAM_ORIGIN + APP_PROGRAM_LENGTH)
#define APP_DTCM_A_START APP_DTCM_ORIGIN + APP_DTCM_LENGTH
#endif
/************************ um add  end************************/

#define NV_PAGES                    6
#define NV_BACKUP_PAGES             5
/* KV BACK Region Defines */
#define NV_BACKUP_STATR_ADDR        (SFC_FLASH_START + SFC_FLASH_LEN - NV_BACKUP_PAGES * FLASH_PAGE_SIZE)
#define NV_BACKUP_LENGTH            (NV_BACKUP_PAGES * FLASH_PAGE_SIZE)
/* KV Region Defines */
#define NV_STATR_ADDR               (NV_BACKUP_STATR_ADDR - NV_PAGES * FLASH_PAGE_SIZE)
#define NV_LENGTH                   (NV_PAGES * FLASH_PAGE_SIZE)

/*
 * ********************* RAM ALLOCATION *********************
 *
 * Three main RAM areas, the 'PROT' RAM, the 'APP' RAM, and 'share' RAM.
 *      'APP' RAM include 'ITCM' for code, 'DTCM' for DATA and 'HW RAM' for DATA.
 * As the name implies, every core can access it's RAM and they all allowed to access 'share' RAM
 *
 * The 'shared' RAM is used by all cores, this area visible to them all
 * to exchange larger amounts of data.
 *
 * SHARED RAM               IPC mail box
 *                          LOG Area
 */
/* ----------------------------------------------------------------------------------------------------------------- */
/* ----------------------------------------------------------------------------------------------------------------- */
/* APP RAM defines
 * APP has base 512K ITCM (Instruction TCM) for code
 *              256K DTCM (Data TCM) for DATA.
 * APP ITCM                 VECTORS TABLE
 *                          RAM TEXT
 *
 * APP DTCM                 STACK
 *                          RAM
 */

/* 384 bytes for App core patch region */
#define PATCH_REGION_LENGTH         0x120

/* 640 bytes for App core preserve region */
#define PRESERVED_REGION_LENGTH     0x2E0

#define APP_PRESERVED_REGION_ORIGIN (APP_DTCM_ORIGIN + PATCH_REGION_LENGTH)
#define APP_PRESERVED_REGION_LENGTH PRESERVED_REGION_LENGTH

/* System config region. */
#define SYSTEM_CFG_REGION_START     (APP_PRESERVED_REGION_ORIGIN + APP_PRESERVED_REGION_LENGTH)
#define SYSTEM_CFG_REGION_LENGTH    0x40

#if !defined(BUILD_APPLICATION_CORE) && defined (SUPPORT_DBG_UART_EXPORT_SYSERR_MEM)
#define SYS_EXCP_STACK_LEN      0x400
#define SYS_NMI_STACK_LEN       0x400
#else
/* stack for exception 2k */
#define SYS_EXCP_STACK_LEN      0x800

/* stack for nmi 2k */
#define SYS_NMI_STACK_LEN       0x800
#endif
/**
 * @}
 */
#endif
