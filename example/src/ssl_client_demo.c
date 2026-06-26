#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>

#include <mbedtls/debug.h>
#include <mbedtls/net_sockets.h>
#include <mbedtls/ssl.h>
#include <mbedtls/ssl_ticket.h>
#include <mbedtls/pk.h>
#include <mbedtls/x509.h>
#include <mbedtls/ctr_drbg.h>

#include "um_socket.h"
#include "um_ril.h"
#include "um_os.h"
#include "um_log.h"


#ifndef unused
#define unused(var) do { (void)(var); } while (0)
#endif

#define UM_SSL_DEBUG(fmt, args...) do { UM_LOG_DEBUG("[um_ssl] "fmt, ##args); UM_LOG_DEBUG("\r\n");} while(0)

//错误码
#define UM_SSL_BASE_ERR             (-2400)
#define UM_SSL_OK                   (0)
#define UM_SSL_ERROR                (-1)

#define UM_SSL_RET_ERR              (UM_SSL_BASE_ERR-1) // 执行返回错误
#define UM_SSL_PARAM_ERR            (UM_SSL_BASE_ERR-2) // 参数错误
#define UM_SSL_RET_TIMEOUT          (UM_SSL_BASE_ERR-3) // 执行超时
#define UM_SSL_RET_RSP_NONE         (UM_SSL_BASE_ERR-4) // 还未收到响应
#define UM_SSL_SIM_OUT              (UM_SSL_BASE_ERR-5) // 卡不在位
#define UM_SSL_SIM_PIN              (UM_SSL_BASE_ERR-6) // 需要输入PIN码
#define UM_SSL_SIM_LOCK             (UM_SSL_BASE_ERR-7) // 卡被锁
#define UM_SSL_CON_CLOSE            (UM_SSL_BASE_ERR-8) // 连接关闭
#define UM_SSL_RECE_OVERFLOW        (UM_SSL_BASE_ERR-9) // 接收数据溢出
#define UM_SSL_RECE_LENERROR        (UM_SSL_BASE_ERR-10) // 解析接收单包数据长度错误
#define UM_SSL_GET_ICCID_ERR        (UM_SSL_BASE_ERR-11) // 获取ICCID号失败
#define UM_SSL_GET_IMEI_ERR         (UM_SSL_BASE_ERR-12) // 获取IMEI号失败
#define UM_SSL_GET_IMSI_ERR         (UM_SSL_BASE_ERR-13) // 获取IMSI号失败
#define UM_SSL_RET_CANCLE           (UM_SSL_BASE_ERR-14) // 用户取消
#define UM_SSL_NET_NOT_READY        (UM_SSL_BASE_ERR-15) // 网络未准备好（未注册上网）
#define UM_SSL_SIM_EXPIRED          (UM_SSL_BASE_ERR-16) // 网络未准备好（或者SIM卡无流量）
#define UM_SSL_HW_ERROR             (UM_SSL_BASE_ERR-17) // 硬件异常


#define MBEDTLS_VERSION_3_6_0 //mbedtls版本
#define UM_IPSEND_MAX_LEN                (1460)


typedef struct
{
    uint8_t ssl_enable;
    uint8_t ssl_ctx_id;
    void * sslclient;
}um_net_content_t;

typedef struct um_ssl_client {
    mbedtls_ssl_context ssl;
    mbedtls_ssl_config *config;
    mbedtls_ctr_drbg_context *ctr_drbg;
    mbedtls_entropy_context *entropy;
    mbedtls_x509_crt *ca_chain;
    mbedtls_x509_crt *client_chain;
    mbedtls_pk_context *client_key;
    mbedtls_net_context net_context;
}um_ss_client_t;

static um_net_content_t  s_um_ssl_content;

typedef struct _UM_SSL_Ctx{
    uint8_t   ssl_version;    //0---SLL3.0; 1---TLS1.0; 2----TLS1.1; 3----TLS1.2; 4----ALL;
    uint32_t  ciphersuite[2];
    uint16_t  negotiate_time; //indicates max timeout used in SSL negotiate stage,10-300 sec,default :300 sec
    uint8_t   verify;
}um_ss_ctx_t;


