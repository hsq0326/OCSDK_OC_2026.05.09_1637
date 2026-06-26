/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: KV interface for the stack.
 */
#ifndef SOC_MEM_BACKUP_H_
#define SOC_MEM_BACKUP_H_

#include "stdint.h"
#include "util_sll.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

errcode_t measure_data_trans_to_acore_backup(uint16_t length, util_sll* cell_ptr);

errcode_t measure_data_trans_to_acore_restore(uint16_t length, util_sll* cell_ptr);

void measure_data_trans(stack_message_wrapper_t *wrapper);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif