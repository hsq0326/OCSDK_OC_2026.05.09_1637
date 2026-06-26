#ifndef __UM_HTTP_H__
#define __UM_HTTP_H__
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/* 公共常量定义 */
#define HTTP_MAX_HOST_LENGTH 128
#define HTTP_MAX_PATH_LENGTH 128

/**HTTP默认端口*/
#define HTTP_DEFAULT_PORT   80

/**HTTPS默认端口*/
#define HTTPS_DEFAULT_PORT 443

/**HTTP可创建实例个数*/
#define MAX_HTTP_CLIENT_INSTANCES 5

/**HTTP连接超时最大时间*/
#define HTTPCLIENT_CONNECT_TIMEOUT_MAXTIME        180

/**HTTP请求响应超时最大时间*/
#define HTTPCLIENT_WAITRSP_TIMEOUT_MAXTIME        60

/**HTTP连接超时默认时间*/
#define HTTPCLIENT_CONNECT_TIMEOUT_DEFAULT        60

/**HTTP请求响应超时默认时间*/
#define HTTPCLIENT_WAITRSP_TIMEOUT_DEFAULT        0

/**HTTP等待输入超时最大时间*/
#define HTTPCLIENT_WAITINPUT_TIMEOUT_MAXTIME 180

/**HTTP等待输入超时默认时间*/
#define HTTPCLIENT_WAITINPUT_TIMEOUT_DEFAULT 10

/**HTTP缓存大小相关定义*/
#define HTTP_DATA_CACHED_LEN_DEFAULT 4096
#define HTTP_DATA_CACHED_LEN_MIN 1
#define HTTP_DATA_CACHED_LEN_MAX 8192

/**HTTP分片相关定义*/
#define HTTP_FRAGMENT_SIZE_MAX 1024
#define HTTP_FRAGMENT_INTERVAL_MAX 2000 //ms

#define HTTP_CONTENT_MAX_LEN 4096
#define HTTP_REQUESTPATH_MAX_LEN 4096

#define HTTP_HEADER_BUFFER_SIZE 4096
#define HTTP_SPECIFIC_HEADER_MAX_LEN 4096
#define HTTP_CUSTOM_HEADER_MAX_LEN 1024
/**HTTP请求类型*/
typedef enum {
    HTTPCLIENT_REQUEST_NONE = 0,
    HTTPCLIENT_REQUEST_GET,
    HTTPCLIENT_REQUEST_POST,
    HTTPCLIENT_REQUEST_PUT,
    HTTPCLIENT_REQUEST_DELETE,
    HTTPCLIENT_REQUEST_HEAD,
    HTTPCLIENT_REQUEST_MAX
} um_httpclient_request_type_e;

/**HTTP异常状态码*/
typedef enum{
    UM_HTTP_EVENT_CODE_DNS_FAIL=1,                      /*!< DNS解析失败 */
    UM_HTTP_EVENT_CODE_CONNECT_FAIL,                    /*!< 连接服务器失败 */
    UM_HTTP_EVENT_CODE_CONNECT_TIMEOUT,                 /*!< 连接超时 */
    UM_HTTP_EVENT_CODE_SSL_CONNECT_FAIL,                /*!< SSL握手失败 */
    UM_HTTP_EVENT_CODE_CONNECT_BREAK,                   /*!< 连接异常断开 */
    UM_HTTP_EVENT_CODE_WAITRSP_TIMEOUT,                 /*!< 等待响应超时 */
    UM_HTTP_EVENT_CODE_DATA_PARSE_FAIL,                 /*!< 数据解析失败 */
    UM_HTTP_EVENT_CODE_CACHR_NOT_ENOUGH,                /*!< 缓存空间不足 */
    UM_HTTP_EVENT_CODE_DATA_DROP,                       /*!< 数据丢包 */
    UM_HTTP_EVENT_CODE_WRITE_FILE_FAIL,                 /*!< 写文件失败 */
    UM_HTTP_EVENT_CODE_UNKNOWN=255,                     /*!< 未知错误 */
}um_httpclient_error_event_e;