static const uint8_t ca_cert[] = {
"-----BEGIN CERTIFICATE-----\r\n"
"MIIDyTCCArGgAwIBAgIUSYVX5M6f5amtAK7NVXe3h8mBOM4wDQYJKoZIhvcNAQEL\r\n"
"BQAwczELMAkGA1UEBhMCQ04xCzAJBgNVBAgMAkdEMQswCQYDVQQHDAJIWjELMAkG\r\n"
"A1UECgwCVU0xCzAJBgNVBAsMAjRHMQ8wDQYDVQQDDAZVTUE1MFgxHzAdBgkqhkiG\r\n"
"9w0BCQEWEHlvdXJlbWFpbEBxcS5jb20wIBcNMjIxMTA3MDgyODA3WhgPMjEyMjEw\r\n"
"MTQwODI4MDdaMHMxCzAJBgNVBAYTAkNOMQswCQYDVQQIDAJHRDELMAkGA1UEBwwC\r\n"
"SFoxCzAJBgNVBAoMAlVNMQswCQYDVQQLDAI0RzEPMA0GA1UEAwwGVU1BNTBYMR8w\r\n"
"HQYJKoZIhvcNAQkBFhB5b3VyZW1haWxAcXEuY29tMIIBIjANBgkqhkiG9w0BAQEF\r\n"
"AAOCAQ8AMIIBCgKCAQEA1Ne7xjZHqQpokHh9eBnfHkDT/hwmSJ0PmcG5s9+7v7l3\r\n"
"nXkCsC4+L/R3boGwQvC8CPwsHWJKfE64xcdIkufCzdqZ5MPqbYDmtVflMJkutHFm\r\n"
"kw+PC58weIvtNkc/MEpol1ZPQKC0i6SY2n2xlZIyrm7pM1pJ/bNBDnTetRvy7JcK\r\n"
"91s4hRCIXfx8meLfsP+jgGS6pFj4R2ca2CMQWmGdOdkSKuWtNrf7whh6+Rmq41d0\r\n"
"p1fqAr4EXE4TWMXRDIwmkHIFRmK0Y4Qbwq+iYngeEuNKjU4+5dtDBPxLebEWNpxb\r\n"
"sVkHlpWG0V5u9uxvdqL+MqM5SSHcDIDaKuKcTQJdgwIDAQABo1MwUTAdBgNVHQ4E\r\n"
"FgQUpFSGzeJLDKXI9W7kjMuieudAJbIwHwYDVR0jBBgwFoAUpFSGzeJLDKXI9W7k\r\n"
"jMuieudAJbIwDwYDVR0TAQH/BAUwAwEB/zANBgkqhkiG9w0BAQsFAAOCAQEAy+IN\r\n"
"idk/U83sbMhfIge1Y52dW8iDiVFULe6BJkFcZCPhHRCa9DjgSMJLus1BKxenK4W6\r\n"
"pNg+Aye0zrUbSeOJXEES4Ot5n/oa52Tlwczk+BQn8pTPCm/vm6fhpofdmf4YKQmB\r\n"
"mXk4w+cUfxDr3L1vcUG+9IZfhy7MtrFHc/n7dltVNWwv5oSJU7YV4s28TCWbazSi\r\n"
"l8VI72+gg+UGvWs7T3xmSSPC6vsgYCoXz6G3eBGmI0AFMLnJzBFwo0Aq4K18a05Q\r\n"
"5kw+fbEIqh4iFhSEEMj/UGmoE6ftvZtjCSeTx8lhoLjGm3JN7O9WmVAl1HBS+EyW\r\n"
"egkRGITssnIC7zJbQg==\r\n"
"-----END CERTIFICATE-----\r\n"
};

#if 0
/***********************************************************************************************
函数名称：um_ssl_writen
功能描述: SSL write API(循环)
参数: 
  ssl                                   [in]
  buf                                   [in]
  len                                   [in]
返回值: 
  int32_t                                   写入数据长度
修改记录：
  [2023-08-17]新增[Author:UM]
************************************************************************************************/
static int32_t um_ssl_writen( void *ssl, uint8_t *buf, uint32_t len)
{
    struct um_ssl_client *ssl_p = (struct um_ssl_client *)ssl;
    int32_t n = 0;
    int32_t left = len;
    uint8_t *ptr = buf;
    uint32_t count = 0;

    while(left>0)
    {
        n = mbedtls_ssl_write(&ssl_p->ssl,ptr,left);
        if(n <= 0)
            return count;
        left -= n;
        ptr += n;
        count += n;
    }
    return count;
}
#endif

