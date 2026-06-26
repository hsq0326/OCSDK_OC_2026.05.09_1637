/**
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author: @CompanyNameTag
 * History:
 * 2023-05-06, Create file.
 */

#ifndef CHIP_CORE_DEFINITION_H
#define CHIP_CORE_DEFINITION_H

#include "chip_definitions.h"
#ifdef BUILD_PROTOCOL_CORE
#define CORES PROTOCOL
#define CORE PROTOCOL
#else
#define APPLICATION 2
#define CORES APPLICATION
#define CORE APPS
#endif

#define ARCH RISCV70
#endif
