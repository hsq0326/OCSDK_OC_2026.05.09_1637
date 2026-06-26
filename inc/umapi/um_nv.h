/**
 * @file um_nv.h
 * @brief 操作nv 区域的接口
 * @details 操作nv 区域的接口
 * @version 1.0
 * @date 2025-11-27
 * @author unionman IOT
 *
 * @copyright Copyright (c) 2025
 */

#ifndef __UM_NV_H__
#define __UM_NV_H__

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "um_errno.h"

/**
 * @defgroup NV_CONSTANTS NV 常量定义
 * @{
 */
#define UM_NV_OC_CUSTOM_LEN_MAX  (256)    /*!< 单个NV项最大的长度 */

/**
 * @defgroup 定义nv 的id 
 * @{
 */

typedef enum {
    UM_NV_OC_CUSTOM_KEY_ID_0 = 0,
    UM_NV_OC_CUSTOM_KEY_ID_1 = 1,
    UM_NV_OC_CUSTOM_KEY_ID_2 = 2,
    UM_NV_OC_CUSTOM_KEY_ID_3 = 3,
    UM_NV_OC_CUSTOM_KEY_ID_4 = 4,
    UM_NV_OC_CUSTOM_KEY_ID_MAX,          /*!< 无效值 */
} um_nv_oc_custom_key_id_e;

/**
 * @defgroup  nv函数接口
 * @{
 */

#ifdef __cplusplus
#define EXTERN extern "C"
extern "C"
{
#else
#define EXTERN extern
#endif

/**
 *
 * @brief  读取指定NV数据项的值
 * @details 读取指定NV数据项的值
 * @param  [in]  key 要读取的NV项的key ID，用于索引，见 um_nv_oc_custom_key_id_e
 * @param  [in]  kvalue_max_length 允许存储数据的最大长度（以字节为单位）
 * @param  [out] kvalue_length 实际读取到的数据长度
 * @param  [out] kvalue 指向保存读取数据的buffer的指针
 *
 * @return 操作结果 参见 um_err_code_e 
 *
 * @note 返回值是 UM_ERR_CODE_NV_KEY_NOT_FOUND ，证明nv 还没不存在，需要调用 um_nv_write 后才能读到。
 */
EXTERN int32_t um_nv_read(uint16_t key, uint16_t kvalue_max_length, uint16_t *kvalue_length, uint8_t *kvalue);

/**
 * @brief  写入NV数据项
 * @details 写入NV数据项
 * @param  [in]  key 要写入的NV项的key ID，用于索引，见 um_nv_oc_custom_key_id_e
 * @param  [in]  kvalue 指向要写入的NV项的值的指针
 * @param  [in]  kvalue_length 写入数据的长度（以字节为单位）
 *
 * @return 操作结果 参见 um_err_code_e 
 *
 * @note 不能频繁写，建议write 之前先判断内容是否有变化，如无变化，不要调用该接口。
 *       nv 是不定长nv ,写nv 的长度可变，每一次写了多长，um_nv_read 能读到的就有多长。
 */
EXTERN int32_t um_nv_write(uint16_t key, const uint8_t *kvalue, uint16_t kvalue_length);

/**
 * @brief  删除NV数据项
 * @details 删除NV数据项
 * @param  [in]  key 要删掉的NV项的key ID，用于索引，见 um_nv_oc_custom_key_id_e
 *
 * @return 操作结果 参见 um_err_code_e 
 *
 * @note 
 */
EXTERN int32_t um_nv_delete_key(uint16_t key);

/** @} */

#undef EXTERN
#ifdef __cplusplus
}
#endif

#endif /* __UM_NV_H__ */

/**
 * @}
 */
