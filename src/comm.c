#include "comm.h"
#include "tinysyscfg.h"
#include "db.h"
#include "pcf8563.h"
#include "connect_mqtt.h"
#include "connect_tcp.h"
#if (ENABLE_ELEVATOR_FLOOR)
#include "elevator_floor.h"
#endif
#if (ENABLE_BMI160)
#include "bmi160_adapter.h"
#endif
// #include "cJSON.h"
// #include "tm_base64.h"
// #include "tm_md5.h"
#include "um_log.h"
#include "um_sys.h"
#include "um_os.h"
#include "um_rtc.h"
#include "um_ril.h"
#include "um_sim.h"
#include "um_upgrade.h"
#include "sscanf_s.h"
#include "mbedtls/md5.h"
#include "mbedtls/base64.h"

#include "tinysyscfg.h"
#include "tinydb_user.h"
#include "event_log.h"
#include "wg_key.h"
#include "user.h"
#include "time.h"
#include "connect_mqtt_cuiot.h"

#if 1

static uint8_t time_init_flag  =  1;
// bool MQTT_connect_flag	= false;
char http_url[128] = {'0'};
bool g_ota_flag = false;
bool g_restart_flag = false;
config_t g_syscfg = {};

#if (USER_TIME_DB_ENABLE)
// extern EventGroupHandle_t Real_Time_event_group;
extern uint16_t Real_Time_detection;
#endif

extern bool g_receive_heart_flag;

#define MQTT_DATA_CMP_RET(key, word) !(strncasecmp(key, word, sizeof(word)))

#define traverse_json(head, pos) \
    for ((pos) = (head)->child; (pos); (pos) = (pos)->next)

static int report_result_cmdid = 0;

int cmd_advertise_put(const char *table, cJSON *m_data, cJSON **reply_data);
int cmd_advertise_del(const char *table, cJSON *m_data, cJSON **reply_data);

int cmd_tables_put(const char *table, cJSON *m_data, cJSON **reply_data);
int cmd_tables_del(const char *table, cJSON *m_data, cJSON **reply_data);
int cmd_tables_get(const char *table, cJSON *m_data, cJSON **reply_data);
int cmd_params_get(const char *table, cJSON *m_data, cJSON **reply_data);
int cmd_params_put(const char *table, cJSON *m_data, cJSON **reply_data);
int cmd_device_put(const char *table, cJSON *m_data, cJSON **reply_data);
int cmd_device_get(const char *table, cJSON *m_data, cJSON **reply_data);

int cmd_update_device(const char *table, cJSON *m_data, cJSON **reply_data);
int cmd_update_ble(const char *table, cJSON *m_data, cJSON **reply_data);

typedef struct
{
    uint32_t m_state;
    uint32_t m_code;
    char *m_string;
} GCC_PACKED url_return_t;

typedef int (*cmd_rec_proc_t)(const char *table, cJSON *m_data, cJSON **reply_data);

typedef struct
{
    const char *m_operation;
    const char *m_resource;
    cmd_rec_proc_t m_rec_proc;
} GCC_PACKED cm_table_t;    

char reply_resource[64];

const url_return_t g_error_code_tables[] = {
    {MQTT_ERROR_OK, 0, "OK"},
    {MQTT_ERROR_PWD, 1, "Passwd Error"},
    {MQTT_ERROR_PRAM, 2, "Param Error"},
    {MQTT_ERROR_TMP_UNUSED, 3, "Service temporarily unavailable, unrealized"},
    {MQTT_ERROR_CMD, 4, "cmd run error"},
    {MQTT_ERROR_MEM, 5, "malloc memory error"},
    {MQTT_ERROR_TOKEN, 6, "token not match or not taken"},
    {MQTT_ERROR_DISK, 7, "dev disk error"},
    {MQTT_ERROR_CONTROL_INDEX, 8, "dev door or aux output id not exist"},
    {MQTT_ERROR_CONTROL_TIME, 9, "time only support 0-255(s)"},
    {MQTT_ERROR_INVAILD_CMD, 10, "this cmd is not support"},
    {MQTT_ERROR_TIME_FORMAT, 11, "the time format error,example:2015-01-23 14:42:40"},
    {MQTT_ERROR_TABLE_TYPE, 12, "the table data not match"},
    {MQTT_ERROR_TABLE_PRIMARY_KEY, 13, "the table data primary key lost"},
    {MQTT_ERROR_TABLE_INVAILD_VALUE, 14, "the table data primary key value invaild"},
    {MQTT_ERROR_PARAM_FORBID, 15, "param set is forbid"},
    {MQTT_ERROR_WIFI_DISABLE, 16, "wifi function not support"},
    {MQTT_ERROR_INVAILD_TABLE, 17, "the table name is invaild"},
    {MQTT_ERROR_USER_FULL, 18, "users table is full"},
    {MQTT_ERROR_WRITE_FAILD, 19, "data write faild"},
    {MQTT_ERROR_WRITE_FORBID, 20, "table put operation forbid"},
    {MQTT_ERROR_DEL_FORBID, 21, "table del operation forbid"},
    {MQTT_ERROR_DATA_SIZE, 22, "command length more than max size"},
    {MQTT_ERROR_UPDATE_FAILED, 23, "update pkage failed"},
    {MQTT_ERROR_CFG_UPDATE_FAILED, 24, "update params data failed"},
    {MQTT_ERROR_WAIT_RESULT, 25, "wait devices execute "},
    {MQTT_ERROR_IPC_ERROR, 26, "Internal communication error"},
    {MQTT_ERROR_JSON_PARSING_FAILED, 99, "json parsting failed"},
};

static cm_table_t s_cmd_table[] = {
    //广告表
    {"PUT", "tables/advertise", cmd_advertise_put},
    {"DELETE", "tables/advertise", cmd_advertise_del},
    //基本
    {"PUT", "tables/", cmd_tables_put},
    {"DELETE", "tables/", cmd_tables_del},
    {"GET", "tables/", cmd_tables_get},

    {"GET", "params", cmd_params_get},
    {"PUT", "params", cmd_params_put},

    {"PUT", "device/", cmd_device_put},
    {"GET", "device/", cmd_device_get},

    {"PUT", "smartDevice/", cmd_device_put},
    {"GET", "smartDevice/", cmd_device_get},

    {"PUT", "files/firmware/ble", cmd_update_ble},
    {"PUT", "files/firmware", cmd_update_device},

};


#if 0
int32_t encode_contentx(const uint8_t *send_data, int32_t send_data_len, int8_t *md5_data, uint32_t timestamp)
{
    config_t *cfg = &g_syscfg;
    char base64_encode_data[512] = {0};
    char raw_send_data[1024] = {0};

    base64_encode(send_data, (send_data_len), base64_encode_data);
    sprintf(raw_send_data, "%s%s%u", base64_encode_data, cfg->dev_key, timestamp);
    return Compute_string_md5((uint8_t *)raw_send_data, strlen(raw_send_data), (char *)md5_data);
}
#else
int32_t encode_contentx(const uint8_t *send_data, int32_t send_data_len, int8_t *md5_data, uint32_t timestamp)
{
    int32_t ret = -1;
    config_t *cfg = &g_syscfg;
    #if (ENABLE_NV_SAVE_CONFIGINFO)
    char dev_key[48]={0};
    #endif
    uint8_t base64_encode_data[512] = {0};
    // uint8_t raw_send_data[1024] = {0};
    char *raw_send_data = (char *)malloc(1024 * sizeof(char));
    if(raw_send_data != NULL)
    {
        size_t olen;
        uint8_t md5_data_hex[32]={0};
        // size_t encoded_len=0;
        #if (ENABLE_NV_SAVE_CONFIGINFO)
        sprintf(dev_key,"%u%u%u%u", cfg->key[0],cfg->key[1],cfg->key[2], cfg->key[3]);
        #endif
        ret = mbedtls_base64_encode(base64_encode_data, sizeof(base64_encode_data) -1, &olen, send_data,  send_data_len);
        #if (DEBUG)
        UM_DEBUG("%s,  ret:%d, olen:%u\n", __func__, ret, olen);
        UM_DEBUG("%s,%s\n", __func__, base64_encode_data);
        #endif
        if(ret == 0)
        {
            #if (ENABLE_NV_SAVE_CONFIGINFO)
            sprintf(raw_send_data, "%s%.32s%u", base64_encode_data, dev_key, timestamp);
            #else
            sprintf(raw_send_data, "%s%s%u", base64_encode_data, cfg->dev_key, timestamp);
            #endif
            ret = mbedtls_md5((uint8_t *)raw_send_data, strlen((char *)raw_send_data), md5_data_hex);
            // UM_DEBUG("%s,  ret:%d\n", __func__, ret);
            // UM_DEBUG("md5_data_hex:");
            // for(uint8_t i=0;i<16;i++)
            // UM_DEBUG(" %02X ", md5_data_hex[i]);
            // UM_DEBUG("\r\n");
            if(ret == 0)
            {
                for(uint8_t j = 0; j < 16; j++)
                {
                    // snprintf((char *)md5_str + i*2, 2+1, "%02x", md5_data[i]);
                    sprintf((char *)(md5_data + j * 2), "%02X", (md5_data_hex[j] & 0xff));
                }
                // UM_DEBUG("md5_data:%s\n", md5_data);
            }   
            else
                UM_DEBUG("%s,  mbedtls_md5 fail\n", __func__);
            
            if(md5_data != NULL)
                ret = 0;
        }
        else
            UM_DEBUG("%s,  mbedtls_base64_encode fail\n", __func__);

        free(raw_send_data);
    }
    
        
    return ret;
}
// int encode_data(void)
// {
//     uint8_t input[] = "hello world"; 
//     uint8_t output[128];
//     uint8_t md5_data[32];
//     char *md5_str = (char *)malloc(33 * sizeof(char));
//     size_t olen;
//     // size_t encoded_len=0;
//     int ret = mbedtls_base64_encode(output, sizeof(output) -1, &olen, input,  sizeof(input) -1);
//     UM_DEBUG("%s,  ret:%d, olen:%u\n", __func__, ret, olen);
//     UM_DEBUG("%s,%s\n", __func__, output);
//     if(ret ==0)
//     {
//         ret = mbedtls_md5(input, sizeof(input) -1, md5_data);
//         UM_DEBUG("%s,  ret:%d\n", __func__, ret);
//         UM_DEBUG("md5_data:");
//         for(uint8_t i=0;i<16;i++)
//         UM_DEBUG(" %02X ", md5_data[i]);
//         UM_DEBUG("\r\n");

//         for(uint8_t j = 0; j < 16; j++)
//         {
//             // snprintf((char *)md5_str + i*2, 2+1, "%02x", md5_data[i]);
//             sprintf((md5_str + j * 2), "%02X", (md5_data[j] & 0xff));
//         }
//         UM_DEBUG("md5_str:%s\n", md5_str);

//     }
//     if(md5_str != NULL)
//     free(md5_str); // 使用完成后释放内存
//     return 0;
// }
#endif


#define INSSED_DEVTYPE "DevType"
#define INSEED_DEVNAME "DevName"
#define INSEED_CLOUDESERVER "YunServer"
#define INSEED_MQTTPORT "MqttPort"
#define INSEED_MQTTADDR "MqttAddr"
#define INSEED_MQTTACCOUNT "MqttAccount"
#define INSEED_MQTTPWD "MqttPwd"
#define INSEED_CLIENTID "ClientID"
#define INSEED_SUBSCRIBETOPIC "SubscribeTopic"
#define INSEED_DATAPUBLISHTOPIC "DataPublishTopic"
#define INSEED_RTDATAPUBLISHTOPIC "RtDataPublishTopic"

#define DATA_CMP_RET(word) !(strncasecmp(key, word, sizeof(word)))

int32_t insert_dev_cfg(cJSON *value, char *key)
{
    if (DATA_CMP_RET(INSSED_DEVTYPE))
    {
        #if (ENABLE_NV_SAVE_CONFIGINFO)
        g_status->DevType = value->valueint;
        #else
        g_syscfg.DevType = value->valueint;
        #endif
    }
    else if (DATA_CMP_RET(INSEED_DEVNAME))
    {
        #if (ENABLE_NV_SAVE_CONFIGINFO)
        memset(g_status->DevName, 0, sizeof(g_status->DevName));
        strcpy(g_status->DevName, value->valuestring);
        #else
        memset(g_syscfg.DevName, 0, sizeof(g_syscfg.DevName));
        strcpy(g_syscfg.DevName, value->valuestring);
        // memcpy(g_syscfg.DevName, value->valuestring,strlen(value->valuestring));
        #endif
    }
    else if (DATA_CMP_RET(INSEED_CLOUDESERVER))
    {
        memset(g_syscfg.YunServer, 0, sizeof(g_syscfg.YunServer));
        strcpy(g_syscfg.YunServer, value->valuestring);
        // memcpy(g_syscfg.YunServer, value->valuestring,strlen(value->valuestring));
    }
    else if (DATA_CMP_RET(INSEED_MQTTPORT))
    {
        #if (ENABLE_NV_SAVE_CONFIGINFO)
        g_status->MqttPort = value->valueint;
        #else
        g_syscfg.MqttPort = value->valueint;
        #endif
    }
    else if (DATA_CMP_RET(INSEED_MQTTADDR))
    {
        #if (ENABLE_NV_SAVE_CONFIGINFO)
        memset(g_status->MqttAddr, 0, sizeof(g_status->MqttAddr));
        strcpy(g_status->MqttAddr, value->valuestring);
        #else
        memset(g_syscfg.MqttAddr, 0, sizeof(g_syscfg.MqttAddr));
        strcpy(g_syscfg.MqttAddr, value->valuestring);
        // memcpy(g_syscfg.MqttAddr, value->valuestring,strlen(value->valuestring));
        #endif
    }
    else if (DATA_CMP_RET(INSEED_MQTTACCOUNT))
    {
        #if (ENABLE_NV_SAVE_CONFIGINFO)
        memset(g_status->MqttAccount, 0, sizeof(g_status->MqttAccount));
        strcpy(g_status->MqttAccount, value->valuestring);
        #else
        memset(g_syscfg.MqttAccount, 0, sizeof(g_syscfg.MqttAccount));
        strcpy(g_syscfg.MqttAccount, value->valuestring);
        // memcpy(g_syscfg.MqttAccount, value->valuestring,strlen(value->valuestring));
        #endif
    }
    else if (DATA_CMP_RET(INSEED_MQTTPWD))
    {
        #if (ENABLE_NV_SAVE_CONFIGINFO)
        memset(g_status->MqttPwd, 0, sizeof(g_status->MqttPwd));
        strcpy(g_status->MqttPwd, value->valuestring);
        #else
        memset(g_syscfg.MqttPwd, 0, sizeof(g_syscfg.MqttPwd));
        strcpy(g_syscfg.MqttPwd, value->valuestring);
        // memcpy(g_syscfg.MqttPwd, value->valuestring,strlen(value->valuestring));
        #endif
    }
    else if (DATA_CMP_RET(INSEED_CLIENTID))
    {
        #if (ENABLE_NV_SAVE_CONFIGINFO)
        memset(g_status->ClientID, 0, sizeof(g_status->ClientID));
        strcpy(g_status->ClientID, value->valuestring);
        #else
        memset(g_syscfg.ClientID, 0, sizeof(g_syscfg.ClientID));
        strcpy(g_syscfg.ClientID, value->valuestring);
        // memcpy(g_syscfg.ClientID, value->valuestring,strlen(value->valuestring));
        #endif
    }
    else if (DATA_CMP_RET(INSEED_SUBSCRIBETOPIC))
    {
        #if (ENABLE_NV_SAVE_CONFIGINFO)
        memset(g_status->SubscribeTopic, 0, sizeof(g_status->SubscribeTopic));
        strcpy(g_status->SubscribeTopic, value->valuestring);
        #else
        memset(g_syscfg.SubscribeTopic, 0, sizeof(g_syscfg.SubscribeTopic));
        strcpy(g_syscfg.SubscribeTopic, value->valuestring);
        // memcpy(g_syscfg.SubscribeTopic, value->valuestring,strlen(value->valuestring));
        #endif
    }
    else if (DATA_CMP_RET(INSEED_DATAPUBLISHTOPIC))
    {
        #if (ENABLE_NV_SAVE_CONFIGINFO)
        memset(g_status->DataPublishTopic, 0, sizeof(g_status->DataPublishTopic));
        strcpy(g_status->DataPublishTopic, value->valuestring);
        #else
        memset(g_syscfg.DataPublishTopic, 0, sizeof(g_syscfg.DataPublishTopic));
        strcpy(g_syscfg.DataPublishTopic, value->valuestring);
        #endif
        UM_DEBUG("DataPublishTopic:%s\n", value->valuestring);
        // memcpy(g_syscfg.DataPublishTopic, value->valuestring,strlen(value->valuestring));
    }
    else if (DATA_CMP_RET(INSEED_RTDATAPUBLISHTOPIC))
    {
        #if (ENABLE_NV_SAVE_CONFIGINFO)
        memset(g_status->RtDataPublishTopic, 0, sizeof(g_status->RtDataPublishTopic));
        strcpy(g_status->RtDataPublishTopic, value->valuestring);
        #else
        memset(g_syscfg.RtDataPublishTopic, 0, sizeof(g_syscfg.RtDataPublishTopic));
        strcpy(g_syscfg.RtDataPublishTopic, value->valuestring);
        #endif
        UM_DEBUG("RtDataPublishTopic:%s\n", value->valuestring);
        // memcpy(g_syscfg.RtDataPublishTopic, value->valuestring,strlen(value->valuestring));
    }
    return 0;
}
int decode_result_data(char *data)
{
    cJSON *root_obj = cJSON_Parse(data);
    cJSON *data_obj = cJSON_GetObjectItem(root_obj, "data");
    cJSON *ptr = NULL;
    if (root_obj == NULL || data_obj == NULL)
    {
        if (root_obj)
            cJSON_Delete(root_obj);
        // printf("json table failed or no data value\n");
        return 0;
    }
    traverse_json(data_obj, ptr)
    {
        insert_dev_cfg(ptr, ptr->string);
    }
    if (root_obj)
        cJSON_Delete(root_obj);
    return 0;
}
// #define MSG "{\"SN\":\"862415070071706\",\"resource\":\"connection\",\"data\":{\"version\":\"1\",\"versionCode\":\"V0.1.0.1.2\",\"doorCount\":1,\"ModelName\":\"UMA223-H7\",\"ipAddress\":\"192.168.6.147\",\"commType\":\"MQTT\"},\"sign\":\"e1ea54b4a9c28e64941831d6ea26e14c\",\"timestamp\":\"23\"}\r\n"
int32_t get_connection_result(void)
{
    int ret = -1;
    cJSON *root_obj = cJSON_CreateObject();
    // cJSON *status_obj = cJSON_CreateObject();
    cJSON *data_obj = cJSON_CreateObject();
    cJSON *errorData_arr = cJSON_CreateArray();
    cJSON *prj_obj = cJSON_CreateObject();
    int8_t md5_sign[128] = {};
    time_t time_now = um_rtc_get_current_time();//time(NULL);
    char time_str[32] = {};
    // char s_fw_ver[4]={};
    int table_error_code = 0;
    // char ip[32] = {};

    sprintf(time_str, "%u", (uint32_t)time_now);

    cJSON_AddItemToObject(root_obj, "SN", cJSON_CreateString((char *)g_syscfg.SerialNumber/*ClientID*/));
    cJSON_AddItemToObject(root_obj, "resource", cJSON_CreateString("connection"));

    // sprintf(s_fw_ver,"%u",FW_VER);
    cJSON_AddItemToObject(data_obj, "version", cJSON_CreateString(/*s_fw_ver*/MAINVERSION));
    // cJSON_AddItemToObject(data_obj, "Version", cJSON_CreateString((char *)g_syscfg.FirmVer));
    cJSON_AddItemToObject(data_obj, "versionCode", cJSON_CreateString(VERSION_CODE));//CONFIG_BUILD_VERSION
    #if (ENABLE_NV_SAVE_CONFIGINFO)
    cJSON_AddItemToObject(data_obj, "doorCount", cJSON_CreateNumber(1));
    #else
    cJSON_AddItemToObject(data_obj, "doorCount", cJSON_CreateNumber(g_syscfg.DoorCount));
    #endif

    cJSON_AddItemToObject(data_obj, "ModelName", cJSON_CreateString("UMA223-H7"));

    cJSON_AddItemToObject(data_obj, "ipAddress", cJSON_CreateString(g_status->ipaddr));
    cJSON_AddItemToObject(data_obj, "commType", cJSON_CreateString("MQTT"));
    if(g_status->tables_code != 0)
    {
        table_error_code = 1;
    }
    cJSON_AddItemToObject(prj_obj, "code", cJSON_CreateNumber(table_error_code));
    cJSON *errorData_data_arr ;//= cJSON_CreateArray();
    cJSON_AddItemToObject(prj_obj, "data", errorData_data_arr = cJSON_CreateArray());
    if(g_status->tables_code != 0)
    {  
        if(g_status->tables_code & 0x01)
            cJSON_AddItemToArray(errorData_data_arr, cJSON_CreateString("cards"));
        if(g_status->tables_code & 0x02)
            cJSON_AddItemToArray(errorData_data_arr, cJSON_CreateString("users"));
        if(g_status->tables_code & 0x04)
            cJSON_AddItemToArray(errorData_data_arr, cJSON_CreateString("user_times"));
        if(g_status->tables_code & 0x08)
            cJSON_AddItemToArray(errorData_data_arr, cJSON_CreateString("logs"));
    }  

    cJSON_AddItemToArray(errorData_arr, prj_obj);
    cJSON_AddItemToObject(data_obj, "errorData", errorData_arr);

    cJSON_AddItemToObject(root_obj, "data", data_obj);

    char *tmp = cJSON_PrintUnformatted(root_obj);
    encode_contentx((uint8_t *)tmp, strlen((char *)tmp), md5_sign, time_now);
    // UM_DEBUG("get_connection_result   tmp:%s\n", tmp);
    if(tmp)
        cJSON_free(tmp);

    cJSON_AddItemToObject(root_obj, "sign", cJSON_CreateString((char *)md5_sign));
    cJSON_AddItemToObject(root_obj, "timestamp", cJSON_CreateString(time_str));

    char *cjson_str = cJSON_PrintUnformatted(root_obj);
    #if (DEBUG)
    UM_DEBUG("get_connection_result-------cjson_str[%u]:%s\r\n", strlen(cjson_str), cjson_str);
    #endif
    tcp_socket_send(cjson_str, strlen(cjson_str), 5000);
    if(cjson_str)
        cJSON_free(cjson_str);
    if(root_obj)
        cJSON_Delete(root_obj);
    int recv_len = 0;
    char recv_data[COMMBUFLEN_MAX_TCP] = {};

    recv_len = tcp_socket_recv(recv_data, 5000);
    if (recv_len > 0)
    {
        #if (DEBUG)
            UM_DEBUG("recv:[%d]:%s\n", recv_len, recv_data);
        #endif
        ret = decode_result_data(recv_data);
    }
    UM_DEBUG("get_connection_result-------ret:%d\r\n", ret);
    return ret;
}

#if (KEY != KEY_NONE)
    extern uint8_t save_key_input[KEY_BUFFER_MAX];
    #if(CLOUD_PASSWORD)
    extern uint16_t Key_WG_In_Oline_Time_cout;  
    #endif  
#if(CLOUD_PASSWORD)
    extern bool g_is_wait_cloud_password;
#endif

