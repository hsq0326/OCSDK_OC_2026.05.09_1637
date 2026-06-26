#ifndef __COMM_H__
#define __COMM_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "stdbool.h"
#include "stdint.h"
#include "string.h"
#include "stdlib.h"

#include "ctype.h"
#include "time.h"
#include "soc_mem.h"
#include "cJSON.h"

#define TABLESIZE(table) (sizeof(table) / sizeof(table[0]))

#define DEFAULT_SETTING_MQTT_MAXCONNECTTIMEOUT 10

#define MQTT_BUFFER_SIZE_ENABLE         2048    // mqtt的接收发送buffer大小

#define NET_HEART_TIMEOUT               72000    //自定义网络心跳时间间隔 2h

typedef enum {
    ERROR_NO_AUTHROIZED = -1037,
	MQTT_ERROR_OK = 0,
	MQTT_ERROR_PWD,
	MQTT_ERROR_PRAM,
	MQTT_ERROR_TMP_UNUSED,
	MQTT_ERROR_CMD,
	MQTT_ERROR_MEM,
	MQTT_ERROR_TOKEN,
	MQTT_ERROR_DISK,
	MQTT_ERROR_CONTROL_INDEX,
	MQTT_ERROR_CONTROL_TIME,
	MQTT_ERROR_INVAILD_CMD,
	MQTT_ERROR_TIME_FORMAT,
	MQTT_ERROR_TABLE_TYPE,
	MQTT_ERROR_TABLE_PRIMARY_KEY,
	MQTT_ERROR_TABLE_INVAILD_VALUE,
	MQTT_ERROR_PARAM_FORBID,
	MQTT_ERROR_WIFI_DISABLE,
	MQTT_ERROR_INVAILD_TABLE,
	MQTT_ERROR_USER_FULL,
	MQTT_ERROR_WRITE_FAILD,
	MQTT_ERROR_WRITE_FORBID,
	MQTT_ERROR_DEL_FORBID,
	MQTT_ERROR_DATA_SIZE,
	MQTT_ERROR_UPDATE_FAILED,
	MQTT_ERROR_CFG_UPDATE_FAILED,
    MQTT_ERROR_WAIT_RESULT,
	MQTT_ERROR_IPC_ERROR,
	MQTT_ERROR_MAX,

	MQTT_ERROR_JSON_PARSING_FAILED = 99,
}error_code_t;

extern bool MQTT_connect_flag;

int32_t get_connection_result(void);
int mqtt_send_alive(void);
// int _keep_alive_msg(char *data);

void comm_task_init(void);
int32_t comm_queue_send(char *data);

int32_t send_reply(cJSON *reply_data, char *resource, int commandid, error_code_t code);

void comm_connect_loop(void);

#ifdef __cplusplus
}
#endif
#endif