/**HTTP结果码*/
typedef enum{
    UM_HTTP_RET_CODE_OK = 0,                            /*!< 成功 */
    UM_HTTP_RET_CODE_OPERATION_NOT_ALLOWED = 3,         /*!< 操作不被允许 3 */
    UM_HTTP_RET_CODE_MALLOC_FAIL = 23,                  /*!< 内存分配失败 23 */
    UM_HTTP_RET_CODE_PARAM_ERROR = 50,                  /*!< 参数错误 50 */
    UM_HTTP_RET_CODE_UNKNOWN_ERROR = 650,               /*!< 未知错误 650 */
    UM_HTTP_RET_CODE_NO_MORE_FREE_CLIENT = 651,         /*!< 没有空闲客户端 651 */
    UM_HTTP_RET_CODE_CLIENT_NOT_CREATE = 652,           /*!< 客户端未创建 652 */
    UM_HTTP_RET_CODE_CLIENT_IS_BUSY = 653,              /*!< 客户端忙 653 */
    UM_HTTP_RET_CODE_URL_PARSE_FAIL = 654,              /*!< URL解析失败 654 */
    UM_HTTP_RET_CODE_SSL_NOT_ENABLE = 655,              /*!< SSL未使能 655 */
    UM_HTTP_RET_CODE_CONNECT_FAIL = 656,                /*!< 连接失败 656 */
    UM_HTTP_RET_CODE_SEND_DATA_FAIL = 657,              /*!< 数据发送失败 657 */
    UM_HTTP_RET_CODE_OPEN_FILE_FAIL = 658,              /*!< 打开文件失败 658 */
    UM_HTTP_RET_CODE_CLIENT_NOT_CONNECTED = 659,         /*!< 客户端未连接 659 */
    UM_HTTP_RET_CODE_CONTENT_TOO_LARGE = 660,            /*!< 消息体过大 660 */
    UM_HTTP_RET_CODE_SSL_NOT_SUPPORTED = 661,            /*!< SSL未在编译时启用 661 */
    UM_HTTP_RET_CODE_SSL_CERT_ERROR = 662,               /*!< SSL证书错误 662 */
    UM_HTTP_RET_CODE_DNS_RESOLVER_FAIL,                  /*!< DNS解析失败 */
} um_httpclient_ret_code_e;

/**HTTP客户端状态*/
typedef enum {
    UM_HTTPSTAT_CLOSED,       /*!< 连接已关闭 */
    UM_HTTPSTAT_CONNECTING,   /*!< 正在连接 */
    UM_HTTPSTAT_CONNECTED,    /*!< 已连接 */
    UM_HTTPSTAT_RECEDATA,     /*!< 正在接收数据 */
    UM_HTTPSTAT_RECV_START,    /*!< 接收数据开始 */
    UM_HTTPSTAT_INVALID       /*!< 无效状态 */
}um_http_status_e;

/**HTTP回调事件*/
typedef enum{
    UM_HTTP_CALLBACK_EVENT_CONNECT_SUCCESS_IND,      /*!<连接成功事件 */
    UM_HTTP_CALLBACK_EVENT_REQ_START_SUCC_IND,        /*!< 请求启动成功事件 */
    UM_HTTP_CALLBACK_EVENT_RSP_HEADER_IND,              /*!< 接收到报头事件 */
    UM_HTTP_CALLBACK_EVENT_RSP_CONTENT_IND,             /*!< 接收到消息体事件 */
    UM_HTTP_CALLBACK_EVENT_RSP_END_IND,                 /*!< 请求响应结束事件 */
    UM_HTTP_CALLBACK_EVENT_ERROR_IND,                   /*!< 请求失败事件 */
    UM_HTTP_CALLBACK_EVENT_CONNECT_CLOSE_IND,           /*!< 连接关闭事件 */
}um_httpclient_callback_event_e;

/* 不透明的HTTP客户端句柄定义 */
typedef int32_t http_id_t;  // HTTP客户端句柄ID

/**HTTP基本配置结构体*/
typedef struct {
    uint8_t ssl_enable;             /*!< 是否使用HTTPS */
    int32_t ssl_id;                 /*!< ssl 索引号 */
    uint8_t cid;                    /*!< PDP索引 */
    uint8_t conn_timeout;           /*!< 连接超时时间 */
    uint8_t rsp_timeout;            /*!< 响应超时时间 */
    uint8_t dns_priority;           /*!< dns解析优先级 0：使用全局优先级。1：v4优先。2：v6优先 */
}um_httpclient_cfg_t;

/**HTTP响应头回调参数*/
typedef struct {
    uint16_t response_code;         /*!< 响应状态码 */
    uint16_t response_header_len;   /*!< 响应头长度 */
    const uint8_t *response_header; /*!< 响应头数据 */
}um_httpclient_callback_rsp_header_param_t;

/**HTTP响应内容回调参数*/
typedef struct {
    uint32_t total_len;             /*!< 数据总长度（chunked模式时为0） */
    uint32_t sum_len;               /*!< 已接收长度 */
    uint32_t current_len;           /*!< 当前包长度 */
    const uint8_t *response_content;/*!< 数据 */
}um_httpclient_callback_rsp_content_param_t;