int Online_pass_verify(char* data)
{
	cJSON *root_obj = NULL;
    cJSON *data_obj = NULL;
	cJSON *resource_obj = NULL;
    cJSON *ret_obj = NULL;
    cJSON *userid_obj = NULL;
    int ret = -1;
    uint32_t userid = 0;
	uint16_t Time_count = Key_WG_In_Oline_Time_cout;
    uint16_t s_log_event_value = 0;
    uint8_t resource = TYPE_PASSWORD;
	do
    {	
        root_obj = cJSON_Parse(data);
        if (root_obj == NULL)
        {
            break;
        }   
        resource_obj = cJSON_GetObjectItem(root_obj, "resource");
        if (resource_obj == NULL)
        {
            break;
        }
		// if((strcmp(resource_obj->valuestring,"password") != 0) || (strcmp(resource_obj->valuestring,"cardno") != 0))
        // {
        //     break;
        // }
        if((strcmp(resource_obj->valuestring,"password") == 0))
            resource = TYPE_PASSWORD;
        else if(strcmp(resource_obj->valuestring,"cardno") == 0)
            resource = TYPE_CARDNO;
        else 
           break;// resource = TYPE_PASSWORD;
		userid_obj	= cJSON_GetObjectItem(root_obj, "userId");
        if((userid_obj != NULL) && (strlen(userid_obj->valuestring) > 0))
        {
            userid = strtoul((char *)(userid_obj->valuestring),0,10);//atoi(userid_obj->valuestring);
        }
		resource_obj = cJSON_GetObjectItem(root_obj, "serial");
		data_obj = cJSON_GetObjectItem(root_obj, "data");
        if (resource_obj == NULL || data_obj == NULL)
        {
            break;
        }
        ret_obj = cJSON_GetObjectItem(data_obj, "ret");
        if (ret_obj == NULL)
        {
            break;
        }
        // printf("---add passwrd  log.ret_obj->valueint:%d, save_key_input:%s\r\n", ret_obj->valueint, save_key_input);
		if(ret_obj->valueint == 0)	//在线验证成功
		{
            if(Time_count == 0)   //等待时间超时
            {
                beep_serial(2, 100);
                if(resource == TYPE_CARDNO)
                    s_log_event_value = EVENT_VF_ILLEGAL;
                else
                    s_log_event_value = EVENT_GUEST_PASSWORD_FAILED;  
            }
            else
            {
                Open_allow();
                relay_open(db_dev_info_get()->open_lock_time);
                if(resource == TYPE_CARDNO)
                    s_log_event_value = EVENT_OK;
                else
                    s_log_event_value = EVENT_TEMPPASSWORD;  
            }  
        }
		else
		{
            beep_serial(2, 100);
        #if(DEVICE_TYPE == DEV_CONTROLER)
            if(g_syscfg.wgInPwdFmt == CONTINUOUS_KEY_VALUE)
            {
                if(strlen((char *)save_key_input) <= 6)
                {
                    s_log_event_value = EVENT_GUEST_PASSWORD_FAILED;
                }
                else
                    s_log_event_value = EVENT_VF_ILLEGAL;
            }
            else
                s_log_event_value = EVENT_GUEST_PASSWORD_FAILED;
        #elif(DEVICE_TYPE == DEV_MCHINE)
            if(resource == TYPE_CARDNO)
                s_log_event_value = EVENT_VF_ILLEGAL;
            else
                s_log_event_value = EVENT_GUEST_PASSWORD_FAILED;
        #endif
		}
        #if (ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
            #if(CLOUD_PASSWORD)
                #if(WG_DEBUG)
                UM_DEBUG("\r\n%s-------s_log_event_value:%d, save_key_input:%s, card: %u\r\n",__func__,s_log_event_value, save_key_input, (uint32_t)strtoul((char *)(key_input),0,10));
                #endif
                fdb_event_log_append(s_log_event_value,strtoul((char *)(save_key_input),0,10), userid);
                Key_WG_In_Oline_Time_cout = 0;
                if(resource == TYPE_PASSWORD)
                    memset(save_key_input, 0, sizeof(save_key_input));
            #endif
        #else
            UM_DEBUG("%s----------> userid:%u, s_log_event_value:%d.\n", __func__, userid, s_log_event_value);
        #endif
        #if(CLOUD_PASSWORD)
        if(g_is_wait_cloud_password)
        {
            g_is_wait_cloud_password =false;
        }
        #endif
        ret = 0;
    } while (0);

    if (root_obj != NULL)
        cJSON_Delete(root_obj);
    return ret;

}
#endif

void copy_time_funtion(uint8_t* time_n, struct tm *newtime)
{
    if( time_n == NULL || newtime == NULL)
        return;
    time_n[0] = newtime->tm_year - 100;
    time_n[1] = newtime->tm_mon + 1;
    time_n[2] = newtime->tm_mday;
    time_n[3] = newtime->tm_hour;
    time_n[4] = newtime->tm_min;
    time_n[5] = newtime->tm_sec;
    time_n[6] = newtime->tm_wday;
    //  printf("11 %d %d %d %d %d %d %d %d\r\n",newtime->tm_year,newtime->tm_mon, newtime->tm_mday, newtime->tm_hour, newtime->tm_min, newtime->tm_sec, newtime->tm_wday, newtime->tm_yday);
}

static int cJSON_strcasecmp(const char *s1, const char *s2)
{
    if (!s1)
        return (s1 == s2) ? 0 : 1;
    if (!s2)
        return 1;
    for (; tolower(*s1) == tolower(*s2); ++s1, ++s2)
        if (*s1 == 0)
            return 0;
    return tolower(*(const unsigned char *)s1) - tolower(*(const unsigned char *)s2);
}

char *cJSON_strdup(const char *str)
{
    size_t len;
    char *copy;

    len = strlen(str) + 1;
    if (!(copy = (char *)cJSON_malloc(len)))
        return 0;
    memcpy(copy, str, len);
    return copy;
}

/* Replace array/object items with new ones. */
void cJSON_ReplaceKeyInArray(cJSON *array, int which, cJSON *newitem)
{
    cJSON *c = array->child;
    while (c && which > 0)
        c = c->next, which--;
    if (!c)
        return;
    newitem->next = c->next;
    newitem->prev = c->prev;
    if (newitem->next)
        newitem->next->prev = newitem;
    if (c == array->child)
        array->child = newitem;
    else
        newitem->prev->next = newitem;
    //c->next = c->prev = 0;
    cJSON_Delete(c);
}

#define LowToUpp 1
#define UppToLow 2

void cJSON_ReplaceKeyInObject(cJSON *object, const char *string, cJSON *newitem, int type) //string 要和原来的key一样，用来定位。newitem的value要和string的value一样
{
    int i = 0;
    cJSON *c = object->child;
    char str[100] = {0};

    if (strlen(string) > 100)
    {
        #if (SEND_DEBUG)
        printf("key length error");
        #endif
    }
    
    while (c && cJSON_strcasecmp(c->string, string))
        i++, c = c->next;

    if (c)
    {
        //这里的string，KEY首字母大小写要进行下转换
        memset(str, 0, 100);

        if (cJSON_strcasecmp(string, "faceID") == 0) //TCP协议和MQTT协议文档中，人脸表主键名不同，在这里做兼容
            memcpy(str, "Index", strlen("Index"));
        else
            memcpy(str, string, strlen(string));

        if (type == LowToUpp)
        {
            if (str[0] >= 97 && str[0] <= 122)
                str[0] = str[0] - 32;
        }
        else if (type == UppToLow)
        {
            if (str[0] >= 65 && str[0] <= 90)
                str[0] = str[0] + 32;
        }
        // printf("cJSON_ReplaceKeyInObject****************************\n");
        newitem->string = cJSON_strdup(str);
        cJSON_ReplaceKeyInArray(object, i, newitem);
    }
}

char *msg_put_mqtt(cJSON *root_obj)
{
    cJSON *resource = NULL;
    cJSON *data_obj = NULL;
    cJSON *ptr = NULL;
    char *p = NULL;

    resource = cJSON_GetObjectItem(root_obj, "resource");
    data_obj = cJSON_GetObjectItem(root_obj, "data");
    if (resource == NULL)
    {
        UM_DEBUG("PARAM ERROR.\r\n");
        return p;
    }
    if (strncasecmp(resource->valuestring, "params", strlen("params")) == 0) //获取参数的返回
    {
        traverse_json(data_obj, ptr)
        {
            if ((ptr->type % 256) == 3)
            {
                cJSON_ReplaceKeyInObject(data_obj, ptr->string, cJSON_CreateNumber(ptr->valuedouble), UppToLow);
            }
            else if ((ptr->type % 256) == cJSON_String)
            {
                cJSON_ReplaceKeyInObject(data_obj, ptr->string, cJSON_CreateString(ptr->valuestring), UppToLow);
            }
        }
    }
    else if (strncasecmp(resource->valuestring, "tables/", strlen("tables/")) == 0) //获取表的返回处理
    {
        int i = 0;
        for (i = 0; i < cJSON_GetArraySize(data_obj); i++)
        {
            cJSON *ptr = NULL;
            cJSON *item =cJSON_GetArrayItem(data_obj, i);
            if(item != NULL)
            {
                traverse_json(item, ptr)
                {
                    cJSON *item1 =cJSON_GetArrayItem(data_obj, i);
                    if ((ptr->type % 256) == 3)
                    {
                        if(item1 != NULL)
                            cJSON_ReplaceKeyInObject(item1, ptr->string, cJSON_CreateNumber(ptr->valuedouble), UppToLow);
                    }
                    else if ((ptr->type % 256) == cJSON_String)
                    {
                        if(item1 != NULL)
                            cJSON_ReplaceKeyInObject(item1, ptr->string, cJSON_CreateString(ptr->valuestring), UppToLow);
                    }
                }  
            }
            
        }
    }
    p = cJSON_PrintUnformatted(root_obj);
    return p;
}

int32_t send_reply(cJSON *reply_data, char *resource, int commandid, error_code_t code)
{
#if 1
    // char *sendData = NULL;
#if (ENABLE_READ_CFG_PARAM)
    char *d_reply_data = NULL;
#endif
    #if(enabled_4G)
    uint32_t count = 0;
    BaseType_t xReturn;
    #endif
    cJSON *root_obj = cJSON_CreateObject();
    cJSON *status_obj = cJSON_CreateObject();
    cJSON_AddItemToObject(root_obj, "SN", cJSON_CreateString((char *)g_syscfg.SerialNumber/*ClientID*/));
    cJSON_AddItemToObject(root_obj, "resource", cJSON_CreateString(resource));
    if (commandid != 0)
    {
        cJSON_AddItemToObject(root_obj, "status", status_obj);
        cJSON_AddItemToObject(status_obj, "commandid", cJSON_CreateNumber(commandid));
        cJSON_AddItemToObject(status_obj, "result", cJSON_CreateNumber(g_error_code_tables[code].m_state));
        cJSON_AddItemToObject(status_obj, "message", cJSON_CreateString(g_error_code_tables[code].m_string));
    }
#if (ENABLE_READ_CFG_PARAM)
    d_reply_data = cJSON_PrintUnformatted(reply_data); // 从cJSON对象中获取有格式的JSON对象
    if ((d_reply_data != NULL) && (strlen((char *)d_reply_data) > 1))
    {
        #if(DEBUG)
        UM_DEBUG("%s-----> reply_data != NULL.d_reply_data:%s\r\n", __func__,d_reply_data);
        #endif
        cJSON_free((void *)d_reply_data); // 释放cJSON_Print ()分配出来的内存空间
        cJSON_AddItemToObject(root_obj, "data", reply_data);
    }
#else
    if ((reply_data != NULL) && (strlen((char *)reply_data) > 1))
    {
        #if(DEBUG)
        UM_DEBUG("%s-----> reply_data != NULL.len:%d\r\n",__func__,strlen((char *)reply_data));
        #endif
        cJSON_AddItemToObject(root_obj, "data", reply_data);
    }
#endif

    char *cjson_str = NULL;
    // sendData = cJSON_PrintUnformatted(root_obj);
    // if(sendData)
    //     cJSON_free((void *)sendData); // 释放cJSON_Print ()分配出来的内存空间
    cjson_str = msg_put_mqtt(root_obj);
    #if (DEBUG)
    UM_DEBUG("%s-------%s \n", __func__, cjson_str);
    #endif
    char copy_data[400] = {0};
    if(strlen(cjson_str) < sizeof(copy_data))
        memcpy(copy_data, cjson_str, strlen(cjson_str));
    else{
        #if(DEBUG)
        UM_DEBUG("send_reply()  cjson_str len > copy_data size \n");
        #endif
    }
    if(cjson_str)
        cJSON_free(cjson_str);
    if(root_obj)
        cJSON_Delete(root_obj);

    #if (DEBUG)
        UM_DEBUG("send_reply = %s\n",copy_data);
    #endif
    #if(DEVICE_TYPE == DEV_MCHINE)
        mqtt_rt_data_publish(copy_data, strlen(copy_data));
    #elif(DEVICE_TYPE == DEV_CONTROLER)
        mqtt_rt_data_publish(copy_data, strlen(copy_data));
    #endif
#else
    unused(reply_data);
    unused(resource);
    unused(code);
    char send_buf[400]={0};
    sprintf(send_buf, "{\"SN\":\"4285960124\",\"resource\":\"commands/result\",\"status\":{\"commandid\":%d,\"result\":0,\"message\":\"OK\"}}", commandid);
    mqtt_rt_data_publish(send_buf, strlen(send_buf));
#endif
    #if (DEBUG)
    UM_DEBUG("\r\n****************************************************\r\n");
    soc_mem_info info = {0};
    uapi_mem_get_info(&info);
    UM_DEBUG("total: %u\n", info.total);
    UM_DEBUG("used: %u\n", info.used);
    UM_DEBUG("free: %u\n", info.free);
    UM_DEBUG("free_node_num: %u\n", info.free_node_num);
    UM_DEBUG("used_node_num: %u\n", info.used_node_num);
    UM_DEBUG("max_free_node_size: %u\n", info.max_free_node_size);
    UM_DEBUG("malloc_fail_count: %u\n", info.malloc_fail_count);
    UM_DEBUG("peek_size: %u\n", info.peek_size);
    UM_DEBUG("\r\n****************************************************\r\n\r\n\r\n");
    #endif
    return 0;
}

//MQTT 协议的发送心跳,需要上传的参数变更或者第一次都发送
int mqtt_send_alive(void)
{
    if(g_status->g_mqtt_state == 0)//if(!MQTT_connect_flag)//mqtt未成功连接时，返回，不上传记录
    {
        UM_DEBUG("mqtt_send_alive---->MQTT not connected L---%u\r\n",__LINE__);
        return -1;
    }
    char *sendData;
#if(enabled_4G) || (ENABLE_LTE_PPPOS) || (OPENCPU_UMA)
    // BaseType_t xReturn;
    int network_type [3] = {
        4,//Ethernet
        5,//Wifi
        3,//4G
    };
#endif

    cJSON* root_obj = cJSON_CreateObject();
    cJSON* data_obj = cJSON_CreateObject();
    cJSON* tableData = cJSON_CreateObject();
    cJSON_AddStringToObject(root_obj, "SN", (char*)g_syscfg.SerialNumber/*ClientID*/);
    cJSON_AddStringToObject(root_obj, "resource","heartbeat");
    cJSON_AddNumberToObject(data_obj, "bleVersion", g_status->bleVersion/*FW_VER*/);
    #if(DEVICE_TYPE == DEV_CONTROLER)
        #if(!enabled_4G) && (!ENABLE_LTE_PPPOS)
        cJSON_AddStringToObject(data_obj, "simNumber", g_status->imei);
        cJSON_AddStringToObject(data_obj, "simId", g_status->sim_number);
        cJSON_AddItemToObject(data_obj, "rssi", cJSON_CreateNumber(g_status->rssi));
        cJSON_AddItemToObject(data_obj, "netWorkType", cJSON_CreateNumber(network_type[g_status->net_type]));
        #else
        cJSON_AddStringToObject(data_obj, "simNumber", g_status->imei);
        cJSON_AddStringToObject(data_obj, "simId", g_status->sim_number);
        cJSON_AddItemToObject(data_obj, "rssi", cJSON_CreateNumber(g_status->rssi));
        cJSON_AddItemToObject(data_obj, "simOperators", cJSON_CreateNumber(g_status->simOperators));
        cJSON_AddItemToObject(data_obj, "netWorkType", cJSON_CreateNumber(network_type[g_status->net_type]));
        #endif
    #elif(DEVICE_TYPE == DEV_MCHINE)
        cJSON_AddStringToObject(data_obj, "simNumber", g_status->imei);
        cJSON_AddStringToObject(data_obj, "simId", g_status->sim_number);
        cJSON_AddItemToObject(data_obj, "rssi", cJSON_CreateNumber(g_status->rssi));
        #if (OPENCPU_UMA)
        cJSON_AddItemToObject(data_obj, "simOperators", cJSON_CreateNumber(g_status->simOperators));
        #endif
        cJSON_AddItemToObject(data_obj, "netWorkType", cJSON_CreateNumber(network_type[g_status->net_type]));
    #endif

    cJSON_AddItemToObject(root_obj, "data", data_obj);

    #if (1)//用户数，卡数，时间策略数，用户时间策略关联数，事件记录数
        cJSON_AddNumberToObject(tableData, "usersCount", g_status->phone_count);
        cJSON_AddNumberToObject(tableData, "cardsCount", g_status->card_count);
        cJSON_AddNumberToObject(tableData, "timePassageGroupCount", g_status->user_time_count);
        cJSON_AddNumberToObject(tableData, "userTimePassageGroupCount", 0);
        cJSON_AddNumberToObject(tableData, "eventsCount", g_status->log_count);
       
        cJSON_AddItemToObject(data_obj, "tableData", tableData);
    #endif

    sendData = cJSON_PrintUnformatted(root_obj); // 从cJSON对象中获取有格式的JSON对象
    char copy_data[400] = { 0 };
    if(strlen(sendData) < sizeof(copy_data))
        memcpy(copy_data, sendData, strlen(sendData));
    else{
        #if(DEBUG)
        UM_DEBUG("mqtt_send_alive()  sendData len > copy_data size \n");
        #endif
    }
    if(sendData)
        cJSON_free((void *)sendData);
    if(root_obj)
        cJSON_Delete(root_obj);
    #if (DEBUG)
        UM_DEBUG("mqtt_send_alive = %s\n",copy_data);
    #endif
    #if(DEVICE_TYPE == DEV_MCHINE)
        mqtt_rt_data_publish(copy_data, strlen(copy_data));
    #elif(DEVICE_TYPE == DEV_CONTROLER)
        mqtt_rt_data_publish(copy_data, strlen(copy_data));
    #endif
    
    return 0;
}
//心跳回复包
int _keep_alive_msg(char *data)
{
    cJSON *root_obj = NULL;
    cJSON *data_obj = NULL;
    cJSON *ret_obj = NULL;
    cJSON *timestamp_obj = NULL;
    cJSON *utctimestamp_obj = NULL;
    int ret = -1;
    do
    {
        root_obj = cJSON_Parse(data);
        if (root_obj == NULL)
            break;
        data_obj = cJSON_GetObjectItem(root_obj, "data");
        if (data_obj == NULL)
            break;
        utctimestamp_obj = cJSON_GetObjectItem(data_obj, "utcTime");
        timestamp_obj = cJSON_GetObjectItem(data_obj, "time");
        ret_obj = cJSON_GetObjectItem(root_obj, "ret");
        if (ret_obj == NULL || ret_obj->valueint != 0 || timestamp_obj == NULL)
            break;

    //同步时间
    #if (DEBUG)
        UM_DEBUG("%s----- utcTime:%u, time:%u\r\n", __func__, utctimestamp_obj->valueint, timestamp_obj->valueint);
    #endif
    #if (RTC)
       if(time_init_flag)
       {
            struct tm *t2;
            time_t  timestamp;
            uint8_t new_time[7];
            timestamp = utctimestamp_obj->valueint + 1;
            t2 = localtime(&timestamp);//根据系统时区，转换为时区的时间
            copy_time_funtion(new_time, t2);
            #if (DEBUG)
            UM_DEBUG("new_time: ");
            for(int i=0;i<7;i++)
                UM_DEBUG("%d ", new_time[i]);
            UM_DEBUG("\n");
            #endif
            rtc_set_time_pcf8563(new_time,true);
            time_init_flag = 0;

            // struct tm tm_time;
            // uint32_t time_s = rtc_get_time_pcf8563(&tm_time);
            // UM_DEBUG("time_s:%d.\n", time_s);
            /*
            验证该系统内部是否自带时区，结果显示无时区
            [um_log] UTC: 08:00
            [um_log] Local: 08:00
            */
            // time_t now = time(NULL);
            // struct tm *utc = gmtime(&now);
            // struct tm *local = localtime(&now);
            // UM_DEBUG("UTC: %02d:%02d\n", utc->tm_hour, utc->tm_min);
            // UM_DEBUG("Local: %02d:%02d\n", local->tm_hour, local->tm_min);
       }
    #endif   
        ret = 0;
    } while (0);

    if (root_obj != NULL)
        cJSON_Delete(root_obj);
    return ret;
}
/*
同步时间
*/
#if (RTC)
int mqtt_update_time(char* data)
{
	cJSON* root_obj = NULL;
	cJSON* operation = NULL;
	cJSON* resource = NULL;
	cJSON* commandid = NULL;
	cJSON* time_obj = NULL;
	int ret = -1;

	do
	{
		root_obj = cJSON_Parse(data);
		if (root_obj == NULL)
			break;
		commandid = cJSON_GetObjectItem(root_obj, "commandid");
		operation = cJSON_GetObjectItem(root_obj, "operation");
		resource = cJSON_GetObjectItem(root_obj, "resource");
		time_obj = cJSON_GetObjectItem(root_obj, "dateTime");

		if (commandid == NULL || operation == NULL || resource == NULL || time_obj == NULL)
			break;
        #if (RECEIVE_DEBUG)
        printf("%s-----> time_obj->valuestring  is %s\n", __func__,time_obj->valuestring);
		#endif
        uint32_t datetime = 0;
        datetime = (uint32_t)time_string_to_stamp(time_obj->valuestring);
        #if (RECEIVE_DEBUG)
        printf("%s-----> datetime: %u, L----%d\r\n", __func__, datetime, __LINE__);
        #endif
        struct tm *t2;
        time_t  timestamp;
        uint8_t new_time[7];
        timestamp = datetime;// + (8*60*60) + 1;
        t2 = localtime(&timestamp);
        copy_time_funtion(new_time, t2);
        rtc_set_time_pcf8563(new_time,true);

        ret = 0;
		send_reply(NULL, "commands/result", commandid->valueint, MQTT_ERROR_OK);
        #if(ENABLE_BLE_CLIENT)
        uint32_t devSn = 0;
        cJSON *m_data = cJSON_GetObjectItem(root_obj, "data");
        if (m_data != NULL) {
            cJSON *devsn_obj = cJSON_GetObjectItem(m_data, "devSn");
            if (cJSON_IsString(devsn_obj) && (devsn_obj->valuestring != NULL)) {
                
                devSn = strtoul((char *)(devsn_obj->valuestring),0,10);
                #if (RECEIVE_DEBUG)
                printf("devsn_obj->valuestring: %s, devSn:%u\n", devsn_obj->valuestring,devSn);
                #endif
            }
            ble_device_param_set(devSn, PS_SYNC_TIME, new_time, 7);
        }
        #endif
	}
	while (0);

	if (root_obj != NULL)
		cJSON_Delete(root_obj);
	return ret;
}
#endif

#endif

