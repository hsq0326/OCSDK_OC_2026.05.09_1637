#ifndef __UM_SMS_H__
#define __UM_SMS_H__

#include <stdint.h>
#include "um_log.h"

#define UM_SMS_DEBUG(fmt, args...) do { UM_LOG_DEBUG("[um_sms] "fmt, ##args); UM_LOG_DEBUG("\r\n");} while(0)

typedef enum {
    UM_SMS_SUPPORT_DISABLE = 0,     /*!< 不支持短信 */
    UM_SMS_SUPPORT_ENABLE = 1       /*!< 支持短信 */
}um_sms_support_mode_e;

/**
 * 
 * 
 * @brief 短信通知回调函数
 * @param[in] data 短信数据
 * @param[in] data_len 短信数据长度
 * 
 */
typedef void (*sms_notify)(uint8_t* data, int32_t data_len);

/**
 * @brief 字节数组转十六进制字符串
 * @details 字节数组转十六进制字符串
 *
 * @param[in] byte_array 字节数组
 * @param[in] byte_len 字节数组长度
 *
 * @return 返回十六进制字符串
 */
char* um_sms_bytes_to_hex_string(const uint8_t *byte_array, int byte_len);
/**
 * @brief 注册短信接收通知回调
 * @details 注册回调函数以接收短信通知
 *
 * @param[in] notify 回调函数指针，可以为NULL表示取消注册
 *
 * @note 只能注册一个回调函数，新的注册会覆盖旧的
 * @note 传入NULL可以取消回调注册
 *
 */
void um_sms_register_notify(sms_notify notify);

/**
 * @brief 获取短信中心号码
 * @details 获取短信中心号码
 *
 * @param[in] sca_num 短信中心号码
 *
 * @return 返回短信中心号码
 */ 
int32_t um_sms_get_sca_num(char *sca_num);

/**
 * @brief 设置短信中心号码
 * @details 设置短信中心号码
 *
 * @param[in] sca_num 短信中心号码
 *
 * @return 返回设置结果
 */
int32_t um_sms_set_sca_num(char *sca_num);

/**
 * @brief 编码短信
 * @details 支持中英文混合编码
 *
 * @param[in] num 接收方号码
 * @param[in] msg 短信内容
 * @param[out] pdu 编码后的短信
 * @param[in] pdu_len 存储编码后的短信的缓冲区长度
 *
 * @return 返回编码结果
 */
int32_t um_sms_encode(char* num, char* msg, uint8_t* pdu, int32_t pdu_len);

/**
 * @brief 直接发送短信
 * @details 直接发送短信
 *
 * @param[in] pdu 十六进制格式短信
 * @param[in] pdu_len 短信长度
 *
 * @return 返回发送结果
 */
int32_t um_sms_direct_send(uint8_t* pdu, int32_t pdu_len);


/**
 * @brief 初始化短信功能
 * @details 初始化短信功能
 * @param[in] support_sms 参考 um_sms_support_mode_e
 * @return 返回初始化结果
 * @note 掉电保存,保存在 NV 中
 */
int32_t um_sms_set_support_sms(uint16_t support_sms);

/**
 * @brief 获取短信支持状态
 * @details 获取短信支持状态
 *
 * @return 返回短信支持状态
 */
uint16_t um_sms_get_support_sms(void);

#endif