
/**
 * @file um_oc_version.h
 * @brief 定义AT 指令返回的版本号信息
 * @details 
 * @version 1.0
 * @date 2025-08-13
 * @author unionman IOT
 *

 * @copyright Copyright (c) 2025
 */

#ifndef __UM_OC_VERSION_H__
#define __UM_OC_VERSION_H__

/**
 * @brief 获取软件版本号
 * @details 获取软件版本号
 *
 * @return 软件版本号
 * 
 * @note 当返回值不为空时，该值即 AT+CGMR 的结果，为空时，AT+CGMR 返回的是默认值
 *
 */
char * um_oc_get_software_version(void);

/**
 * @brief 获取硬件版本号
 * @details 获取硬件版本号
 *
 * @return 硬件版本号
 * 
 * @note 当返回值不为空时，该值即 AT+CGMH 的结果，为空时，AT+CGMH 返回的是默认值
 *
 */
char * um_oc_get_hardware_version(void);

/**
 * @brief 获取模组型号
 * @details 获取模组型号
 *
 * @return 模组型号
 * 
 * @note 当返回值不为空时，该值即 AT+CGMM 的结果，为空时，AT+CGMM 返回的是默认值
 *
 */
char * um_oc_get_module_info(void);

/**
 * @brief 获取厂商信息
 * @details 获取厂商信息
 *
 * @return 厂商信息
 * 
 * @note 当返回值不为空时，该值即 AT+CGMI 的结果，为空时，AT+CGMI 返回的是默认值
 *
 */
char * um_oc_get_vendor_info(void);

/**
 * @brief 获取OC APP 的版本号
 * @details 获取OC APP 的版本号
 *
 * @return OC APP 的版本号
 * 
 * @note 当返回值不为空时，该值会修改 AT+UMV 的结果，为空时，AT+UMV 返回的是默认值
 *
 */
char * um_oc_get_app_version_info(void);

#endif /* __UM_OC_VERSION_H__ */

/**
 * @}
 */
