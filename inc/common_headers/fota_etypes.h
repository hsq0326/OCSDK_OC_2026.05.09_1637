/*
 * Copyright (c) CompanyNameMagicTag 2025-2026. All rights reserved.
 * Copyright (c) CompanyNameMagicTag
 * Description: FOTA related types and definitions
 */

#ifndef _EXTERNAL_ETYPES_SHARED_FLASH_FOTA_ETYPES_H
#define _EXTERNAL_ETYPES_SHARED_FLASH_FOTA_ETYPES_H

#include <stdint.h>

#ifdef CFG_FOTA_CM_ENABLE
#define FOTA_TRACE_UPDATE_SUCCESS       "+MFWUPGRADE: 2"
#define FOTA_TRACE_UPDATE_FAIL          "+MFWUPGRADE: 3"
#endif

#define FOTA_TRACE_START                "+QIND: \"FOTA\",\"START\"\r\n"
#define MYFOTA_TRACE_START              "+FOTAIND: \"FOTA\",\"START\"\r\n"

#define ML307_FOTA_TRACE_UPDATING_PRE         "+MFWUPGRADE: 1,"
#define FOTA_TRACE_UPDATING_PRE         "+QIND: \"FOTA\",\"UPDATING\","
#define MYFOTA_TRACE_UPDATING_PRE         "+FOTAIND: \"FOTA\",\"UPDATING\","
#define FOTA_TRACE_UPDATING_SUF         "\0"
#define FOTA_TRACE_END                  "+QIND: \"FOTA\",\"END\","
#define MYFOTA_TRACE_END                  "+FOTAIND: \"FOTA\",\"END\","

#define FOTA_SECTION_UPG_FILE_NAME      0x80
#define FOTA_SECTION_HDR_RESERVED       4
#define FOTA_SECTION_KEY_AREAS_LEN      0x4C0
#define FOTA_LFS_INFO_NAME_MAX          128
#define FOTA_LFS_INFO_OFFSET            (0x600)
#define FOTA_TRACE_LEN                  0x80
#define FOTA_TRACE_END_LEN              0x90
#define FOTA_TRACE_INFO_OFFSET          (0x800)
#define FOTA_TRACE_ENTRIES_NUM          10
#define FOTA_TRACE_REPORT_DEFAULT       0x5A5A

#define FOTA_HEADER_IDENTIFIER          0xF01AF01A
#define FOTA_HEADER_VERSION             0x00000000
#define FOTA_HEADER_NO_REQUEST          0xFFFFFFFF
#define FOTA_HEADER_REQUESTED           0xF01AA5A5
#define FOTA_HEADER_UPG_LFS_TYPE        0x464C4653
#define FOTA_HEADER_UPG_ADDR_TYPE       0x46414452
#define FOTA_START_ADDR                 0x1BD000

/*
 * Used for the sebl_tasks and semain_tasks fields
 */
#define FOTA_HEADER_BITS_PER_TASK       2
#define FOTA_HEADER_TASK_MASK           0b11ul
#define FOTA_HEADER_TASK_NOT_STARTED    0b11ul
#define FOTA_HEADER_TASK_STARTED        0b10ul
#define FOTA_HEADER_TASK_FINISHED       0b00ul
#define FOTA_HEADER_TASK_NOTHING_STARTED 0xFFFFFFFF
#define FOTA_PKG_HDR_MAGIC_LEN             8
#define SOC_ERR_FOTA_NOT_COMPLETED 0xFFFFFFFF

typedef enum {
    SOC_UPDATE_STAGE_UPGRADE_INIT  = 0,
    SOC_UPDATE_STAGE_UPGRADE_SUCC  = 1,
    SOC_UPDATE_STAGE_VALIDATE_FAIL = 5,
    SOC_UPDATE_STAGE_UPGRADE_FAIL  = 8,
    SOC_UPDATE_STAGE_MAX
} soc_update_stage;

typedef struct {
    uint32_t id;
    uint32_t struct_ver;
    uint32_t process_req;
    uint32_t result_code;
    uint32_t sebl_tasks;
    uint32_t semain_tasks;
    uint8_t  key_areas[FOTA_SECTION_KEY_AREAS_LEN];
    uint32_t kv_tasks_result;
    uint32_t upg_type;
    uint8_t  upg_file_name[FOTA_SECTION_UPG_FILE_NAME];
} fota_section_header;

typedef struct {
    uint32_t start_addr;
    uint32_t partition_length;
    char mount_name[FOTA_LFS_INFO_NAME_MAX];
} fota_lfs_info;

typedef struct {
    uint16_t report;
    uint16_t entries_num;
    char fota_trace_start[FOTA_TRACE_LEN];
    char fota_trace_updating_pre[FOTA_TRACE_LEN];
    char fota_trace_updating_suf[FOTA_TRACE_LEN];
} fota_trace_info;

/*
 * Header structure of the FOTA patch
 */
typedef struct {
    uint8_t   magic[FOTA_PKG_HDR_MAGIC_LEN];
    uint32_t  version;
    uint32_t  pkg_len;
    uint32_t  sig_offset;
    uint32_t  sig_length;
    uint32_t  hw_id;
    uint32_t  msid;
    uint32_t  msid_mask;
    uint32_t  num_fota_tasks;
    uint32_t  task_offsets[];  /* Actual number of entries stored in num_fota_tasks */

    /* Task data would follow this point.  Use the offsets above to find it */
} fota_pkg_hdr;

#endif /* _EXTERNAL_ETYPES_SHARED_FLASH_FOTA_ETYPES_H */
