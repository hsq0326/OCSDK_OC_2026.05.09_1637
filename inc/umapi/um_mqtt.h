#ifndef __UM_MQTT_H__
#define __UM_MQTT_H__
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>


#define CMSIS_RTOS


#define MAX_MQTT_CLIENTS 6  // 最大支持6个客户端通道

#define MQTT_CONNECT_DEFAULT_PORT 1883
#define MAX_MQTT_CLIENT_ID_LEN 128
#define MAX_MQTT_HOST_LEN 128
#define MAX_MQTT_USERNAME_LEN 128
#define MAX_MQTT_PASSWORD_LEN 256
#define MAX_MQTT_TOPIC_LEN 256
#define MAX_MQTT_MSG_LEN 256
#define MAX_MQTT_SUBSCRIBE_TOPICS 12
#define MAX_MQTT_PUBLISH_TOPICS 3
#define MQTT_VERSION_3_1 3
#define MQTT_VERSION_3_1_1 4
#define MQTT_VERSION_5 5
#define MQTT_VERSION_DEFAULT MQTT_VERSION_3_1_1

typedef enum
{
    MQTT_ERR_OK = 0,                    // 操作成功
    MQTT_ERR_INVALID_PARAM = -1,        // 参数无效
    MQTT_ERR_MEMORY = -2,               // 内存分配失败
    MQTT_ERR_CONNECTION = -3,           // 连接失败
    MQTT_ERR_NOT_CONNECTED = -4,        // 未连接
    MQTT_ERR_TIMEOUT = -5,              // 操作超时
    MQTT_ERR_PROTOCOL = -6,             // 协议错误
    MQTT_ERR_INVALID_STATE = -7,        // 状态无效
    MQTT_ERR_NO_RESOURCE = -8,          // 资源不足
    MQTT_ERR_OPERATION_FAILED = -9,     // 操作失败
    MQTT_ERR_NO_MSG = -10,
    MQTT_ERR_UNKNOWN = -11              // 未知错误
} mqtt_err_t;

// 新增事件类型枚举
typedef enum
{
    MQTT_EVENT_CONNECT,
    MQTT_EVENT_DISCONNECT,
    MQTT_EVENT_PUBACK,
    MQTT_EVENT_SUBACK,
    MQTT_EVENT_PUBREC,
    MQTT_EVENT_PUBCOMP,
    MQTT_EVENT_PINGRESP,
    MQTT_EVENT_UNSUBACK,
    MQTT_EVENT_PUBNMI,
    MQTT_EVENT_PUBLISH,
    MQTT_EVENT_TIMEOUT,
    MQTT_EVENT_MSG,
    MQTT_EVENT_ERROR,
} mqtt_event_type_t;

typedef struct
{
    int type;
    union
    {
        struct
        {
            int rc; // ping
        } ping;
        struct
        {
            int rc; // 连接结果
            int code;
        } connect;
        struct
        {
            int mid;                    // 消息ID
            int qos_count;              // QoS值的数量
            int qos[MAX_MQTT_SUBSCRIBE_TOPICS];  // 每个主题的QoS值数组
        } suback;
        struct
        {
            int mid;    // 消息ID
            int dup;    // 重传标志
        } puback;
        struct
        {
            int mid;    // 消息ID
            int dup;    // 重传标志
        } pubrec;
        struct
        {
            int mid;    // 消息ID
            int dup;    // 重传标志
        } pubcomp;
        struct
        {
            int mid;    // 消息ID
        } unsuback;
        struct
        {
            int mid;    // 消息ID
        } timeout;
        struct
        {
            int cached;
            int mid;           // 消息ID
            int msg_len;       // 消息总长度
            const char* topic; // 主题（非缓存模式）
            int topic_len;   // 主题长度（非缓存模式）
            int payload_len;   // 负载长度（非缓存模式）
            const char* payload; // 负载内容（非缓存模式）
        } msg;
    };
}mqtt_event_msg_t;

// Message buffer structure
typedef struct mqtt_msg
{
    char* topic;
    char* payload;
    size_t topic_len;
    size_t payload_len;
    int mid;                    // Message ID
    int send_time;              // Last send time
    int retry_count;            // Current retry count
    int retain;                 // Retain flag
    int qos;                    // QoS level
    int dup;
    struct mqtt_msg* next;
} mqtt_msg_t;

