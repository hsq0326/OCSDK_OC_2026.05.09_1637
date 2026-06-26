/**
 * Copyright (c) @CompanyNameMagicTag 2023-2023. All rights reserved.
 *
 * Description: Provides little file system info
 * Author: @CompanyNameTag
 * History:
 * 2023-03-30, Create file.
 */

#ifndef LITTLEFS_INFO_H
#define LITTLEFS_INFO_H
#include <string.h>
#define LITTLE_FS_MOUNT_NAME              "/littlefs_root"
#define LITTLE_FS_MOUNT_NAME2              "/littlefs_root2"

#ifdef CFG_FILE_API_ENABLE
#define LITTLE_FS_PATHNAME_MAX_LEN        (255+strlen(LITTLE_FS_MOUNT_NAME)+2)
#else
#define LITTLE_FS_PATHNAME_MAX_LEN        128
#endif

#endif