/***********************************************************************************************
函数名称：um_ssl_write
功能描述: SSL write API
参数: 
  ssl                                   [in]
  buf                                   [in]
  len                                   [in]
返回值: 
  int32_t                                   写入数据长度
修改记录：
  [2023-08-17]新增[Author:UM]
************************************************************************************************/
static int32_t um_ssl_write( void *ssl, const uint8_t *buf, uint32_t len)
{
    struct um_ssl_client *ssl_p = (struct um_ssl_client *)ssl;
    return mbedtls_ssl_write(&ssl_p->ssl,buf,len);
}


/***********************************************************************************************
函数名称：um_ssl_read
功能描述: SSL read API
参数: 
  ssl                                   [in]
  buf                                   [in]
  len                                   [in]
返回值: 
  int32_t                                   读取数据长度
修改记录：
  [2023-08-17]新增[Author:UM]
************************************************************************************************/
static int32_t um_ssl_read( void *ssl, const uint8_t *buf, uint32_t len)
{
    struct um_ssl_client *ssl_p = (struct um_ssl_client *)ssl;
    return mbedtls_ssl_read(&ssl_p->ssl,(uint8_t *)buf,len);
}

#if 0
/***********************************************************************************************
函数名称：um_ssl_readn
功能描述: ssl读数据(循环)
参数: 
  ssl                                   [in]
  buf                                   [in]
  len                                   [in]
返回值: 
  int32_t                                   count 读取数据长度
修改记录：
  [2023-08-17]新增[Author:UM]
************************************************************************************************/
static int32_t um_ssl_readn( void *ssl, uint8_t *buf, uint32_t len)
{
    struct um_ssl_client *ssl_p = (struct um_ssl_client *)ssl;

    uint8_t *ptr = buf;
    uint32_t count = 0;
    uint32_t n = 0;
    while(len > 0)
    {
        n = mbedtls_ssl_read(&ssl_p->ssl,ptr,len);
        if(n <= 0)
            return count;
        count += n;
        ptr += n;
        len -= n;    
    }
    return count;
}
#endif

/***********************************************************************************************
函数名称：um_ssl_debug
功能描述: ssl_debug
参数: 
  userdata                              [in]
  level                                 [in]
  filename                              [in]
  line                                  [in]
  msg                                   [in]
返回值: 
  void                                  无返回值
修改记录：
  [2023-08-17]新增[Author:UM]
************************************************************************************************/
#if defined(MBEDTLS_DEBUG_C)
static void um_ssl_debug(void *userdata, int32_t level,const char *filename, int32_t line,const char *msg)
{
    unused(userdata);
    unused(filename);
    unused(line);
    if (level > 3) return;
    int32_t len =0;
    int32_t index =0;
    char buf[101];
    len =strlen(msg);
    while(len>100)
    {
        memset(buf,0,101);
        memcpy(buf,msg+index,100);
        index +=100;
        len -=100;  
    }
    UM_SSL_DEBUG("[ssl] %s",msg+index);
}
#endif

static int32_t um_ssl_client_recv(void * ctx, unsigned char * buf, uint32_t len)
{
    int32_t fd = ((mbedtls_net_context *) ctx)->fd;
    return recv(fd, buf, len, 0);
}

static int32_t um_ssl_client_recv_timeout(void * ctx, unsigned char * buf, int32_t len, uint32_t timeout)
{
    int ret;
    struct timeval tv;
    fd_set read_fds;
    int fd = ((mbedtls_net_context *) ctx)->fd;

    if( fd < 0 )
        return( MBEDTLS_ERR_NET_INVALID_CONTEXT );

    FD_ZERO( &read_fds );
    FD_SET( fd, &read_fds );

    tv.tv_sec  = timeout / 1000;
    tv.tv_usec = ( timeout % 1000 ) * 1000;

    ret = select( fd + 1, &read_fds, NULL, NULL, timeout == 0 ? NULL : &tv );
    /* Zero fds ready means we timed out */
    if( ret == 0 )
        return( MBEDTLS_ERR_SSL_TIMEOUT );

    if( ret < 0 )
    {
        if( errno == EINTR )
            return( MBEDTLS_ERR_SSL_WANT_READ );

        return( MBEDTLS_ERR_NET_RECV_FAILED );
    }

    /* This call will not block */
    return( recv(fd, buf, len, 0) );
}

