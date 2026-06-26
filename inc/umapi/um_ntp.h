/************************************************************************************************
 * Copyright (C), 2020-2025, UNIONMAN Tech. Co., Ltd. 
 ************************************************************************************************
 * File Name  : um_ntp.h
 * Abstract   : 
 * Version    : 1.0.0
 * Author     : UM
 * Date       : 2025-09-23
 * Modifies   : [2025-09-23]新增[Author:UM]
************************************************************************************************/
#ifndef __UM_NTP_H__
#define __UM_NTP_H__

#define TCPIP_URL_MAX_LEN                   (256 + 1)

typedef enum {
    NTP_CONFIG_SYNC = 0,
    NTP_CONFIG_TIMEOUT,
    NTP_CONFIG_PORT,
    NTP_CONFIG_SERVER_IP,
    NTP_CONFIG_PDP_ID,
    NTP_CONFIG_MAX = 0xffffffff
} UM_NTP_CONFIG_TYPE_E;

typedef struct {
    uint8_t sync;
    uint8_t pdp_id;
    uint16_t timeout;
    uint16_t port;
    uint8_t server[TCPIP_URL_MAX_LEN];
}UM_NTP_CONFIG_S;


typedef void(*um_ntp_event_callback)(int result, int64_t tick);

/***********************************************************************************************
函数名称：get_ntp_config
功能描述: 
参数: 
  无
返回值: 
  UM_NTP_CONFIG_S                       
修改记录：
  [2025-09-23]新增[Author:UM]
************************************************************************************************/
UM_NTP_CONFIG_S get_ntp_config(void);

/***********************************************************************************************
函数名称：um_ntp_set_config
功能描述: 
参数: 
  config_type                           [in]
  value                                 [in]
返回值: 
  int                                   
修改记录：
  [2025-09-23]新增[Author:UM]
************************************************************************************************/
int um_ntp_set_config(UM_NTP_CONFIG_S value);

/***********************************************************************************************
函数名称：um_ntp_set_reg_event_callback
功能描述: 
参数: 
  cb                                    [in]
返回值: 
  void                                  无返回值
修改记录：
  [2025-09-23]新增[Author:UM]
************************************************************************************************/
int um_ntp_set_reg_event_callback(um_ntp_event_callback cb);

/***********************************************************************************************
函数名称：um_ntp
功能描述: 启动
参数: 
  无
返回值: 
  int                                   
修改记录：
  [2025-09-23]新增[Author:UM]
************************************************************************************************/
int um_ntp(void);

#endif
