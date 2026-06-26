#ifndef _INCLUDE_OPENCPU_UM_SSL_H_
#define _INCLUDE_OPENCPU_UM_SSL_H_
#include "errcode.h"
#include "nv_common.h"


#define UM_SSL_ID_NUM_MAX   (4)
#define SSL_CERT_DIR      "cm_cert_"
#define SSL_KEY_DIR       "cm_key_"
#define SSL_PSK_DIR       "cm_psk_"
#define SSL_CONTEXT_ID_MAX                       UM_SSL_ID_NUM_MAX - 1
enum {
    UM_SSL_RET_OK = 0,
    UM_SSL_RET_ERROR = -100,
    UM_SSL_RET_MEM_ALLOC_ERROR,
    UM_SSL_RET_FS_OPEN_ERROR,
    UM_SSL_RET_FS_READ_ERROR,
    UM_SSL_RET_INVALID_PARAM,
    UM_SSL_RET_MAX = 0xffffffff
};

typedef enum {
    TLS_VERIFY_NONE = 0,       // 不验证证书
    TLS_VERIFY_SERVER_ONLY,    // 仅验证服务端证书
    TLS_VERIFY_MUTUAL,          // 双向验证
    TLS_VERIFY_MAX = 0xffffffff
} UM_TLS_VERIFY_MODE_E;

typedef enum {
    TLS_VERSION_1_2 = 0,       // TLS 1.2
    TLS_VERSION_1_3,           // TLS 1.3
    TLS_VERSION_ALL = 0xFF,
    TLS_VERSION_MAX = 0xffffffff
} UM_TLS_VERSION_E;

typedef enum {
    TLS_DATA_ASCII = 0,
    TLS_DATA_HEX,
    TLS_DATA_ESCAPE,        // default
    TLS_DATA_TYPE_MAX = 0xffffffff
} UM_TLS_DATA_FORMAT_E;

typedef enum {
    TLS_PARAM_VERIFY_MODE = 0,                            //验证方式
    TLS_PARAM_HANDSHAKE_TIMEOUT,                          //握手超时时间
    TLS_PARAM_SESSION_RESUME_ENABLE,                      //会话恢复
    TLS_PARAM_SNI_ENABLE,                                 //SNI扩展
    TLS_PARAM_TLS_VERSION,                                //TLS版本控制
    TLS_PARAM_CA_CERT,                                    //CA证书
    TLS_PARAM_CA_CERT_NAME,
    TLS_PARAM_CLIENT_CERT,                                //客户端证书
    TLS_PARAM_CLIENT_CERT_NAME,
    TLS_PARAM_CLIENT_KEY,                                 //客户端密钥
    TLS_PARAM_CLIENT_KEY_NAME,
    TLS_PARAM_CLIENT_CIPHERSUITE,
    TLS_PARAM_CLIENT_IGNOREVERIFY,
    TLS_PARAM_CLIENT_IGNORESTAMP,
    TLS_PARAM_INPUT_FORMAT,
    TLS_PARAM_MAX = 0xffffffff
} UM_TLS_PARAM_TYPE_E;

typedef struct {
    // 基础参数
    UM_TLS_VERIFY_MODE_E verify_mode;               // 验证方式
    uint32_t handshake_timeout;                     // 握手超时时间（毫秒）

    // 功能开关
    uint8_t session_resume_enable;                  // 会话恢复功能
    uint8_t sni_enable;                             // SNI扩展功能

    uint8_t input_format;                          // 输入数据格式（ASCII:0; HEX:1, 带转义string:2）
    // 版本控制
    UM_TLS_VERSION_E tls_version;

    // 证书配置
    char car_cert_fname[64];
    char *ca_cert;                            // CA证书内容（PEM格式）
    char client_cert_fname[64];
    char *client_cert;                        // 客户端证书（PEM）
    char client_key_fname[64];
    char *client_key;                         // 客户端密钥（PEM）
    char *pskid;
    int *ciphersuite;
    int ignore_verify;
    int ignore_stamp;
}UM_TLS_CONFIG_S;

typedef void (*tls_config_init_func)(uint8_t ssl_id);
tls_config_init_func tls_config_init_func_get(void);
void tls_config_init_register(tls_config_init_func func);


typedef UM_TLS_CONFIG_S* (*tls_config_get_func_t)(uint8_t ssl_id);
tls_config_get_func_t tls_config_get_func_get(void);
void tls_config_get_func_register(tls_config_get_func_t func);

char* load_cert_content_from_fs(const char *prefix, const char *cert_name);
const int *mbedtls_ssl_list_ciphersuites_get(void);

//KV OPT
errcode_t bind_cert_names_to_id(const ssl_id_cert_t *cert);
int get_cert_struct_by_ssl_id(uint8_t ssl_id, ssl_id_cert_t *out_cert);

int um_get_cert_by_id(int id, char** ca, char** client, char** key);
void um_ssl_config_register (void);
void clean_tls_config( UM_TLS_CONFIG_S* config);
UM_TLS_CONFIG_S* um_ssl_get_config_by_id(uint8_t id);
#endif