static int32_t um_ssl_client_send(void * ctx, const unsigned char *buf, int len)
{
    int32_t fd = ((mbedtls_net_context *) ctx)->fd;
    return send(fd, buf, len, 0);
}


/***********************************************************************************************
函数名称：um_ssl_client_init
功能描述: SSL客户端初始化
参数: 
  ssl_ctx_id                            [in]
  verify                                [in]
返回值: 
  void *                                
修改记录：
  [2023-08-17]新增[Author:UM]
************************************************************************************************/
static void * um_ssl_client_init(int32_t fd ,uint8_t verify)
{
    int32_t ret;
    int32_t file_size = 0;
    char *buf = NULL;
    um_ss_ctx_t  um_ssl_ctxP ;
    mbedtls_x509_crt *ca_chain=NULL;
    mbedtls_x509_crt *client_chain=NULL;
    mbedtls_pk_context *client_key=NULL;

    memset(&um_ssl_ctxP,0,sizeof(um_ss_ctx_t));
    um_ssl_ctxP.ssl_version = 4;
    um_ssl_ctxP.ciphersuite[0]= 0xFFFF;
    um_ssl_ctxP.ciphersuite[1]= 0;
    um_ssl_ctxP.negotiate_time = 300;
    um_ssl_ctxP.verify = verify;

    struct um_ssl_client * sslclient = (struct um_ssl_client *)calloc(1, sizeof(struct um_ssl_client));
    if (!sslclient) {
        UM_SSL_DEBUG("Cannot malloc memory(ssl_client_init)\n");
        return NULL;
    }
    
    mbedtls_ctr_drbg_context *ctr_drbg;
    ctr_drbg = (mbedtls_ctr_drbg_context *)calloc(1, sizeof(mbedtls_ctr_drbg_context));
    if (!ctr_drbg) {
        free(sslclient);
        UM_SSL_DEBUG("Cannot malloc memory(ctr_drbg)\n");
        return NULL;
    }
    mbedtls_entropy_context *entropy;
    entropy = (mbedtls_entropy_context *)calloc(1, sizeof(mbedtls_entropy_context));
    if (!entropy) {
        free(sslclient);
        free(ctr_drbg);
        UM_SSL_DEBUG("Cannot malloc memory(entropy)\n");
        return NULL;
    }
    char *pers = "ssl_client";

    mbedtls_ssl_config *conf;
    conf = (mbedtls_ssl_config *)calloc(1, sizeof(mbedtls_ssl_config));
    if (!conf) {
        free(sslclient);
        free(ctr_drbg);
        free(entropy);
        UM_SSL_DEBUG("Cannot malloc memory(conf)\n");
        return NULL;
    }

    mbedtls_entropy_init( entropy );
    mbedtls_ctr_drbg_init( ctr_drbg);
    if( ( ret = mbedtls_ctr_drbg_seed( ctr_drbg, mbedtls_entropy_func, entropy,(uint8_t *) pers, strlen( pers ) ) ) != 0 )
    {
        UM_SSL_DEBUG(" failed\n  ! ctr_drbg_init returned %d\n", ret );
        free(conf);
        free(sslclient);
        free(ctr_drbg);
        free(entropy);
        return NULL;
    }
    memset(sslclient, 0, sizeof(struct um_ssl_client));

    mbedtls_ssl_init(&sslclient->ssl);
    mbedtls_ssl_config_init(conf);

    sslclient->net_context.fd = fd;

    mbedtls_ssl_conf_endpoint((mbedtls_ssl_config *)conf, 0);
    mbedtls_ssl_conf_transport((mbedtls_ssl_config *)conf, 0);
    ret = mbedtls_ssl_config_defaults((mbedtls_ssl_config *)conf, MBEDTLS_SSL_IS_CLIENT,MBEDTLS_SSL_TRANSPORT_STREAM,MBEDTLS_SSL_PRESET_DEFAULT);
    UM_SSL_DEBUG("mbedtls_ssl_config_defaults %d\n",ret);

    mbedtls_ssl_conf_rng((mbedtls_ssl_config *)conf, mbedtls_ctr_drbg_random, ctr_drbg );
#if defined(MBEDTLS_DEBUG_C)
    mbedtls_debug_set_threshold(5);
    mbedtls_ssl_conf_dbg((mbedtls_ssl_config *)conf, um_ssl_debug, NULL);
#endif
    mbedtls_ssl_conf_read_timeout((mbedtls_ssl_config *)conf, 20000);
    mbedtls_ssl_set_bio(&sslclient->ssl, &(sslclient->net_context), (mbedtls_ssl_send_t*)um_ssl_client_send,
            (mbedtls_ssl_recv_t*)um_ssl_client_recv, (mbedtls_ssl_recv_timeout_t*)um_ssl_client_recv_timeout);


    mbedtls_ssl_conf_max_version((mbedtls_ssl_config *)conf,MBEDTLS_SSL_MAJOR_VERSION_3,MBEDTLS_SSL_MINOR_VERSION_3);
    mbedtls_ssl_conf_min_version((mbedtls_ssl_config *)conf,MBEDTLS_SSL_MAJOR_VERSION_3,MBEDTLS_SSL_MINOR_VERSION_3);

    if (um_ssl_ctxP.ciphersuite[0] != 0xFFFF)
    {
        mbedtls_ssl_conf_ciphersuites((mbedtls_ssl_config *)conf, (int *)um_ssl_ctxP.ciphersuite);
    }

    if((ret = mbedtls_ssl_setup(&sslclient->ssl, conf)) != 0)
    {
        UM_SSL_DEBUG(" failed! mbedtls_ssl_setup returned %d\n", ret );
        goto failed;
    }

    UM_SSL_DEBUG("ssl_version=%d\n",um_ssl_ctxP.ssl_version);
    UM_SSL_DEBUG("sec_verify=%d\n",um_ssl_ctxP.verify);

    if(um_ssl_ctxP.verify == MBEDTLS_SSL_VERIFY_NONE )
    {
        mbedtls_ssl_conf_authmode((mbedtls_ssl_config *)conf, MBEDTLS_SSL_VERIFY_OPTIONAL);
    }
    else if(um_ssl_ctxP.verify == MBEDTLS_SSL_VERIFY_REQUIRED)
    {
        file_size = strlen((char *)ca_cert);
        if(file_size < 0)
        {
            UM_SSL_DEBUG("um_file_get_file_size failed !\n");
            goto failed;
        }

        UM_SSL_DEBUG("size:%d\n",file_size);

        buf =(char *)calloc(1, file_size +10);
        memset(buf,0,file_size +10);
        memcpy(buf,ca_cert,file_size);

        ca_chain = (mbedtls_x509_crt *)calloc(1, sizeof(mbedtls_x509_crt));
        memset(ca_chain, 0, sizeof(mbedtls_x509_crt));
        mbedtls_x509_crt_parse(ca_chain,(const uint8_t*)buf,strlen(buf) + 1);

        free(buf);
        mbedtls_ssl_conf_ca_chain((mbedtls_ssl_config *)conf,ca_chain,NULL);
        mbedtls_ssl_conf_authmode((mbedtls_ssl_config *)conf, MBEDTLS_SSL_VERIFY_REQUIRED);
    }

    sslclient->config = conf;
    sslclient->ctr_drbg = ctr_drbg;
    sslclient->entropy = entropy;
    sslclient->ca_chain = ca_chain;
    sslclient->client_chain = client_chain;
    sslclient->client_key = client_key;

    return (void *)sslclient;
failed:
    mbedtls_ssl_free(&sslclient->ssl);
    if(ctr_drbg) free(ctr_drbg);
    if(entropy) free(entropy);
    if(ca_chain) free(ca_chain);
    if(client_chain) free(client_chain);
    if(client_key) free(client_key);
    if(conf) free(conf);
    if(sslclient) free(sslclient);
    return NULL;
}