/**HTTP同步接口输入参数*/
typedef struct {
    um_httpclient_request_type_e method;    /*!< 请求类型 */
    const uint8_t *path;                    /*!< 请求路径 */
    uint32_t content_length;                /*!< 数据长度 */
    uint8_t *content;                       /*!< 数据 */
}um_httpclient_sync_param_t;

/**HTTP同步接口响应数据*/
typedef struct {
    uint32_t response_code;                 /*!< 请求成功时的响应结果码 */
    uint32_t response_header_len;           /*!< 响应报头长度 */
    uint32_t response_content_len;          /*!< 响应消息体长度 */
    uint8_t *response_header;               /*!< 响应报头（内部分配空间，使用完后可调用um_httpclient_sync_free_data释放） */
    uint8_t *response_content;              /*!< 响应消息体（内部分配空间，使用完后可调用um_httpclient_sync_free_data释放） */
}um_httpclient_sync_response_t;

/* 回调函数类型定义 */
typedef void (*um_httpclient_event_callback_func)(http_id_t client_id, 
                                                 um_httpclient_callback_event_e event, 
                                                 void *param);

/* ========== HTTP客户端核心功能接口 ========== */

/**
 * @brief 创建HTTP客户端实例（不建立连接）
 *
 * @param [in] callback        事件回调函数
 * @param [out] client_id      返回的HTTP客户端ID
 *
 * @return um_httpclient_ret_code_e 结果码
 */
um_httpclient_ret_code_e um_httpclient_create(um_httpclient_event_callback_func callback,http_id_t *client_id);

/**
 * @brief 连接到HTTP服务器
 *
 * @param [in] client_id        客户端实例句柄
 * @param [in] url             http/https+host:port
 *
 * @return 见um_httpclient_ret_code_e
*/
um_httpclient_ret_code_e um_httpclient_connect(http_id_t client_id, const char *url);

/**
 * @brief 删除HTTP客户端实例
 *
 * @param [in] handle           客户端实例句柄
 *
 * @return 见um_httpclient_ret_code_e
 */
um_httpclient_ret_code_e um_httpclient_delete(http_id_t client_id);

/**
 * @brief 终止HTTP请求但保留实例
 *
 * @param [in] handle           客户端实例句柄
 *
 * @return 见um_httpclient_ret_code_e
 */
um_httpclient_ret_code_e um_httpclient_terminate(http_id_t client_id);

/**
 * @brief 设置HTTP客户端基本配置
 *
 * @param [in] handle          客户端实例句柄
 * @param [in] cfg             基本配置参数
 *
 * @return 见um_httpclient_ret_code_e
 */
um_httpclient_ret_code_e um_httpclient_config_set(http_id_t client_id, const um_httpclient_cfg_t *cfg);


/* ========== HTTP报头相关接口 ========== */

/**
 * @brief 设置自定义HTTP通用报头
 *
 * @param [in] client_id           客户端实例句柄
 * @param [in] header           通用报头内容
 * @param [in] header_len       通用报头长度
 *
 * @return 见um_httpclient_ret_code_e
 */
um_httpclient_ret_code_e um_httpclient_custom_header_set(http_id_t client_id, uint8_t *header, uint16_t header_len);

/**
 * @brief 释放自定义HTTP通用报头
 *
 * @param [in] handle           客户端实例句柄
 *
 * @return 见um_httpclient_ret_code_e
 */
um_httpclient_ret_code_e um_httpclient_custom_header_free(http_id_t client_id);

/**
 *
 * @param [in] client_id             客户端实例句柄
 * @return 字符串格式的HTTP报头，使用完需手动释放
 */
char* um_httpclient_custom_header_get(http_id_t client_id, int32_t *h_len);


/**
 * @brief 设置自定义HTTP特定报头
 *
 * @param [in] client_id           客户端实例句柄
 * @param [in] header           特定报头内容
 * @param [in] header_len       特定报头长度
 *
 * @return 见um_httpclient_ret_code_e
 */
um_httpclient_ret_code_e um_httpclient_specific_header_set(http_id_t client_id, uint8_t *header, uint16_t header_len, bool input_finished);

/**
 *
 * @param [in] client_id             客户端实例句柄
 * @return 字符串格式的HTTP报头，使用完需手动释放
 */
char* um_httpclient_specific_header_get(http_id_t client_id, int32_t *s_len);
/**
 * @brief 释放自定义HTTP特定报头
 *
 * @param [in] handle           客户端实例句柄
 *
 * @return 见um_httpclient_ret_code_e
 */
