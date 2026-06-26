#ifndef __UM_SYS_H__
#define __UM_SYS_H__

#include <stdint.h>
#include <stdbool.h>
#include "um_log.h"

#ifdef __cplusplus
#define EXTERN extern "C"
extern "C"
{
#else
#define EXTERN extern
#endif

#define UM_IMEI_LEN      16 /*!< IMEI存储长度 */
#define UM_SN_LEN        32 /*!< SN存储长度 */
#define UM_VER_LEN       65 /*!< 版本号存储长度 */
#define UM_CGMM_LEN      32 /*!< 设备型号存储长度 */
#define UM_CGMI_LEN      32 /*!< 制造商信息存储长度 */
#define UM_CGMR_LEN      32 /*!< 固件版本存储长度 */

/**
 * @brief 打印日志
 * 
 * @param [in] fmt 日志格式字符串
 * @param [in] ... 可变参数列表
 */ 
void um_uart_printf(const char *fmt, ...);

/**
 * @brief 打印日志
 * 
 * @param [in] fmt 日志格式字符串
 * @param [in] ... 可变参数列表
 */
void um_usb_printf(const char *fmt, ...);

/**
 * @brief 获取模组IMEI
 * 
 * @param [out] imei IMEI，长度16字节
 * @param[in] len 传入的内存长度，单位字节
 * @return 
 *   = 0  - 成功 
 *   < 0  - 失败, 返回值为错误码
 *  
 * @details More details
 */
int32_t um_sys_get_imei(char *imei, uint16_t len); 

/**
 * @brief 设置模组IMEI
 * 
 * @param [in] imei IMEI字符串buf
 * @param [in] imei_len 传入的imei长度，单位字节, 不等于15时报错
 * @return 
 *   = 0  - 成功 
 *   < 0  - 失败, 返回值为错误码
 *  
 * @details More details
 */
int32_t um_sys_set_imei(char *imei, uint16_t imei_len);

/**
 * @brief 获取模组SN
 * 
 * @param [out] sn SN，长度32字节
 * @param[in] len 传入的内存长度，单位字节
 * 
 * @return 
 *   = 0  - 成功 \n
 *   < 0  - 失败, 返回值为错误码
 *  
 * @details More details
 */
int32_t um_sys_get_sn(char *sn, uint16_t len); 

/**
 * @brief 设置模组SN
 * 
 * @param [in] sn SN的16进制格式的字符串，长度32字节 （例如 305031334856303036314e3030303033）
 * @param[in] len 传入的内存长度，单位字节，不等于32时报错
 * 
 * @return 
 *   = 0  - 成功 \n
 *   < 0  - 失败, 返回值为错误码
 *  
 * @details More details
 */
int32_t um_sys_set_sn(char *sn, uint16_t len);

/**
 * @brief 获取设备型号信息
 * @details 获取设备的型号标识信息(AT+CGMM)
 *
 * @param[out] cgmm 设备型号输出缓冲区，不能为NULL，长度至少 UM_CGMM_LEN 字节
 * @param[in] len 传入的内存长度，单位字节
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 返回设备型号字符串
 */
int32_t um_sys_get_cgmm(char *cgmm, uint16_t len);

/**
 * @brief 获取制造商信息
 * @details 获取设备制造商标识信息(AT+CGMI)
 *
 * @param[out] cgmi 制造商信息输出缓冲区，不能为NULL，长度至少 UM_CGMI_LEN 字节
 * @param[in] len 传入的内存长度，单位字节
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 返回制造商信息字符串
 */
int32_t um_sys_get_cgmi(char *cgmi, uint16_t len);

/**
 * @brief 获取SDK版本信息
 * @details 获取当前SDK的版本信息
 *
 * @param[out] ver_buff 版本信息输出缓冲区，不能为NULL
 * @param[in]  len      缓冲区长度
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 建议缓冲区长度至少为 UM_VER_LEN 字节
 */
int32_t um_sys_get_sdk_ver(char *ver_buff, uint16_t len);


/**
 * @brief 重启设备
 *
 */
int32_t um_sys_reboot(void);


/**
 * @brief 获取RF配置版本信息
 *
 * @param [out] version_string RF配置版本信息
 *
 * @return 操作结果，参见 @ref um_err_code_e
 */
int32_t um_get_rfconfig(const char** version_string);

/**
 * @brief 断言
 *
 * @param [in] cond 判断条件，true 正常/false 死机
 *
 */
void um_assert(bool cond);

/**
 * @brief 获取系统时间
 *
 * @return 系统时间，单位ms
 */
uint32_t um_sys_get_timer_count(void);

/**
 * @brief 时间同步回调函数
 *
 * @param [in] time UTC时间的毫秒数
 *
 */
typedef void (*timesync_cb)(uint64_t time);

/**
 * @brief 设置时间同步回调函数
 *
 * @param [in] cb 回调函数
 *
 */
void um_sys_set_timesync_callbcak(timesync_cb cb);

void* um_shr_pd_malloc(size_t size);
void um_shr_pd_free(void *ptr);

#ifdef CFG_JHL_OC_ENABLE
int32_t um_sys_get_hardware_ver(char *ver_buff, uint16_t len);
int32_t um_sys_get_boot_ver(char *ver_buff, uint16_t len);
int32_t um_sys_get_kernel_ver(char *ver_buff, uint16_t len);
int32_t um_sys_get_system_ver(char *ver_buff, uint16_t len);
int32_t um_sys_get_dev_ver(char *ver_buff, uint16_t len);
int32_t um_sys_get_app_ver(char *ver_buff, uint16_t len);
int32_t um_sys_get_param_ver(char *ver_buff, uint16_t len);
#endif

#undef EXTERN
#ifdef __cplusplus
}
#endif


#endif /* __UM_SYS_H__ */