/***********************************************************************************************
函数名称：um_ssl_client_handshake
功能描述: 进行SSL握手
参数: 
  sslctx                                [in]
返回值: 
  int32_t                 SDK_OK:succ,SDK_ERROR:fail
修改记录：
  [2023-08-17]新增[Author:UM]
************************************************************************************************/
static int32_t um_ssl_client_handshake(void* sslctx)
{
    if (!sslctx)
    {
        return UM_SSL_ERROR;
    }
    struct um_ssl_client * sslclient= (struct um_ssl_client *)sslctx;
    int32_t ret = -1;
    do
    {
        ret = mbedtls_ssl_handshake(&sslclient->ssl);
    }
    while(ret == MBEDTLS_ERR_SSL_WANT_READ ||
          ret == MBEDTLS_ERR_SSL_WANT_WRITE);
    if(ret != 0)
    {
        UM_SSL_DEBUG(" failed! mbedtls_ssl_handshake returned %d\n",ret);
        ret = UM_SSL_ERROR;
    }
    else
    {
        ret = UM_SSL_OK;
    }
    return ret;
}


/***********************************************************************************************
函数名称：um_ssl_client_shutdown
功能描述: 关闭SSL客户端
参数: 
  sslctx                                [in]
返回值: 
  void                                  无返回值
修改记录：
  [2023-08-17]新增[Author:UM]
************************************************************************************************/
static void um_ssl_client_shutdown(void* sslctx)
{
    if(!sslctx)
    {
        return;
    }

    struct um_ssl_client * sslclient= (struct um_ssl_client *)sslctx;

    if(sslclient->ca_chain)
    {
        UM_SSL_DEBUG("umapi_free ca_chain\n");
        mbedtls_x509_crt_free(sslclient->ca_chain);
        free(sslclient->ca_chain);
        sslclient->ca_chain = NULL;
    }
    if(sslclient->client_chain)
    {
        UM_SSL_DEBUG("umapi_free client_chain\n");
        mbedtls_x509_crt_free(sslclient->client_chain);
        free(sslclient->client_chain);
        sslclient->client_chain = NULL;
    }
    if(sslclient->client_key)
    {
        UM_SSL_DEBUG("umapi_free client_key\n");
        mbedtls_pk_free(sslclient->client_key);
        free(sslclient->client_key);
        sslclient->client_key = NULL;
    }

    mbedtls_ssl_close_notify(&sslclient->ssl);
    if(sslclient->ctr_drbg)
    {
        UM_SSL_DEBUG("umapi_free ctr_drbg\n");
        mbedtls_ctr_drbg_free(sslclient->ctr_drbg);
        free(sslclient->ctr_drbg);
        sslclient->ctr_drbg = NULL;
    }
    if(sslclient->entropy)
    {
        UM_SSL_DEBUG("umapi_free entropy\n");
        mbedtls_entropy_free(sslclient->entropy);
        free(sslclient->entropy);
        sslclient->entropy = NULL;
    }
    mbedtls_ssl_free(&sslclient->ssl);

    if(sslclient->config)
    {
        UM_SSL_DEBUG("umapi_free config\n");
        mbedtls_ssl_config_free(sslclient->config);
        free(sslclient->config);
        sslclient->config = 0;
    }
    if(sslclient)
    {
        free(sslclient);
        sslclient = NULL;
    }
}

