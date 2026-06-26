/*
 * Copyright (c) CompanyNameMagicTag 2024-2024. All rights reserved.
 * Description:
 * Author:
 * Create: 2024-10-23
 */
#ifndef _SOC_DMA_H_
#define _SOC_DMA_H_
#include "errcode.h"

void dma_semaphore_init(void);
void dma_semaphore_deinit(void);
errcode_t dma_memory_copy(uint8_t *dest, size_t destMax, const uint8_t *src, size_t count);
#endif