um_httpclient_ret_code_e um_httpclient_specific_header_free(http_id_t client_id);

/* ========== URL编码相关接口 ========== */


/**
 * @brief uri编码(不对字母数字以及-_.!~*'();/?:@&=+$,#进行编码)
 *
 * @param [in] src          原始数据
 * @param [in] len          原始数据长度
 *
 * @return 编码数据/NULL 失败
 *
 * @details uri编码，不对字母数字以及-_.!~*'();/?:@&=+$,#进行编码，返回值为内部分配空间使用完后，需自行释放。不支持中文域名解析。
 */
uint8_t* um_httpclient_uri_encode(const uint8_t *src, const uint32_t len);


/* ========== HTTP请求相关接口 ========== */

/**
 * @brief 开始HTTP请求
 *
 * @param [in] client_id           客户端实例句柄
 * @param [in] method           请求方法
 * @param [in] path             请求路径
 * @param [in] chunked          是否使用chunked传输
 * @param [in] content_length   内容长度
 *
 * @return 见um_httpclient_ret_code_e
 */
um_httpclient_ret_code_e um_httpclient_request_start(http_id_t client_id, 
    um_httpclient_request_type_e method, const uint8_t *path);

/**
 * @brief 发送消息体
 *
 * @param [in] client_id           客户端实例句柄
 * @param [in] content          消息体内容
 * @param [in] content_len      消息体长度
 * @param [in] input_finished   是否结束输入
 *
 * @return 见um_httpclient_ret_code_e
 *
 * @details 发送消息体，执行request_start_func回调后可使用。 \n
 *          单次保存content长度为4096，如果超过4096可多次调用接口，注意多次输入input_finished标志位
 */
um_httpclient_ret_code_e um_httpclient_request_content_send(http_id_t client_id, const uint8_t *content, uint32_t content_len, bool input_finished);

/**
* @brief 获取消息体
* @param [in] client_id 客户端实例句柄
 */
char *um_httpclient_request_content_get(http_id_t client_id);

um_httpclient_ret_code_e um_httpclient_request_content_free(http_id_t client_id);


/* ========== HTTP响应处理相关接口 ========== */

/**
 * @brief 获取响应结果码
 *
 * @param [in] client_id        客户端ID
 *
 * @return -1 失败/其他 结果码
 */
int32_t um_httpclient_get_response_code(http_id_t client_id);

/**
 * @brief 解析报头
 *
 * @param [in] header           需解析的报头
 * @param [in] header_len       报头长度
 * @param [in] key              需要找到的字段key
 * @param [out] value           需要找到的字段数据
 *
 * @return 解析到的数据长度
 *
 * @details 解析报头，用于解析接收到的报头，按键值对进行解析，输入相应key，返回对应value，
 * value输出的为header中的指针位置，未单独分配空间。
 */
uint32_t um_httpclient_parse_header(const uint8_t *header, uint32_t header_len, const uint8_t *key, uint8_t **value);


/* ========== HTTP客户端信息访问接口 ========== */

/**
 * @brief 获取HTTP客户端状态
 *
 * @param [in] client_id           客户端实例句柄
 *
 * @return um_http_status_e        HTTP客户端状态
 */
um_http_status_e um_httpclient_get_status(http_id_t client_id);


/**
 * @brief 解析URL
 *
 * @param [in] input            URL
 * @param [out] host_out        主机名
 * @param [out] path_out        路径
 * @param [out] port_out        端口
 * @param [out] is_ssl_out      URL是否是https
 * @param [out] is_ipv6_out     URL是否是IPv6
 * @note 传入的url如果是ipv6地址要包含[]，解析出来的host_out如果是ipv6是话会将[]去掉
 * @return 见um_httpclient_ret_code_e
 */
um_httpclient_ret_code_e um_httpclient_url_parse(const char *input, char **host_out, char **path_out,  int *port_out, bool *is_ssl_out, bool *is_ipv6_out);

/**
 * @brief 设置连接超时时间
 *
 * @param [in] client_id           客户端实例句柄
 * @param [in] timeout           超时时间（秒）
 *
 * @return 见um_httpclient_ret_code_e
 */
um_httpclient_ret_code_e um_httpclient_conn_timeout_set(http_id_t client_id, int32_t timeout);

um_httpclient_ret_code_e um_httpclient_rsp_timeout_set(http_id_t client_id, int32_t timeout);

um_httpclient_ret_code_e um_httpclient_ssl_set(http_id_t client_id, bool ssl_enable, int32_t ssl_id);

um_httpclient_ret_code_e um_httpclient_cid_set(http_id_t client_id, uint8_t cid);
#endif