int cmd_advertise_put(const char *table, cJSON *m_data, cJSON **reply_data)
{
    unused(table);
    unused(m_data);
    unused(reply_data);
    int ret_staus = MQTT_ERROR_INVAILD_CMD;
    return ret_staus;
}
int cmd_advertise_del(const char *table, cJSON *m_data, cJSON **reply_data)
{
    unused(table);
    unused(m_data);
    unused(reply_data);
    int ret_staus = MQTT_ERROR_INVAILD_CMD;
    return ret_staus;
}
int cmd_tables_put(const char *table, cJSON *m_data, cJSON **reply_data)
{
    unused(table);
    unused(m_data);
    unused(reply_data);
    int ret_staus = MQTT_ERROR_OK;
    #if (CARD_DB_ENABLE)
        db_card_t card_tmp[10] = {0};
        #if (CARDS_CACHE_INDEX)
        extern cache_card_t *cards;
        #else
            #if (ENABLE_FILES_NOCACHE)
            extern cache_card_t *cards_buf;
            #else
            extern db_card_t *cards_buf;
            #endif
        #endif
    #endif
    #if (USER_DB_ENABLE)
    db_user_t user_data[10] = {0};
    extern cache_buf_t *users;
    #endif
    #if (USER_TIME_DB_ENABLE)
    db_user_time_t user_time[10] = {0};
    extern cache_buf_t *user_times;
    db_user_t user_data_tmp = {0};
    #endif
    // cJSON *data_obj = cJSON_GetObjectItem(m_data, "data");
    #if (CARD_DB_ENABLE || USER_DB_ENABLE || USER_TIME_DB_ENABLE)
    cJSON *ptr = NULL;
    #endif
    #if (USER_TIME_DB_ENABLE)
    char *token;
    int start_hour = 0;
    int start_min = 0;
    #if (DEV_TIME_STRATEGY_CUSTOMIZATION)//(DEVICE_TYPE == DEV_MCHINE)
        int Update_equipment_time = 0;
    #endif
    #endif
    // int end_hour = 0;
    // int end_min = 0;
    
    do{
        if (m_data == NULL || m_data->type != cJSON_Array)
        {
            #if(DEBUG)
                UM_DEBUG("cmd_tables_put json table failed\n");
            #endif
            break;
        }
        #if (USER_TIME_DB_ENABLE)
        memset(user_time, 0, sizeof(db_user_time_t));
        #endif
        if ((memcmp("cards", table, strlen("cards")) == 0)) //卡表
        {
        #if (CARD_DB_ENABLE)
            for (int i = 0; i < cJSON_GetArraySize(m_data); i++)
            {
                cJSON *item = cJSON_GetArrayItem(m_data, i);
                if(item != NULL)
                {
                    traverse_json(item, ptr)
                    {
                        if (MQTT_DATA_CMP_RET(ptr->string, "userID"))
                        {
                            #if(MQTT_CMD_TABLES)
                                UM_DEBUG("userID:%d\n", ptr->valueint);
                            #endif
                            card_tmp[i].user_id = (uint32_t)ptr->valueint;
                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("card_tmp[%d].user_id:%u\n", i, card_tmp[i].user_id);
                            #endif
                        }
                        if (MQTT_DATA_CMP_RET(ptr->string, "CardNo"))
                        {
                            if (ptr->type == cJSON_Number)
                            {
                                #if(MQTT_CMD_TABLES)
                                    UM_DEBUG("CardNo:%u\n", (uint32_t)ptr->valuedouble);
                                #endif
                                card_tmp[i].card_no = (uint32_t)ptr->valuedouble;
                            }
                                
                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("add card_tmp[%d].card_no:%u\n", i, card_tmp[i].card_no);
                            #endif
                        }
                        // if (MQTT_DATA_CMP_RET(ptr->string, "status"))
                        // {
                        //     #if(FILE_DEBUG)
                        //         printf("status:%d\n", ptr->valueint);
                        //     #endif
                        //     card_tmp[i].status = (uint32_t)ptr->valueint;
                        //     #if (MQTT_CMD_TABLES)
                        //         printf("card_tmp[%d].status:%u\n", i, card_tmp[i].status);
                        //     #endif
                        // }
                    }   
                }     
            }
            #if (CARDS_CACHE_INDEX)
            ret_staus = db_add_card_MQTT(true, true, 0, card_tmp, cJSON_GetArraySize(m_data), cards);
            #else
            ret_staus = db_add_card_MQTT(true, true, 0, card_tmp, cJSON_GetArraySize(m_data), /*cards*/cards_buf);
            #endif
        #endif
        }
        else if ((memcmp("users", table, strlen("users")) == 0)) //用户表
        {
        #if (USER_DB_ENABLE)    
            for (int i = 0; i < cJSON_GetArraySize(m_data); i++)
            {
                cJSON *item = cJSON_GetArrayItem(m_data, i);
                if(item != NULL)
                {
                    traverse_json(item, ptr)
                    {
                        if (MQTT_DATA_CMP_RET(ptr->string, "userID"))
                        {
                            user_data[i].user_id = ptr->valueint;
                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("user_data[%d].user_id:%u\n", i, user_data[i].user_id);
                            #endif
                        }
                        if (MQTT_DATA_CMP_RET(ptr->string, "PassageMode"))
                        {
                            user_data[i].PassageMode = ptr->valueint;
                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("user_data[%d].PassageMode:%u\n", i, user_data[i].PassageMode);
                            #endif
                        }
                        
                        if (MQTT_DATA_CMP_RET(ptr->string, "passwd"))
                        {
                            if(ptr->valuestring)
                                user_data[i].password = atoi(ptr->valuestring);
                            else
                                user_data[i].password = 0;
                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("user_data[%d].password:%u\n", i, user_data[i].password);
                            #endif
                        }
                        if (MQTT_DATA_CMP_RET(ptr->string, "disable"))
                        {
                            user_data[i].disable = ptr->valueint;
                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("user_data[%d].disable:%u\n", i, user_data[i].disable);
                            #endif
                        }
                        if (MQTT_DATA_CMP_RET(ptr->string, "startTime"))
                        {
                            user_data[i].m_start_time = (uint32_t)time_string_to_stamp(ptr->valuestring);
                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("user_data[%d].m_start_time:%u\n", i, user_data[i].m_start_time);
                            #endif
                        }
                        if (MQTT_DATA_CMP_RET(ptr->string, "stopTime"))
                        {
                            user_data[i].m_stop_time = (uint32_t)time_string_to_stamp(ptr->valuestring);
                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("user_data[%d].m_stop_time:%u\n", i, user_data[i].m_stop_time);
                            #endif
                        }
                    }
                }
            }
            ret_staus = db_add_user(true, true, 0, user_data, cJSON_GetArraySize(m_data), users);
        #endif
        }
        else if ((memcmp("time_passage_group", table, strlen("time_passage_group")) == 0)) //时间策略表
        {
        #if (USER_TIME_DB_ENABLE)
            #if (MQTT_CMD_TABLES)
                UM_DEBUG("add user_time\n");
            #endif
            for (int i = 0; i < cJSON_GetArraySize(m_data); i++)
            {
                cJSON *item = cJSON_GetArrayItem(m_data, i);
                if(item != NULL)
                {
                    traverse_json(item, ptr)
                    {                       
                        if (MQTT_DATA_CMP_RET(ptr->string, "tpgID"))
                        {
                            user_time[i].TpgID = ptr->valueint;
                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("user_time[%d].TpgID:%u\n", i,user_time[i].TpgID);
                            #endif
                        }
                        if (MQTT_DATA_CMP_RET(ptr->string, "passageMode"))
                        {
                            user_time[i].PassageMode = ptr->valueint;
                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("user_time[%d].PassageMode:%u\n", i,user_time[i].PassageMode);
                            #endif
                        }
                        if (MQTT_DATA_CMP_RET(ptr->string, "timeMode"))
                        {
                            user_time[i].TimeMode = ptr->valueint;
                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("user_time[%d].TimeMode:%u\n", i,user_time[i].TimeMode);
                            #endif
                        }
                        if (MQTT_DATA_CMP_RET(ptr->string, "weekDays"))
                        {
                            int loop = 0;
                            if (ptr->valuestring != NULL)
                            {
                                token = strtok(ptr->valuestring, ",");
                                while (token != NULL)
                                {
                                    user_time[i].WeekDays[loop] = atoi(token);
                                    #if (MQTT_CMD_TABLES)
                                    UM_DEBUG("user_time[%d].WeekDays[%d]:%u\n", i, loop, user_time[i].WeekDays[loop]);
                                    #endif
                                    loop++;
                                    token = strtok(NULL, ",");
                                }
                            }
                            // #if (DEBUG)
                            //     UM_DEBUG("user_time.WeekDays[%d]:%u\n", i, user_time.WeekDays[i]);
                            // #endif
                        }
                        if (MQTT_DATA_CMP_RET(ptr->string, "startDate"))
                        {
                            if (ptr->valuestring != NULL)
                                user_time[i].StartDate = time_string_to_stamp(ptr->valuestring);

                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("user_time[%d].StartDate:%u\n", i,user_time[i].StartDate);
                            #endif
                        }
                        if (MQTT_DATA_CMP_RET(ptr->string, "endDate"))
                        {
                            if (ptr->valuestring != NULL)
                                user_time[i].EndDate = time_string_to_stamp(ptr->valuestring);

                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("user_time[%d].EndDate:%u\n", i,user_time[i].EndDate);
                            #endif
                        }
                        if (MQTT_DATA_CMP_RET(ptr->string, "startTime1"))
                        {
                            if (ptr->valuestring != NULL)
                            {
                                sscanf(ptr->valuestring, "%d:%d", &start_hour, &start_min);
                                user_time[i].StartTime1 = start_hour * 60 + start_min;
                            }
                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("user_time[%d].StartTime1:%u\n", i,user_time[i].StartTime1);
                            #endif
                        }
                        if (MQTT_DATA_CMP_RET(ptr->string, "endTime1"))
                        {
                            if (ptr->valuestring != NULL)
                            {
                                sscanf(ptr->valuestring, "%d:%d", &start_hour, &start_min);
                                user_time[i].EndTime1 = start_hour * 60 + start_min;
                            }
                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("user_time[%d].EndTime1:%u\n", i,user_time[i].EndTime1);
                            #endif
                        }
                        if (MQTT_DATA_CMP_RET(ptr->string, "startTime2"))
                        {
                            user_time[i].StartTime2 = atoi(ptr->valuestring);
                            if(user_time[i].StartTime2)
                            {
                                sscanf(ptr->valuestring, "%d:%d", &start_hour, &start_min);
                                user_time[i].StartTime2 = start_hour * 60 + start_min;
                            }
                            else
                            {
                                user_time[i].StartTime2 = 0;
                            }
                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("user_time[%d].StartTime2:%u\n", i,user_time[i].StartTime2);
                            #endif
                        }
                        if (MQTT_DATA_CMP_RET(ptr->string, "endTime2"))
                        {
                            user_time[i].EndTime2 = atoi(ptr->valuestring);
                            if(user_time[i].EndTime2)
                            {
                                sscanf(ptr->valuestring, "%d:%d", &start_hour, &start_min);
                                user_time[i].EndTime2 = start_hour * 60 + start_min;
                            }
                            else
                            {
                                user_time[i].EndTime2 = 0;
                            }
                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("user_time[%d].EndTime2:%u\n", i,user_time[i].EndTime2);
                            #endif
                        }
                        if (MQTT_DATA_CMP_RET(ptr->string, "startTime3"))
                        {
                            user_time[i].StartTime3 = atoi(ptr->valuestring);
                            if(user_time[i].StartTime3)
                            {
                                sscanf(ptr->valuestring, "%d:%d", &start_hour, &start_min);
                                user_time[i].StartTime3 = start_hour * 60 + start_min;
                            }
                            else
                            {
                                user_time[i].StartTime3 = 0;
                            }
                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("user_time[%d].StartTime3:%u\n", i,user_time[i].StartTime3);
                            #endif
                        }
                        if (MQTT_DATA_CMP_RET(ptr->string, "endTime3"))
                        {
                            user_time[i].EndTime3 = atoi(ptr->valuestring);
                            if(user_time[i].EndTime3)
                            {
                                sscanf(ptr->valuestring, "%d:%d", &start_hour, &start_min);
                                user_time[i].EndTime3 = start_hour * 60 + start_min;
                            }
                            else
                            {
                                user_time[i].EndTime3 = 0;
                            }
                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("user_time[%d].EndTime3:%u\n", i,user_time[i].EndTime3);
                            #endif
                        }
                        if (MQTT_DATA_CMP_RET(ptr->string, "applyAllUsers"))
                        {
                            user_time[i].ApplyAllUsers = ptr->valueint;
                            
                            #if (DEV_TIME_STRATEGY_CUSTOMIZATION)//(DEVICE_TYPE == DEV_MCHINE)
                                if(user_time[i].ApplyAllUsers)
                                    Update_equipment_time = 1;
                            #endif
                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("user_time[%d].ApplyAllUsers:%u\n", i,user_time[i].ApplyAllUsers);
                            #endif
                        }
                    }
                }
            }
            #if (USER_TIME_DB_ENABLE)
                ret_staus = db_add_user_time(true, true, 0, user_time, cJSON_GetArraySize(m_data), user_times);           
                #if (DEV_TIME_STRATEGY_CUSTOMIZATION)//(DEVICE_TYPE == DEV_MCHINE)
                    if(Update_equipment_time)
                    {
                        // printf("Update_equipment_time \r\n");
                        Real_Time_detection = 10;
                    }                       
                #endif
            #endif
        #endif
        }
        else if ((memcmp("user_time_passage_group", table, strlen("user_time_passage_group")) == 0)) //用户时间策略关联表
        {
        #if (USER_TIME_DB_ENABLE) && (USER_DB_ENABLE)
            for (int i = 0; i < cJSON_GetArraySize(m_data); i++)
            {
                cJSON *item = cJSON_GetArrayItem(m_data, i);
                if(item != NULL)
                {
                    traverse_json(item, ptr)
                    {
                        if (MQTT_DATA_CMP_RET(ptr->string, "tpgID"))
                        {
                            user_data[i].TpgID[0] = ptr->valueint;
                        #if (MQTT_CMD_TABLES)
                            UM_DEBUG("#################### user_data[%d].tpgID[0]:%u\n", i, user_data[i].TpgID[0]);
                        #endif
                        }
                        if (MQTT_DATA_CMP_RET(ptr->string, "userID"))
                        {
                            user_data[i].user_id = ptr->valueint;
                            db_find_user(user_data[i].user_id, &user_data_tmp, users);
                        #if (MQTT_CMD_TABLES)
                            for(int i=0;i<8;i++)
                            {
                                UM_DEBUG("##################### user_data_tmp.tpgID[%d]:%d.\r\n", i, user_data_tmp.TpgID[i]);
                            }
                        #endif
                            user_data[i].m_start_time = user_data_tmp.m_start_time;
                            user_data[i].m_stop_time = user_data_tmp.m_stop_time;
                            user_data[i].disable = user_data_tmp.disable;
                            #if (MQTT_CMD_TABLES)
                                UM_DEBUG("user_data[%d].user_id:%u\n", i, user_data[i].user_id);
                            #endif
                        }
                    }   
                }   
            }
            ret_staus = db_add_user_time_passage_group(true, true, 0, user_data, cJSON_GetArraySize(m_data), users);
        #endif
        }
    }while(0);
    return ret_staus;
}
int cmd_tables_del(const char *table, cJSON *m_data, cJSON **reply_data)
{
    unused(reply_data);
    int ret_staus = MQTT_ERROR_OK;
    #if (CARD_DB_ENABLE)
    db_card_t card_tmp[10] = {0};
        #if (CARDS_CACHE_INDEX)
            extern cache_card_t *cards;
        #else
             #if (ENABLE_FILES_NOCACHE)
                extern cache_card_t *cards_buf;
            #else
                extern db_card_t *cards_buf;
            #endif
        #endif
    #endif
    #if (USER_DB_ENABLE)
    extern cache_buf_t *users;
    db_user_t user_data[10] = {0};
    #endif
    #if (USER_TIME_DB_ENABLE)
    extern cache_buf_t *user_times;
    db_user_t user_data_tmp = {0};
    db_user_time_t user_time[10] = {0};
    #endif
    // cJSON *data_obj = cJSON_GetObjectItem(m_data, "data");
    cJSON *ptr = NULL;
    // char *token;
    // int start_hour = 0;
    // int start_min = 0;
    // int end_hour = 0;
    // int end_min = 0;
    
    // uint8_t ret = ERROR_OK;
    #if (DEV_TIME_STRATEGY_CUSTOMIZATION) && (USER_TIME_DB_ENABLE)//(DEVICE_TYPE == DEV_MCHINE)
        int Update_equipment_time = 0;
    #endif
    do
    {
    #if (DEBUG)
        char *cjson_str = cJSON_PrintUnformatted(m_data);
        UM_DEBUG("------------------------m_data:%s\r\n", cjson_str);
        cJSON_free(cjson_str);
    #endif
        if (m_data == NULL || m_data->type != cJSON_Array)//清空卡表/用户表/时间策略表/事件记录表
        {
            #if (MQTT_CMD_TABLES)
                UM_DEBUG("cmd_tables_del json table failed.L-----%d\n", __LINE__);
            #endif
            if ((memcmp("time_passage_group", table, strlen("time_passage_group")) == 0))
            {
                #if (USER_TIME_DB_ENABLE)
                // db_del_all_user_time(user_time,user_times);
                ret_staus = db_del_Alluser_time(user_times);
                #if (DEV_TIME_STRATEGY_CUSTOMIZATION)//(DEVICE_TYPE == DEV_MCHINE)
                    Update_equipment_time = 1;
                #endif
                #endif
            }
            else if((memcmp("users", table, strlen("users")) == 0)) //用户表
            {
                #if (USER_DB_ENABLE)
                ret_staus = db_del_Alluser_data(users);
                // printf("cmd_tables_del users   ret_staus: %d\n", ret_staus);
                #endif
            }
            else if ((memcmp("cards", table, strlen("cards")) == 0)) //卡表
            {
                #if (CARD_DB_ENABLE)
                #if (CARDS_CACHE_INDEX) 
                ret_staus = db_del_Allcard_data(cards);
                #else
                ret_staus = db_del_Allcard_data(cards_buf);
                #endif
                
                #endif
            }
            else if ((memcmp("events", table, strlen("events")) == 0)) //事件记录表
            {
                #if /*(ENBALE_EVENT_LOG) ||*/ (ENBALE_EVENT_LOG_T)
                ret_staus = clean_event_log();
                #endif
            }
            else if ((memcmp("user_time_passage_group", table, strlen("user_time_passage_group")) == 0))
            {
                // 无时间策略关联表
            }
            else if ((memcmp("format", table, strlen("format")) == 0)) //格式化文件系统
            {
                
            }
        #if (USER_TIME_DB_ENABLE)    
            #if (DEV_TIME_STRATEGY_CUSTOMIZATION)//(DEVICE_TYPE == DEV_MCHINE)
                if(Update_equipment_time)
                {
                    // printf("Update_equipment_time \r\n");
                    Real_Time_detection = 10;
                }  
            #endif 
        #endif   
            break;
        }
        if ((memcmp("cards", table, strlen("cards")) == 0)) //卡表
        {
        #if (CARD_DB_ENABLE)
            for (int i = 0; i < cJSON_GetArraySize(m_data); i++)
            {
                cJSON *item = cJSON_GetArrayItem(m_data, i);
                if(item != NULL)
                {
                    traverse_json(item, ptr)
                    {
                        if (MQTT_DATA_CMP_RET(ptr->string, "CardNo"))
                        {
                            if (ptr->type == cJSON_Number)
                                card_tmp[i].card_no = (uint32_t)ptr->valuedouble;
                            #if (MQTT_CMD_TABLES)
                                printf("del  card_tmp[%d].card_no:%u\n", i, card_tmp[i].card_no);
                            #endif
                        }
                    }    
                }             
            }
            #if (CARDS_CACHE_INDEX)
            ret_staus = db_del_card_MQTT(false, true, 0, card_tmp, cJSON_GetArraySize(m_data), cards);
            #else
            ret_staus = db_del_card_MQTT(false, true, 0, card_tmp, cJSON_GetArraySize(m_data), cards_buf);
            #endif
        #endif
        }
        else if ((memcmp("users", table, strlen("users")) == 0)) //用户表
        {
            #if (USER_DB_ENABLE)
            for (int i = 0; i < cJSON_GetArraySize(m_data); i++)
            {
                cJSON *item = cJSON_GetArrayItem(m_data, i);
                if(item != NULL)
                {
                    traverse_json(item, ptr)
                    {
                        if (MQTT_DATA_CMP_RET(ptr->string, "userID"))
                        {
                            user_data[i].user_id = ptr->valueint;
                            #if (MQTT_CMD_TABLES)
                                printf("user_data[%d].user_id:%u\n", i, user_data[i].user_id);
                            #endif
                        }
                    }
                }  
            }
            ret_staus = db_del_user(false, true, 0, user_data, cJSON_GetArraySize(m_data), users);
            #endif
        }
        else if ((memcmp("time_passage_group", table, strlen("time_passage_group")) == 0)) //时间策略表
        {
        #if (USER_TIME_DB_ENABLE)
            #if (MQTT_CMD_TABLES)
            printf("delete time tables conut:%u.L-----%d\n", cJSON_GetArraySize(m_data), __LINE__);
            #endif
            for (int i = 0; i < cJSON_GetArraySize(m_data); i++)
            {
                cJSON *item = cJSON_GetArrayItem(m_data, i);
                if(item != NULL)
                {
                    traverse_json(item, ptr)
                    {
                        if (MQTT_DATA_CMP_RET(ptr->string, "tpgID"))
                        {
                            user_time[i].TpgID = ptr->valueint;
                            #if (MQTT_CMD_TABLES)
                                printf("user_time[%d].TpgID:%u.L-----%d\n", i, user_time[i].TpgID,__LINE__);
                            #endif
                            #if (DEV_TIME_STRATEGY_CUSTOMIZATION)//(DEVICE_TYPE == DEV_MCHINE)
                                Update_equipment_time = 1;
                            #endif
                        }                   
                    }
                }               
            }
            ret_staus = db_del_user_time(false, true, 0, user_time, cJSON_GetArraySize(m_data), user_times);
            #if (MQTT_CMD_TABLES)
            printf("ret_staus:%d\r\n", ret_staus);
            #endif
            if(ret_staus == ERROR_OK) // 删除用户时间策略关联
                db_del_user_time_passage_group_t(user_time, cJSON_GetArraySize(m_data), users);
            #if (DEV_TIME_STRATEGY_CUSTOMIZATION)//(DEVICE_TYPE == DEV_MCHINE)
                if(Update_equipment_time)
                {
                    #if (MQTT_CMD_TABLES)
                    printf("Update_equipment_time. \r\n");
                    #endif
                    Real_Time_detection = 10;
                }  
            #endif
        #endif
        }
        else if ((memcmp("user_time_passage_group", table, strlen("user_time_passage_group")) == 0)) //用户时间策略关联表
        {
            #if (USER_DB_ENABLE) && (USER_TIME_DB_ENABLE)
            for (int i = 0; i < cJSON_GetArraySize(m_data); i++)
            {
                cJSON *item = cJSON_GetArrayItem(m_data, i);
                if(item != NULL)
                {
                    traverse_json(item, ptr)
                    {
                        if (MQTT_DATA_CMP_RET(ptr->string, "tpgID"))
                        {
                            user_data[i].TpgID[0] = ptr->valueint;
                            #if (MQTT_CMD_TABLES)
                                printf("user_data[%d].tpgID[0]:%u\n", i, user_data[i].TpgID[0]);
                            #endif
                        }
                        if (MQTT_DATA_CMP_RET(ptr->string, "userID"))
                        {
                            user_data[i].user_id = ptr->valueint;
                            db_find_user(user_data[i].user_id, &user_data_tmp, users);
                            user_data[i].m_start_time = user_data_tmp.m_start_time;
                            user_data[i].m_stop_time = user_data_tmp.m_stop_time;
                            user_data[i].disable = user_data_tmp.disable;
                            #if (MQTT_CMD_TABLES)
                                printf("user_data[%d].user_id:%u\n", i, user_data[i].user_id);
                            #endif
                        }
                    }    
                }                
            }
            // printf("user_time_passage_group,size:%d, L-----%d\r\n", cJSON_GetArraySize(m_data),__LINE__);
            ret_staus = db_del_user_time_passage_group(false, true, 0, user_data, cJSON_GetArraySize(m_data), users);
            // printf("user_time_passage_group,ret_staus:%d, L-----%d\r\n", ret_staus,__LINE__);
            #endif
        }
    } while (0);

    // if(data_obj)
    //     cJSON_Delete(data_obj);
    return ret_staus;
}
int cmd_tables_get(const char *table, cJSON *m_data, cJSON **reply_data)
{
    unused(table);
    unused(m_data);
    unused(reply_data);
    int ret_staus = MQTT_ERROR_INVAILD_CMD;
    return ret_staus;
}
int cmd_params_get(const char *table, cJSON *m_data, cJSON **reply_data)
{
    unused(table);
    unused(m_data);
    unused(reply_data);
    int ret_staus = MQTT_ERROR_INVAILD_CMD;
    return ret_staus;
}
int cmd_params_put(const char *table, cJSON *m_data, cJSON **reply_data)
{
    unused(table);
    unused(m_data);
    unused(reply_data);
    int ret_staus = MQTT_ERROR_OK;
    bool s_save_config_flag = false;
    cJSON *item_obj = NULL;
    cJSON *commType_obj = NULL;
    cJSON *yunServer_obj = NULL;
    if (m_data == NULL)//
    {
        ret_staus = MQTT_ERROR_PARAM_FORBID; 
        #if (RECEIVE_DEBUG)
            UM_DEBUG("m_data is null.\r\n");
        #endif
        return ret_staus;
    }
    commType_obj = cJSON_GetObjectItem(m_data, "commType");
    if((commType_obj != NULL) && (commType_obj->valuestring != NULL) && (strlen(commType_obj->valuestring) > 0))
    {
        if(strcmp(commType_obj->valuestring,"TCP") == 0)
        {
            #if (RECEIVE_DEBUG)
                UM_DEBUG("commType:TCP\r\n");
            #endif
        }
        else if(strcmp(commType_obj->valuestring,"MQTT") == 0)
        {
            #if (RECEIVE_DEBUG)
                UM_DEBUG("commType:MQTT\r\n");
            #endif
        }
    }
    yunServer_obj = cJSON_GetObjectItem(m_data, "yunServer");
    if((yunServer_obj != NULL) && (yunServer_obj->valuestring != NULL) && (strlen(yunServer_obj->valuestring) > 0))
    {
        #if (RECEIVE_DEBUG)
            UM_DEBUG("yunServer_obj: %s\r\n", yunServer_obj->valuestring);
        #endif
        memset(g_syscfg.YunServer, 0, sizeof(g_syscfg.YunServer));
        memcpy(g_syscfg.YunServer, yunServer_obj->valuestring, strlen(yunServer_obj->valuestring));
    }
    item_obj = cJSON_GetObjectItem(m_data, "door1SupperPassword");
    if((item_obj != NULL) && (item_obj->valuestring != NULL) && (strlen(item_obj->valuestring) > 0))
    {
        #if (RECEIVE_DEBUG)
            UM_DEBUG("item_obj->valuestring is %s.L----%d\r\n", item_obj->valuestring, __LINE__);
        #endif
        g_syscfg.admin_password = atoi(item_obj->valuestring);
        #if (ENABLE_BLE_CLIENT)
        uint8_t pwd_data[6]={0x00};//{0x01,0xe2,0x40,0x00,0x00,0x00};
        memcpy_with_netorder(pwd_data+3, (uint8_t *)&g_syscfg.admin_password, 3);
        esp_log_buffer_hex(TAG, pwd_data, 6);
        ret_staus = ble_device_param_set(devSn, PS_MODIFY_PWD, pwd_data, 6);
        #endif
        s_save_config_flag = true;
    }
    item_obj = cJSON_GetObjectItem(m_data, "door1OpenDuration");
    if((item_obj != NULL) && (item_obj->valueint < 256))
    {
        #if (RECEIVE_DEBUG)
            UM_DEBUG("item_obj->valueint is %d.L----%d\r\n", item_obj->valueint, __LINE__);
        #endif
        g_syscfg.open_lock_time = item_obj->valueint;
        s_save_config_flag = true;
    }
    item_obj = cJSON_GetObjectItem(m_data, "door1SensorType");
    if((item_obj != NULL) && (item_obj->valueint < 3))
    {
        #if (RECEIVE_DEBUG)
            UM_DEBUG("item_obj->valueint is %d.L----%d\r\n", item_obj->valueint, __LINE__);
        #endif
        g_syscfg.door_sensor_mode = item_obj->valueint;
        s_save_config_flag = true;
    }
    item_obj = cJSON_GetObjectItem(m_data, "door1DetectorDuration");
    if((item_obj != NULL) && (item_obj->valueint < 256))
    {
        #if (RECEIVE_DEBUG)
            UM_DEBUG("item_obj->valueint is %d.L----%d\r\n", item_obj->valueint, __LINE__);
        #endif
        g_syscfg.door1DetectorDuration = item_obj->valueint;
        s_save_config_flag = true;
    }
    item_obj = cJSON_GetObjectItem(m_data, "door1RelayType");
    if((item_obj != NULL) && (item_obj->valueint < 2))
    {
        #if (RECEIVE_DEBUG)
            UM_DEBUG("item_obj->valueint is %d.L----%d\r\n", item_obj->valueint, __LINE__);
        #endif
        g_syscfg.gpio_relay_cfg = item_obj->valueint;
        s_save_config_flag = true;
    }
#if (ENABLE_ELEVATOR_FLOOR)
    item_obj = cJSON_GetObjectItem(m_data, "floor");
    if (item_obj != NULL)
    {
        int16_t floor_val = (int16_t)item_obj->valueint;
        UM_DEBUG("cmd_params_put: set floor %d\n", floor_val);
        elevator_floor_set_floor(floor_val);
    }
    item_obj = cJSON_GetObjectItem(m_data, "ref_pressure_hpa");
    if ((item_obj != NULL) && (item_obj->valuestring != NULL))
    {
        float ref_pressure = 0.0f;
        sscanf(item_obj->valuestring, "%f", &ref_pressure);
        UM_DEBUG("cmd_params_put: set ref_pressure %.2f\n", ref_pressure);
        elevator_floor_set_ref_pressure(ref_pressure);
    }
    item_obj = cJSON_GetObjectItem(m_data, "floor_height_m");
    if ((item_obj != NULL) && (item_obj->valuestring != NULL))
    {
        float floor_height = 0.0f;
        sscanf(item_obj->valuestring, "%f", &floor_height);
        UM_DEBUG("cmd_params_put: set floor_height %.2f\n", floor_height);
        elevator_floor_set_floor_height(floor_height);
    }
#if (ENABLE_BMI160)
    item_obj = cJSON_GetObjectItem(m_data, "bmi160_sw_int");
    if (item_obj != NULL)
    {
        uint32_t sw_count = (uint32_t)item_obj->valueint;
        UM_DEBUG("cmd_params_put: bmi160_sw_int %lu\n", (unsigned long)sw_count);
        bmi160_adapter_sw_int_test(sw_count);
    }
    item_obj = cJSON_GetObjectItem(m_data, "bmi160_gpio_loop");
    if (item_obj != NULL)
    {
        uint32_t loop_count = (uint32_t)item_obj->valueint;
        UM_DEBUG("cmd_params_put: bmi160_gpio_loop %lu\n", (unsigned long)loop_count);
        bmi160_adapter_gpio_loop_test(loop_count);
    }
#endif
#endif
    if(s_save_config_flag)
    {
        s_save_config_flag = false;
        um_set_cfun(0);
        tinysyscfg_savecfg(&g_syscfg);
        um_set_cfun(1);
    }
    return ret_staus;
}
//  device/doors/1/lock/status?value=on&time=5
int cmd_device_put(const char *table, cJSON *m_data, cJSON **reply_data)
{
    unused(table);
    unused(m_data);
    unused(reply_data);
    int ret_staus = MQTT_ERROR_OK;
    char tmp[64] = {};
    int door = 0;
    char lock_status[64] = {};
    char value[20] = {};
    char time[20] = {};
    char time_tmp[20] = {};
    int open_time = 0;
    do{
        #if (DEBUG)
            UM_DEBUG("table: %s\n", table);
        #endif
            int ret = um_sscanf_s(table, "%[^/]/%d%[^=]=%[^&]&%s",tmp,&door,lock_status,value,time);
            UM_DEBUG("ret:%d, cmd_device_put: *************************************\r\n", ret);
        #if (DEBUG)    
            UM_DEBUG("tmp: %s\n", tmp);
            UM_DEBUG("door: %d\n", door);
            UM_DEBUG("lock_staus: %s\n", lock_status);
            UM_DEBUG("value: %s\n", value);
            UM_DEBUG("time: %s\n", time);
            UM_DEBUG("cmd_device_put:*************************************\r\n");
        #endif
        // char status[64]={};
        // um_sscanf_s(table, "%[^/]/%s",tmp,status);
        // UM_DEBUG("tmp: %s\n", tmp);
        // UM_DEBUG("status: %s\n", status);
        // um_sscanf_s(status, "%[^=]=%[^&]&",lock_status,value);
        // UM_DEBUG("lock_staus: %s\n", lock_status);
        // UM_DEBUG("value: %s\n", value);
        #if 1//(DEBUG)
        soc_mem_info info = {0};
        uapi_mem_get_info(&info);
        UM_DEBUG("total: %u\n", info.total);
        UM_DEBUG("used: %u\n", info.used);
        UM_DEBUG("free: %u\n", info.free);
        UM_DEBUG("free_node_num: %u\n", info.free_node_num);
        UM_DEBUG("used_node_num: %u\n", info.used_node_num);
        UM_DEBUG("max_free_node_size: %u\n", info.max_free_node_size);
        UM_DEBUG("malloc_fail_count: %u\n", info.malloc_fail_count);
        UM_DEBUG("peek_size: %u\n", info.peek_size);
        #endif
        if(memcmp("openKeepOff", value, strlen("openKeepOff")) == 0) // 开启紧急常闭状态
        {
            db_dev_info_get()->normally_op_or_cl = Emergency_close_Instruction;
            um_set_cfun(0);
            tinysyscfg_savecfg(&g_syscfg);
            um_set_cfun(1);
            Mode_Led_lock(Emergency_close_Instruction);
        }
        else if(memcmp("closeKeepOff", value, strlen("closeKeepOff")) == 0)// 关闭紧急常闭状态
        {
            // ESP_LOGW(TAG, "db_dev_info_get()->normally_op_or_cl: %d\r\n", db_dev_info_get()->normally_op_or_cl);
            db_dev_info_get()->normally_op_or_cl = Normal_Instruction;
            um_set_cfun(0);
            tinysyscfg_savecfg(&g_syscfg);
            um_set_cfun(1);
        #if (USER_TIME_DB_ENABLE)
            Real_time_event(true);//xEventGroupSetBits(Real_Time_event_group, Real_Time_flag);
        #endif
        }
        if(memcmp("on", value, strlen("on")) == 0)
        {
            um_sscanf_s(time, "%[^=]=%d", time_tmp, &open_time);
            #if (DEBUG)
                UM_DEBUG("open_time %d, time_tmp:%s\n", open_time, time_tmp);
            #endif
            // if(state_ret == Normal_Instruction)
            {
                if(open_time == 0)
                {
                    open_time = db_dev_info_get()->open_lock_time;
                }
                Open_allow();
                relay_open(open_time);
                #if (ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                // fdb_event_log_append(EVENT_COMMOPENDOOR,0, 0);
                #endif
            }
        }
         if(memcmp("openKeepOn", value, strlen("openKeepOn")) == 0)// 开启门禁常开
        {
            db_dev_info_get()->normally_op_or_cl = Emergency_open_Instruction;//Open_Instruction;
            um_set_cfun(0);
            tinysyscfg_savecfg(&g_syscfg);
            um_set_cfun(1);
            Mode_Led_lock(Open_Instruction);
        }
        else if(memcmp("closeKeepOn", value, strlen("closeKeepOn")) == 0)// 关闭门禁常开
        {
            // ESP_LOGW(TAG, "db_dev_info_get()->normally_op_or_cl: %d\r\n", db_dev_info_get()->normally_op_or_cl);
            db_dev_info_get()->normally_op_or_cl = Normal_Instruction; 
            um_set_cfun(0);
            tinysyscfg_savecfg(&g_syscfg);
            um_set_cfun(1);
            Mode_Led_lock(Emergency_close_Instruction);//接收到关闭常闭命令后，先关门，再检查通行时间组
        #if (USER_TIME_DB_ENABLE)
            Real_time_event(true);//xEventGroupSetBits(Real_Time_event_group, Real_Time_flag);
        #endif
        }
        if(strstr(tmp, "reboot") != NULL)
        {
            #if (RECEIVE_DEBUG)
                printf("iotyun reboot.\r\n");
            #endif
            g_restart_flag = true;
        }
        else if(strstr(tmp, "heartbeat") != NULL)
        {
            #if (RECEIVE_DEBUG)
                printf("iotyun heartbeat.\r\n");
            #endif
            mqtt_send_alive();
            time_init_flag = 1;
        }
    }while(0);
    

    return ret_staus;
}
int cmd_device_get(const char *table, cJSON *m_data, cJSON **reply_data)
{
    unused(table);
    unused(m_data);
    unused(reply_data);
    int ret_staus = MQTT_ERROR_INVAILD_CMD;
    return ret_staus;
}
extern uint16_t g_exit_mode_timer_count;
int cmd_update_device(const char *table, cJSON *m_data, cJSON **reply_data)
{
    unused(table);
    unused(m_data);
    unused(reply_data);
    int ret_staus = MQTT_ERROR_PRAM;
    // cJSON *ptr = NULL;
    // printf("table:%s\n", table);
    static char url_str[256] = {};
    memset(url_str, 0, sizeof(url_str));
    if (m_data == NULL || m_data->type != cJSON_Object)
    {
        #if(DEBUG)
            UM_DEBUG("json table failed\n");
        #endif
        goto END;
    }

    cJSON* url = cJSON_GetObjectItem(m_data, "url");

    if (url != NULL && strlen(url->valuestring) > 0)
        ret_staus = MQTT_ERROR_OK;

    memset(http_url, 0, sizeof(http_url));
    memcpy(http_url, url->valuestring, strlen(url->valuestring));
    um_fota_upgrade(http_url);
    #if(DEBUG)
    UM_DEBUG("http_url:%s\n", http_url);
    #endif
    g_ota_flag = true;

    beep_open(1);
    //enter upgrade mode,delay disconnect time for upgrade
    db_dev_info_get()->is_enter_upgrade_mode = 1; 
    g_exit_mode_timer_count = 120*OPEN_LOCK_TIMER;
END:
    return ret_staus;
}
int cmd_update_ble(const char *table, cJSON *m_data, cJSON **reply_data)
{
    unused(table);
    unused(m_data);
    unused(reply_data);
    int ret_staus = MQTT_ERROR_INVAILD_CMD;
    return ret_staus;
}