// 新增回调函数类型定义
//typedef void (*mqtt_event_callback_t)(mqtt_event_type_t event_type, mqtt_event_msg_t* msg);
typedef void (*mqtt_report_fn)(mqtt_event_type_t event_type, mqtt_event_msg_t* msg, void*user);
/** client设置参数枚举，用于mqtt参数设置    */
typedef enum
{
    UM_MQTT_OPT_START = 0,
    UM_MQTT_OPT_CID = UM_MQTT_OPT_START,
    UM_MQTT_OPT_VERSION,
    UM_MQTT_OPT_DNS_PRIORITY,               /*!< MQTT dns解析优先级, 0(默认):使用全局优先级, 1:v4优先, 2:v6优先 */
    UM_MQTT_OPT_SSL_ENABLE,                 /*!< SSL开启，1：MQTTS，0：MQTT*/
    UM_MQTT_OPT_SSL_ID,                     /*!< SSL通道*/
    UM_MQTT_OPT_PING_CYCLE,                 /*!< 发送ping包的周期，单位:s*/
    UM_MQTT_OPT_PKT_TIMEOUT,                /*!< 发送超时，单位:s*/
    UM_MQTT_OPT_RETRY_TIMES,                /*!< 重传次数*/
    UM_MQTT_OPT_RECONN_MODE,                /*!< 重连模式，0:以固定间隔尝试重连，1:以上次重连间隔的2倍尝试重连*/
    UM_MQTT_OPT_RECONN_TIMES,               /*!< 重连次数*/
    UM_MQTT_OPT_RECONN_CYCLE,               /*!< 重连间隔，单位:s*/
    UM_MQTT_OPT_EVENT,                      /*!< 回调函数集合*/
    UM_MQTT_OPT_EVENT_CONNACK_CB,
    UM_MQTT_OPT_EVENT_PUBLISH_CB,
    UM_MQTT_OPT_EVENT_PUBACK_CB,
    UM_MQTT_OPT_EVENT_PUBREC_CB,
    UM_MQTT_OPT_EVENT_PUBREL_CB,
    UM_MQTT_OPT_EVENT_PUBCOMP_CB,
    UM_MQTT_OPT_EVENT_SUBACK_CB,
    UM_MQTT_OPT_EVENT_UNSUBACK_CB,
    UM_MQTT_OPT_EVENT_PINGRESP_CB,
    UM_MQTT_OPT_EVENT_TIMEOUT_CB,
    UM_MQTT_OPT_END,
} um_mqtt_option_e;

typedef enum
{
    MQTT_STATE_CONNECTING = 1,   /*!< 连接中*/
    MQTT_STATE_CONNECTED,    /*!< 已连接*/
    MQTT_STATE_DISCONNECTED, /*!< 连接断开*/
    //   MQTT_STATE_RECONNECTING,  /*!< 重连中*/
} mqtt_state_e;


typedef enum
{
    MQTT_CONN_STATE_SUCCESS = 0,         /*!< 连接成功*/
    MQTT_CONN_STATE_RECONNECTING,        /*!< 正在重连*/
    MQTT_CONN_STATE_CLIENT_SHUTDOWN,     /*!< client断开*/
    MQTT_CONN_STATE_SERVER_REJECED,      /*!< server拒绝*/
    MQTT_CONN_STATE_SERVER_SHUTDOWN,     /*!< server断开*/
    MQTT_CONN_STATE_PING_TIMEOUT,        /*!< ping超时*/
    MQTT_CONN_STATE_NET_ERR,             /*!< 网络异常*/
    MQTT_CONN_STATE_UNKNOWN_ERR = 255,   /*!< 未知错误*/
} cm_mqtt_conn_state_e;



