#ifndef _SAPASSWORD_H_
#define _SAPASSWORD_H_

#ifdef __cplusplus
extern "C" {
#endif


#include "device_config.h"

#if 1//TMP_PWD_V21

/* 错误定义 */
enum err_enum{
	ERR_NONE =0,
	ERR_ADD,
	ERR_MODIFY,
	ERR_PWDTIMEOUT
};

int32_t key_password_check(uint32_t *half_hours , uint8_t crc);
bool is_timeout(volatile uint32_t half_hours);
// bool key_password_decode(char  *pwd);

bool key_password_decode(uint8_t *pwd);


int32_t key_password_check_alone(uint32_t *half_hours , uint8_t crc);
bool is_timeout_alone(volatile uint32_t half_hours);
// bool key_password_decode(char  *pwd);

bool key_password_decode_alone(uint8_t *pwd);
#endif

#ifdef __cplusplus
}
#endif

#endif