#define COMM_SEND_QUEUE_NUMS 10
#define COMM_SEND_QUEUE_SIZE MQTT_BUFFER_SIZE_ENABLE
static osMessageQueueId_t s_comm_queue_msg_queue = NULL;
static osThreadId_t s_um_comm_queue_taskid = NULL;
int comm_event_parse(char *data, unsigned int len)
{
    if(data == NULL || len <= 0)
        return 0;
    cJSON *root_obj = NULL;
    cJSON *reply_data = cJSON_CreateObject();
    cJSON *operation = NULL;
    cJSON *resource = NULL;
    cJSON *commandid = NULL;
    cJSON *data_obj = NULL;
    unsigned int i;
    root_obj = cJSON_Parse(data);
    #if (RECEIVE_DEBUG)
        char *receiveData = NULL;
        receiveData = cJSON_PrintUnformatted(root_obj);
        UM_DEBUG("receive data = %s\r\n", receiveData);
        if(receiveData)
        cJSON_free((void *)receiveData); // 释放cJSON_Print()分配出来的内存空间   
    #endif
    
    if (_keep_alive_msg(data) == 0)
    {
        g_status->comm_connect = DEFAULT_SETTING_MQTT_MAXCONNECTTIMEOUT;
        g_receive_heart_flag = false;
        g_status->comm_heart_count = NET_HEART_TIMEOUT;
        // s_wifi_connect_flag = true;
        if (reply_data != NULL)              
            cJSON_Delete(reply_data);  
        if (root_obj != NULL)
            cJSON_Delete(root_obj);
        return 0;
    }
#if (RTC)
    if(mqtt_update_time(data) == 0)
    {
        if (reply_data != NULL)              
            cJSON_Delete(reply_data);  
        if (root_obj != NULL)
            cJSON_Delete(root_obj);
        return 0;
    }
#endif
#if (KEY != KEY_NONE)
    if (Online_pass_verify(data) == 0)
    {
        if (reply_data != NULL)              
            cJSON_Delete(reply_data);  
        if (root_obj != NULL)
            cJSON_Delete(root_obj);
        return 0;
    }
#endif    
    if (root_obj == NULL)//json解析失败
    {
        #if (RECEIVE_DEBUG)
            UM_DEBUG("recv failed,recv is no json data\n");
        #endif
        // send_reply(reply_data, "commands/result", -1, MQTT_ERROR_INVAILD_CMD);
        goto END;
    }
    operation = cJSON_GetObjectItem(root_obj, "operation");
    resource = cJSON_GetObjectItem(root_obj, "resource");
    data_obj = cJSON_GetObjectItem(root_obj, "data");
    commandid = cJSON_GetObjectItem(root_obj, "commandid");

    if (operation == NULL || resource == NULL || commandid == NULL)
    {
        #if(RECEIVE_DEBUG)
            UM_DEBUG("no operation or resource or commandid \n");
        #endif
        goto END;   
    }
    #if (DEBUG)
    UM_DEBUG("operation->valuestring: %s\n", operation->valuestring);
    UM_DEBUG("resource->valuestring: %s\n", resource->valuestring);
    #endif
#if 1
    for (i = 0; i < TABLESIZE(s_cmd_table); i++)
    {
        if ((memcmp(s_cmd_table[i].m_resource, resource->valuestring, strlen(s_cmd_table[i].m_resource)) == 0) && (strncasecmp(s_cmd_table[i].m_operation, operation->valuestring, strlen(s_cmd_table[i].m_operation)) == 0))
        {
            #if (DEBUG)
                UM_DEBUG("cmd:%d reply_data:%p\n", i, reply_data);
            #endif   
            memset(reply_resource, 0, sizeof(reply_resource));
           
            int ret = s_cmd_table[i].m_rec_proc(&resource->valuestring[strlen(s_cmd_table[i].m_resource)], data_obj, &reply_data);

            #if (DEBUG)
            char *sendData = NULL;
            sendData = cJSON_PrintUnformatted(reply_data); // 从cJSON对象中获取有格式的JSON对象
            UM_DEBUG("ret %d reply_data:%s\n", ret, sendData);
            if(sendData)
                cJSON_free(sendData);
            #endif

            if (ret == MQTT_ERROR_WAIT_RESULT)
            {
                // UM_DEBUG("wait resoult ! neen't answer now!\r\n");
                report_result_cmdid = commandid->valueint;
                break;
            }
            if (reply_resource[0] != 0)
            {
                send_reply(reply_data, reply_resource, commandid->valueint, ret);
            }
            else
            {
                if(ret == ERROR_MAX_COUNT)
                    ret = MQTT_ERROR_USER_FULL;
                else if(ret == ERROR_DB)
                    ret = MQTT_ERROR_WRITE_FAILD;
                else 
                    ret = MQTT_ERROR_OK;
                send_reply(reply_data, "commands/result", commandid->valueint, ret);
                
            }
            break;
        }  
    }
    if (i == TABLESIZE(s_cmd_table))
    {//没找到对应指令，先发送OK
        #if (RECEIVE_DEBUG)
            UM_DEBUG("no find.L-----%d\n", __LINE__);
        #endif
        send_reply(reply_data, "commands/result", commandid->valueint, MQTT_ERROR_INVAILD_CMD);
    }
#else
report_result_cmdid = commandid->valueint;
    send_reply(reply_data, "commands/result", commandid->valueint, MQTT_ERROR_OK);
    
#endif
END:
    if (reply_data != NULL)              
        cJSON_Delete(reply_data);        
    if (root_obj != NULL)
        cJSON_Delete(root_obj);
    return 0;
}
int32_t comm_queue_send(char *data)
{
    if(!s_comm_queue_msg_queue || !data ) {
        UM_DEBUG("comm_queue_send failed!");
        return -1;
    }
    if(osMessageQueuePut(s_comm_queue_msg_queue, (void*)data, 0, 500) != osOK) {
        return -1;
    }
    return 0;
}

bool g_set_gprs_connect = false;//
uint8_t tcp_connect_flag = 0;
extern int tcp_is_connected;         // TCP 0没连上，1连上了
void comm_connect_loop(void)
{
    um_cereg_state_t cereg;
    char server_ip[64] = {};
    char server_port [8] = {};
    do{
        while (1)
        {
            um_ril_get_cereg_state(&cereg);    
            // um_log_printf(3, "%d check \n", cereg.state);
            UM_DEBUG("%d check \n", cereg.state);
            g_status->cereg_state = cereg.state;
            osDelay(1000);
            if (cereg.state == UM_RIL_CEREG_REGISTERED_HOME || 
                cereg.state == UM_RIL_CEREG_REGISTERED_ROAMING)
            {
                um_ril_set_fast_sleep_info(UM_RIL_SET_FAST_SLEEP_SWITCH_ON, 2000);
                g_status->network = 1;
                um_sim_get_iccid(g_status->sim_number, sizeof(g_status->sim_number));
                // UM_DEBUG("g_status->sim_number:%s\r\n", g_status->sim_number);
                char rssi[16] = {0};
                char ber[16]  = {0};

                int ret = um_ril_get_csq(rssi, ber);
                if (ret == UM_ERR_OK) {
                    UM_DEBUG("   Success - RSSI: %s, BER: %s\n", rssi, ber);
                    g_status->rssi = atoi(rssi);
                } else {
                    UM_DEBUG("   Failed - Error code: %d\n", ret);
                    if (ret == UM_OC_ERR(UM_ERR_CODE_RIL_RADIO_ERROR)) {
                        UM_DEBUG("   Expected: No signal or radio not ready\n");
                    }
                }
                get_ipaddr();
                um_cops_info_t simOperators = {0};
                um_ril_get_cops(&simOperators);
                UM_DEBUG("mode:%d,format:%d,simOperators:%.16s\r\n",simOperators.mode, simOperators.format, simOperators.oper);
                g_status->simOperators = 1;
                // char *sdk_ver=NULL;
                // sdk_ver = um_oc_get_software_version();
                // UM_DEBUG(" sdk_ver: %s\n", sdk_ver);
                break;
            }
            else
                osDelay(2000);
        }
        ntp_test();
        osDelay(1000);
        g_set_gprs_connect = true;
        UM_DEBUG("######################\n       Connecting to central server. \r\n");
        // UM_DEBUG("cloude server address %s\n", db_dev_info_get()->YunServer);
        um_sscanf_s(db_dev_info_get()->YunServer, "%[^:]:%s", server_ip, server_port);
        #if (DEBUG)
        UM_DEBUG("server_ip: %s,server_port:%s \n", server_ip, server_port);
        #endif
        while (tcp_socket_init(/*SERVER_IP, SERVER_PORT*/server_ip, server_port) != 0)
        {
            if(++tcp_connect_flag > 5)
            break;
            osDelay(2000);
        }
        UM_DEBUG("tcp_socket_init is Success \n");
        do{
            int ret_status = get_connection_result();
            if (ret_status != 0)
                break;
            if (tcp_is_connected == 0)
            {
                tcp_socket_reconnect();
            }
            UM_DEBUG("get_connection_result is Success \n");
            g_status->comm_connect = DEFAULT_SETTING_MQTT_MAXCONNECTTIMEOUT;
            tcp_connect_flag = 0;
            TCP_SOCK(close)();
            // UM_DEBUG("g_status->comm_connect:%u \n", g_status->comm_connect);
            do                                                    
            {  
                if(g_set_gprs_connect && g_status->network)
                {
                    g_set_gprs_connect = false;
                    um_mqtt_init();
                    #if (DEBUG)
                    UM_DEBUG("%s -> um_mqtt_init    LINE: %d\n", __func__, __LINE__);
                    #endif
                }                                        
            #if(DEVICE_TYPE == DEV_MCHINE)
                if(g_syscfg.host_Or_reader_Mode)
            #endif
                {
                    #if (/*ENBALE_EVENT_LOG ||*/ ENBALE_EVENT_LOG_T)
                    // um_ril_indicate_release_conn();
                    osDelay(1000);
                    comm_get_once_log();
                    #endif
                }                                             
                osDelay(5000);
                #if (DEBUG)
                    UM_DEBUG("comm.c -> g_status->comm_connect:%d    LINE: %d\n",g_status->comm_connect, __LINE__);
                #endif
            } while (g_status->comm_connect);
            if((g_status->comm_connect == 0) && (g_status->network) && (!g_set_gprs_connect))
            {                                       
                #if (ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T) 
                    fdb_event_log_append(EVENT_NETWORK_DISCONNECT,REASON_MQTT_CONNECT_TIMEOUT, 0);//若事件类型为网络断连，则cardno值为reason字段
                    osDelay(2000);
                #endif
                #if (DEBUG)
                UM_DEBUG("mqtt_connect_timeout.  LINE: %d\n", __LINE__);
                #endif
                g_restart_flag = true;
            }
        }while(0);
        tcp_connect_flag++;
        if(tcp_connect_flag > 5)//20
        {
            #if (DEBUG)
            UM_DEBUG(TAG, "comm.c ---> tcp_connect_flag > 5    LINE: %d\n", __LINE__);
            #endif
            if(g_status->network)
            {
                um_ril_deactivate_pdp(1);
            }                                      
            g_restart_flag = true;  
        }
        osDelay(500); 
    }while(1);
}

/*
* 创建comm轮询任务
*/
static osThreadId_t s_um_comm_connect_taskid = NULL;
void comm_connect_init(void)
{
    osThreadAttr_t attr;
    memset(&attr, 0, sizeof(osThreadAttr_t));
    attr.name = "comm_connect_loop";
    attr.stack_size = 4096+4096;
    attr.priority = osPriorityNormal;
    s_um_comm_connect_taskid = osThreadNew((osThreadFunc_t)comm_connect_loop, 0, &attr);
    if(!s_um_comm_connect_taskid) {
                UM_DEBUG("creat s_um_comm_connect_taskid failed!");
                return ;
            }
    return;
}
static int32_t um_comm_queue_report_task_init(void)
{
    if (!s_comm_queue_msg_queue) {
        s_comm_queue_msg_queue = osMessageQueueNew(COMM_SEND_QUEUE_NUMS, COMM_SEND_QUEUE_SIZE, NULL);
        if(!s_comm_queue_msg_queue) {
            UM_DEBUG("creat s_comm_queue_msg_queue failed!\n");
            return -1;
        }
    }
    return 0;
}

static void comm_queue_rx_task(void *pvParameters)
{
    unused(pvParameters);
    // uint16_t length = 0;
    static char data[MQTT_BUFFER_SIZE_ENABLE] = {0};
    while (1)
    {
        // UM_DEBUG("g_status->g_mqtt_state:%d\n", g_status->g_mqtt_state);
        if(!g_status->g_mqtt_state)
        {
            osDelay(500);
            continue;
        }
        if (osMessageQueueGet(s_comm_queue_msg_queue, (void*)data, NULL, 1000/*osWaitForever*/) == osOK) {
            #if (RECEIVE_DEBUG)
            UM_DEBUG("comm_queue_rx_task---> len :%d, data:%s\r\n", strlen(data),data);
            #endif
            #if (ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
            // um_ril_indicate_release_conn();
            #endif
            comm_event_parse((char *)data, strlen(data));
            memset(data,0,sizeof(data));
            osDelay(100);
        }
    }
}
void comm_queue_init(void)
{
    int32_t ret = um_comm_queue_report_task_init();
    #if (DEBUG)
    UM_DEBUG("%s-----ret:%d", __func__, ret);
    #endif
    if(ret == 0)
    {
        if(!s_um_comm_queue_taskid) {
            #if (DEBUG)
            UM_DEBUG("%s-----s_um_comm_queue_taskid:%d", __func__, s_um_comm_queue_taskid);
            #endif
            osThreadAttr_t attr = {"s_um_comm_queue_task", 0, NULL, 0, NULL, 2048*4, osPriorityNormal, 0, 0};
            s_um_comm_queue_taskid = osThreadNew(comm_queue_rx_task, NULL, &attr);
            if(!s_um_comm_queue_taskid) {
                UM_DEBUG("creat s_um_comm_queue_task failed!");
                return ;
            }
        }
    }
    
    // comm_Send_Handle_g = xQueueCreate(COMM_SEND_QUEUE_NUMS, COMM_SEND_QUEUE_SIZE);
    // if(comm_Send_Handle_g == 0)
    // {
    //     #if(SEND_DEBUG)
    //     UM_DEBUG("comm_Send_Handle_g is 0\n");
    //     #endif
    //     // UM_DEBUG("comm_Send_Handle_g is 0! [L]---%u\r\n", __LINE__);
    // }
    
    // xTaskCreate(comm_queue_rx_task, "comm_queue_rx_task", 4096+4096, NULL,12, NULL);  //configMAX_PRIORITIES - 2
}

void comm_task_init(void)
{
    comm_queue_init();
    comm_connect_init();
}

