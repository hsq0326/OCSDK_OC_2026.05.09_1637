
/**
 * @file um_adc.h
 * @brief ADC (Analog-to-Digital Converter) 模数转换器接口头文件
 * @details 提供ADC通道读取、电池电压检测等功能的API接口
 * @version 1.0
 * @date 2025-07-07
 * @author unionman IOT
 *
 * @note 当前版本特性：
 *       - 支持2个ADC通道(ADC0, ADC1)
 *       - 支持电池电压检测
 *       - 电压值以毫伏(mV)为单位
 *
 * @copyright Copyright (c) 2025
 */

#ifndef __UM_ADC_H__
#define __UM_ADC_H__

#include <stdint.h>
#include <stdbool.h>
#include "um_errno.h"

#define    UM_ADC_MIN_VOLTAGE         (0U)        /*!< 最小电压值(mV) */
#define    UM_ADC_MAX_VOLTAGE         (3300U)     /*!< 最大电压值(mV) */
#define    UM_ADC_RESOLUTION_BITS     (12U)       /*!< ADC分辨率(位) */
#define    UM_ADC_MAX_VALUE           (4095U)     /*!< ADC最大数字值 */
/** @} */

/**
 * @defgroup ADC_ENUMS ADC枚举类型定义
 * @{
 */

/**
 * @brief ADC设备枚举
 * @details 定义系统中可用的ADC通道
 */
typedef enum
{
    UM_ADC_0 = 0,           /*!< ADC通道0 */
    UM_ADC_1,               /*!< ADC通道1 */
    UM_ADC_2,               /*!< ADC通道2 */
    UM_ADC_3,               /*!< ADC通道3*/
    UM_ADC_4,               /*!< ADC通道4*/
    UM_ADC_DEV_NUM          /*!< ADC通道总数 */
} um_adc_dev_e;

/** @} */

/**
 * @defgroup ADC_FUNCTIONS ADC函数接口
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
 * @brief 初始化ADC模块
 * @details 初始化ADC硬件模块，进行必要的校准和配置
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 使用ADC功能前必须先调用此函数
 * @warning 初始化失败时不能使用ADC相关功能
 *
 */
EXTERN int32_t um_adc_init(void);

/**
 * @brief 去初始化ADC模块
 * @details 关闭ADC硬件模块，释放相关资源
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @retval UM_OK                   成功
 *
 * @note 去初始化后需要重新调用um_adc_init才能使用
 *
 */
EXTERN int32_t um_adc_deinit(void);

/**
 * @brief 读取ADC通道电压值
 * @details 读取指定ADC通道的电压值
 *
 * @param[in]  dev     ADC通道号，参见 @ref um_adc_dev_e
 * @param[out] voltage 电压值输出缓冲区(单位:毫伏)，不能为NULL
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 电压值以毫伏(mV)为单位，范围：0-3300mV
 * @warning 使用前必须先调用um_adc_init初始化
 *
 */
EXTERN int32_t um_adc_read(um_adc_dev_e dev, uint32_t *voltage);

/**
 * @brief 读取电池电压
 * @details 读取系统电池的电压值
 *
 * @param[out] voltage 电池电压值输出缓冲区(单位:毫伏)，不能为NULL
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 电压值以毫伏(mV)为单位，常用于电池电量监测
 * @note 电池电压通常范围：2500-4200mV（锂电池）
 * @warning 使用前必须先调用um_adc_init初始化
 *
 */
EXTERN int32_t um_adc_vbat_read(uint32_t *voltage);

/** @} */

#undef EXTERN
#ifdef __cplusplus
}
#endif

#endif /* __UM_ADC_H__ */

/**
 * @}
 */