/*******************************************************************************
函数功能: 通过无线网络（GPRS/CDMA）连接远端的服务器，与后台建立SSL连接
输入参数: pcRemoteIP : 服务器IP地址，格式为"xxx.xxx.xxx.xxx"或者域名。
          uiRemotePort : 服务器端口
          uiMsTimeOut : 超时退出时间(单位ms)
输出参数: 无
返回值  : UM_SSL_RET_OK -- 成功
          <0  失败，返回相应的返回值

          UM_SSL_RET_CANCLE
          UM_SSL_RET_TIMEOUT
          UM_SSL_SIM_OUT
          UM_SSL_NET_NOT_READY
          UM_SSL_SIM_EXPIRED
          UM_SSL_CON_CLOSE
--------------------------------------------------------------------------------
备注    :
--------------------------------------------------------------------------------
修改信息: unionman
*******************************************************************************/
static int32_t um_ssl_client_connect_test(char *pcRemoteIP, char *pcPort,  uint32_t uiTimeOutMs)
{
    int32_t iRet = UM_SSL_OK;
    uint16_t unPort = atoi(pcPort);
    int32_t ret = -1;
    uint8_t verify;
    struct sockaddr_in server_addr;
    fd_set write_fds, read_fds;
    struct timeval tv;
    int32_t fd = -1;

    do
    {
        //判断网络是否准备好
        iRet = um_net_check_status(uiTimeOutMs);
        if(iRet != 0)
        {
            UM_SSL_DEBUG("[%s] um_ssl_network_register_wait faild\n", __func__);
            iRet = UM_SSL_NET_NOT_READY;
            break;
        }
        fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (fd < 0)
        {
            UM_SSL_DEBUG("[%s] um_ssl_soc_create faild\n", __func__);
            iRet = UM_SSL_RET_ERR;
            break;
        }

        memset(&server_addr, 0, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(unPort);
        um_socket_inet_pton(AF_INET, pcRemoteIP, &server_addr.sin_addr);
        ret = connect(fd, (struct sockaddr*)&server_addr, sizeof(server_addr));
        if (ret != 0)
        {
            UM_SSL_DEBUG("connect error\r\n");
            closesocket(fd);
            fd = -1;
            iRet =  UM_SSL_CON_CLOSE;
            break;
        }
        FD_ZERO(&write_fds);
        FD_ZERO(&read_fds);
        FD_SET(fd, &write_fds);
        FD_SET(fd, &read_fds);
        tv.tv_sec = 8;
        tv.tv_usec = 0;
        iRet = select(fd+1, &read_fds, &write_fds, NULL, &tv);
        if (iRet <= 0)
        {
            UM_SSL_DEBUG("connect error by select judge\r\n");
            closesocket(fd);
            fd = -1;
            iRet =  UM_SSL_CON_CLOSE;
            break;
        }
        iRet = UM_SSL_OK;
        verify = MBEDTLS_SSL_VERIFY_NONE;//无认证
        //verify = SSL_VERIFY_REQUIRED;//ca 认证
        s_um_ssl_content.sslclient = um_ssl_client_init(fd, verify);
        if (s_um_ssl_content.sslclient) 
        {
            if (UM_SSL_OK != um_ssl_client_handshake(s_um_ssl_content.sslclient)) 
            {
                um_ssl_client_shutdown(s_um_ssl_content.sslclient);
                s_um_ssl_content.sslclient = NULL;
                iRet = UM_SSL_CON_CLOSE;
                break;
            }
        }
        else
        {
            closesocket(fd);
            fd = -1;
            iRet =  UM_SSL_CON_CLOSE;
            break;
        }
        s_um_ssl_content.ssl_enable = 1;
        s_um_ssl_content.ssl_ctx_id = 1;
    } while(0);
    return iRet;
}


/*******************************************************************************
函数功能: 断开SSL网络连接
输入参数: 无
输出参数: 无
返回值  : 0 -- 成功
          <0  失败，返回相应的返回值
--------------------------------------------------------------------------------
备注    :
使用本函数可使模块下电，调用此函数后需要重新使用初始化函数进行初始化。
--------------------------------------------------------------------------------
修改信息: unionman
*******************************************************************************/
static int32_t um_ssl_client_disconnect_test(void)
{
    int32_t fd = -1;
    if (s_um_ssl_content.ssl_enable) 
    {
        if (s_um_ssl_content.sslclient) 
        {
            fd = ((um_ss_client_t *)(s_um_ssl_content.sslclient))->net_context.fd;
            um_ssl_client_shutdown(s_um_ssl_content.sslclient);
            s_um_ssl_content.sslclient = NULL;
        }
        s_um_ssl_content.ssl_enable = 0;
        s_um_ssl_content.ssl_ctx_id = 0;
        closesocket(fd);
        fd = -1;
    }
    return UM_SSL_OK;
}


/*******************************************************************************
函数功能: 通过无线网络 SSL连接发送数据。
输入参数: pucSendBuf        需要发送的数据
          uiSendLen         要发送的数据字节数
          uiMsTimeOut       接收数据总超时时间
          *DispCountDown    函数指针
输出参数: 无
返回值  : >0                实际发送数据长度
          <0                Error Code

          UM_SSL_RET_ERR
          UM_SSL_RET_TIMEOUT
--------------------------------------------------------------------------------
备注    : 1.当数据发送长度大于最大发送长度时，会采取分包发送；
            (移远最大发送长度为1460字节)
--------------------------------------------------------------------------------
修改信息: unionman
*******************************************************************************/
static int32_t um_ssl_client_send_test(uint8_t *pucSendBuf, uint32_t uiSendLen, uint32_t uiTimeOutMs)
{
    unused(uiTimeOutMs);
    uint16_t i = 0;
    int32_t bytes = 0;
    int32_t iRet = UM_SSL_OK;
    uint16_t unPacketNum = 0;
    uint16_t unLastPacketLen = 0;
    uint32_t uiTmpSendLen = 0;

    if(NULL == pucSendBuf || uiSendLen <= 0  )
    {
        UM_SSL_DEBUG("send buf fail\n");
        iRet =  UM_SSL_PARAM_ERR;
    }

    if(0 ==  s_um_ssl_content.ssl_enable || NULL == s_um_ssl_content.sslclient ){
        UM_SSL_DEBUG("send buf fail\n");
        iRet =  UM_SSL_PARAM_ERR;
    }


    unPacketNum = uiSendLen / UM_IPSEND_MAX_LEN;
    unLastPacketLen = uiSendLen % UM_IPSEND_MAX_LEN;
    uiTmpSendLen = 0;


    for (i = 0; i < unPacketNum; i++)//1460整包发送
    {
        bytes = um_ssl_write((void *)s_um_ssl_content.sslclient, (const uint8_t *)pucSendBuf+uiTmpSendLen, UM_IPSEND_MAX_LEN);
        if(bytes <= 0)
        {
            UM_SSL_DEBUG("send fail\n");
            iRet =  UM_SSL_RET_ERR;
        }
        uiTmpSendLen += UM_IPSEND_MAX_LEN;
    }

    if (unLastPacketLen)
    {
        bytes = um_ssl_write((void *)s_um_ssl_content.sslclient, (const uint8_t *)pucSendBuf+uiTmpSendLen, unLastPacketLen);
        if (bytes < 0)
        {
            UM_SSL_DEBUG("send fail\n");
            iRet =  UM_SSL_RET_ERR;
        }
    }

    if((uint32_t)bytes < uiSendLen)
    {
        iRet = bytes;
    }
    else
    {
        iRet = uiSendLen;
    }
    return iRet;
}


/*******************************************************************************
函数功能: 通过无线网络（GPRS/CDMA） SSL连接接收数据。
输入参数: uiRecvLen         允许接收的最大字节数
输出参数: pucRecvBuf        应用指定的存放接收数据的缓冲
返回值  : 大于或等于0       表示接收成功 (返回值为实际接收数据的字节数)
          <0                失败，返回相应的返回值
--------------------------------------------------------------------------------
备注    : 
--------------------------------------------------------------------------------
修改信息:unionman
*******************************************************************************/
static int32_t um_ssl_client_receive_test(uint8_t *pucRecvBuf, uint32_t uiRecvLen)
{
    int32_t bytes = 0;

    do
    {
        if(NULL == pucRecvBuf || uiRecvLen <= 0 )
        {
            UM_SSL_DEBUG("ssl_receive error \n");
            bytes = -1;
            break;
        }
        if (s_um_ssl_content.ssl_enable && s_um_ssl_content.sslclient) 
        {
            bytes = um_ssl_read((void *)s_um_ssl_content.sslclient, (const uint8_t *)pucRecvBuf, uiRecvLen);
            UM_SSL_DEBUG("[%s] um_ssl_read->iRet %d \n", __func__, bytes);
            if(bytes < 0)
            {
                bytes = UM_SSL_ERROR;
            }
        }

    }while(0);

    return bytes;
}

void um_ssl_demo(void)
{
    int32_t ret = 0;
    int32_t i = 0;
    int32_t write_len = 0;
    int32_t read_len = 0;
    ret = um_ssl_client_connect_test("8.129.104.241", "9334", 70000);
    UM_SSL_DEBUG("um_ssl_client_connect_test %d", ret);
    char buf[1500] = {0x0};
    while(i < 20) {
        i++;
        memset(buf, 0x0, sizeof(buf));
        snprintf(buf, sizeof(buf) -1 , "um test ssl count is %d\r\n", i);
        write_len = um_ssl_client_send_test((uint8_t *)buf, strlen(buf), 1000);
        UM_SSL_DEBUG("um_ssl_client_send_test len %d", write_len);
        memset(buf, 0x0, sizeof(buf));
        read_len = um_ssl_client_receive_test((uint8_t *)buf, sizeof(buf) - 1);
        UM_SSL_DEBUG("um_ssl_client_receive_test len %d", read_len);
        UM_SSL_DEBUG("buf is %s", buf);
    }
    ret = um_ssl_client_disconnect_test();
    UM_SSL_DEBUG("um_ssl_client_disconnect_test %d", ret);
    return;

}