typedef struct
{
    unsigned short hostport;
    int reconnect_interval_ms;
    size_t thread_stack_size;
    const char* ca_cert;
    const char* client_cert;
    const char* client_key;
    const char* hostname;
    const char* clientid;
    const char* username;
    const char* password;
    const char* will_topic;
    const char* will_message;
    int version;
    int will_message_len;
    char will_flag;
    char will_qos;
    char will_retain;
    char clean_session;
    char conn_flags;
    char ssl_enable;
    unsigned short keepalive;
    int max_retry_count;    // Maximum retry count
    int retry_timeout;      // Retry timeout in seconds
    int ping_interval;  //60~86400
    int reconn_mode;    //0:固定间隔重连，1:以上次重连间隔的2倍尝试重连
    int reconn_times;   //重连次数
    int reconn_interval;
    int cached;
    int pdp_cid;
    int ssl_id;
} mqtt_option_t;

/**
 * @brief open mqtt
 *
 * @param [in] fn              事件回调函数
 * @param [in] user_data       用户数据指针，回调函数 fn 中 参数user就是 user_data
 * @param [in] ssl_enable      ssl 是否使能，1: 使能 0: 未使能
 * @note 
 * @return 小于0 时失败，其他表示 handle 值（成功）。
 */
int um_mqtt_open(mqtt_report_fn fn, void* user_data, int ssl_enable);

/**
 * @brief 连接 mqtt
 *
 * @param [in] handle         um_mqtt_open 中返回的句柄
 * @param [in] opt            连接的参数，包括域名，账号，密码等
 * @note 
 * @return 0: 成功,其他: 失败 见 mqtt_err_t。
 */
int um_mqtt_connect(int handle, mqtt_option_t* opt);

/**
 * @brief 发布 mqtt topic
 *
 * @param [in] handle         um_mqtt_open 中返回的句柄
 * @param [in] topic          主题
 * @param [in] payload        发布的内容
 * @param [in] payload_len    发布的内容长度
 * @param [in] publish_flags  发布的flag ;
                              dup = (publish_flags >> 3) & 0x01; 
                              qos = (publish_flags >> 1) & 0x03;
                              retain = (publish_flags & 0x01);
 * @note 
 * @return >=0: 成功,其他: 失败。
 */
int um_mqtt_publish(int handle, const char* topic, const char* payload, int payload_len, char publish_flags);

/**
 * @brief 订阅 mqtt topic
 *
 * @param [in] handle         um_mqtt_open 中返回的句柄
 * @param [in] topic          主题数组，支持多个主题
 * @param [in] qos            qos数组, 每个主题对应的qos
 * @param [in] count          主题数量
 * @note 
 * @return >=0: 成功,其他: 失败。
 */
int um_mqtt_subscribe(int handle, const char* topic[], const char qos[], int count);

/**
 * @brief 取消订阅 mqtt topic
 *
 * @param [in] handle         um_mqtt_open 中返回的句柄
 * @param [in] topic          主题数组，支持多个主题
 * @param [in] count          主题数量
 * @note 
 * @return >=0: 成功,其他: 失败。
 */
int um_mqtt_unsubscribe(int handle, const char* topic[], int  count);

/**
 * @brief 断开 mqtt 连接
 *
 * @param [in] handle         um_mqtt_open 中返回的句柄
 * @note 
 * @return 0: 成功,其他: 失败 见 mqtt_err_t。
 */
int um_mqtt_disconnect(int handle);

/**
 * @brief 关闭 mqtt 客户端
 *
 * @param [in] handle         um_mqtt_open 中返回的句柄
 * @note 
 * @return 0: 成功,其他: 失败 见 mqtt_err_t。
 */
int um_mqtt_close(int handle);

/**
 * @brief 关闭 mqtt 客户端
 *
 * @param [in] handle         um_mqtt_open 中返回的句柄
 * @param [out] state         见 mqtt_state_e
 * @note 
 * @return 0: 成功,其他: 失败 见 mqtt_err_t。
 */
int um_mqtt_get_state(int handle, int *state);

/**
 * @brief 检查 ip 类型
 *
 * @param [in] ip
 * @note 
 * @return -1: 无法识别, 0: 合法的 IPv4 地址  2: 合法的 IPv6 地址 3: 域名（非 IP）。
 */
int at_mqtt_check_ip_type(const char *ip);

void free_message(mqtt_msg_t* msg);
#endif
