/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: KV interface for the stack.
 */
#ifndef _STACK_KV_H_
#define _STACK_KV_H_

#include "soc_types.h"
#include "soc_ret.h"
#include "nv.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif

/** Wrapper around uapi_nv_write() which also logs the request.
 * @param   key - the ID of the NVKey to store
 * @param   kvalue - pointer to the data to store, associated with the key.
 * @param   kvalue_length - size of the data to store.
 * @return  SOC_RET_OK or an error code
 */
soc_ret stack_kv_set(uint16_t key, const uint8_t *kvalue, uint16_t kvalue_length);

soc_ret stack_kv_set_encrypted(uint16_t key, const uint8_t *kvalue, uint16_t kvalue_length);

/** Wrapper around uapi_nv_read() which also logs the request.
 * @param   key - the ID of the NVKey to read
 * @param   kvalue_max_length - maximum number of bytes to read
 * @param   kvalue - pointer to the data to store, associated with the key.
 * @return  SOC_RET_OK or an error code
 */
soc_ret stack_kv_get(uint16_t key, uint16_t kvalue_max_length, uint8_t *kvalue);

/** Wrapper to read bool KV type
 * @param   key - the ID of the NVKey to read
 * @param   default_value - default to return if unable to read KV
 * @return  value from KV or default
 */
bool stack_kv_get_bool(uint16_t key, bool default_value);

/** Wrapper to set bool KV type
 * @param   key - the ID of the NVKey to set
 * @param   value - bool data to store
 * @return  SOC_RET_OK or an error code
 */
soc_ret stack_kv_set_bool(uint16_t key, bool value);

soc_ret stubbed_uapi_nv_read(uint16_t key, uint16_t kvalue_max_length, uint16_t *kvalue_length, uint8_t *kvalue);
soc_ret stubbed_stack_kv_set(uint16_t key, const uint8_t *kvalue, uint16_t kvalue_length);
soc_ret stubbed_stack_kv_get(uint16_t key, uint16_t kvalue_max_length, uint8_t *kvalue);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif
