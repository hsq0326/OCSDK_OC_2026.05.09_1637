/******************************************************************************
 *  Filename: gnss_chip_def.h
 *
 *  Authors: UM
 *
 *  Description: gnss platform common header
 *
 *  History:
 *  2022/12/16 - Creation of file

******************************************************************************/
#ifndef GNSS_CHIP_DEF_H
#define GNSS_CHIP_DEF_H

#include <stdint.h>
#include "nv_common.h"

typedef uint32_t UM_GNSS_SAT_TYPE;
typedef uint32_t UM_GNSS_MSG_TYPE;

/* GNSS方案枚举 */
//ICAT EXPORTED ENUM
typedef enum
{
    GNSS_CHIP_NONE = 0,
    GNSS_CHIP_UNICORE,      // 和芯星通
    GNSS_CHIP_ALLYSTAR,     // 华大北斗
    GNSS_CHIP_ICOE,         // 芯与物

}UM_GNSS_CHIP_PROVIDER_E;

/* GNSS开关枚举 */
//ICAT EXPORTED ENUM
typedef enum
{
    GNSS_OFF = 0,
    GNSS_ON,

}UM_GNSS_ONOFF_E;

/* AGNSS开关枚举 */
//ICAT EXPORTED ENUM
typedef enum
{
    AGNSS_OFF = 0,
    AGNSS_ON,

}UM_GNSS_AGNSS_E;

/* GNSS串口波特率 */
//ICAT EXPORTED ENUM
typedef enum
{
    GNSS_BAUD_9600      = 9600,
    GNSS_BAUD_115200    = 115200,
    GNSS_BAUD_230400    = 230400,
    GNSS_BAUD_460800    = 460800,
    GNSS_BAUD_BUTT,

}UM_GNSS_BAUD_E;

/* NMEA数据输出类型 */
//ICAT EXPORTED ENUM
typedef enum
{
    NMEA_NONE = 0,
    NMEA_DUBUG,
#ifdef NMEA_OL_LOG
    NMEA_ONLINE,
#endif
    NMEA_USBPORT,

}UM_NMEA_OUTPUT_E;

/*
 *   Ntrip结构体
 */
#if 0
#define DGNSS_IP_ADDRESS_LEN 64
#define DGNSS_MOUNT_POINT_LEN 64
#define DGNSS_ACCOUNT_LEN 16
#define DGNSS_PASSWORD_LEN 16

//ICAT EXPORTED STRUCT
typedef struct {
    unsigned char   ip_addr[DGNSS_IP_ADDRESS_LEN];      // 域名或ip地址
    unsigned short  port;                               // 端口号
    unsigned char   mount_point[DGNSS_MOUNT_POINT_LEN]; // 挂载点
    unsigned char   user_name[DGNSS_ACCOUNT_LEN];       // 差分账号
    unsigned char   password[DGNSS_PASSWORD_LEN];       // 差分密码
    unsigned short  timer;                              // GGA上报频率定时时间

}UM_NTRIP_CFG_S;

#define AGNSS_BUFFER_LEN    128

//ICAT EXPORTED STRUCT
typedef struct {
    UM_GNSS_AGNSS_E agnss;
    char         domain_url[AGNSS_BUFFER_LEN];       // AGNSS服务器域名
    char         cid[AGNSS_BUFFER_LEN];              // AGNSS服务器账号
    char         base64_pwd[AGNSS_BUFFER_LEN];       // AGNSS服务器Base64密码

}UM_AGNSS_CFG_S;

/* GNSS配置结构体 */
//ICAT EXPORTED STRUCT
typedef struct {
    UM_GNSS_CHIP_PROVIDER_E     chip;
    UM_GNSS_ONOFF_E             onoff;
    UM_GNSS_BAUD_E              baudRate;
    UM_GNSS_SAT_TYPE            satType;
    UM_GNSS_MSG_TYPE            msgType;
    UM_NMEA_OUTPUT_E            output;
    UM_NTRIP_CFG_S              ntrip_cfg;
    UM_AGNSS_CFG_S              agnss_cfg;
}UM_GNSS_CFG_S;

/* GNSS产测标志NVM start */
//ICAT EXPORTED ENUM
typedef enum
{
    GNSS_DEFAULT_NONE = 0x0,
    GNSS_DEFAULT_PASS = 0x1

} UM_GNSS_FAC_CFG_E;

//ICAT EXPORTED STRUCT
typedef struct {
    UM_GNSS_FAC_CFG_E test_flag;

}UM_GNSS_FAC_S;
#endif
/* GNSS产测标志NVM end */
typedef uint32_t (*chip_type_cfg)(UM_GNSS_CFG_S*);
typedef void (*chip_onoff)(uint32_t);
typedef uint32_t (*chip_reset)(uint32_t);
typedef uint32_t (*chip_save)(void);
typedef uint32_t (*chip_agnss)(UM_AGNSS_CFG_S *);
typedef uint32_t (*chip_set_sat_sys_type)(uint32_t);
typedef uint32_t (*chip_check_sat_sys_type)(uint32_t);
typedef void (*chip_set_nmea_msg_type)(uint32_t);
typedef uint32_t (*chip_get_sat_sys_id)(void);
typedef void (*chip_get_gnss_fwv)(char *, char *, uint32_t);
typedef void (*chip_extract_gnss_fwv)(void);
typedef void (*chip_test_entry)(uint32_t);

typedef struct
{
    chip_type_cfg           get_chiptype_cfg;
    chip_onoff              ctrl_onoff;
    chip_reset              ctrl_reset;
    chip_save               ctrl_save;
    chip_agnss              start_agnss;
    chip_set_sat_sys_type   set_sat_sys_type;
    chip_check_sat_sys_type check_sat_sys_type;
    chip_set_nmea_msg_type  set_nmea_msg_type;
    chip_get_sat_sys_id     get_sat_sys_id;
    chip_get_gnss_fwv       get_gnss_fwv;
    chip_extract_gnss_fwv   extract_gnss_fwv;
    chip_test_entry         test_entry;
}GNSS_CHIP_API_S;

#ifdef GNSS_ICOE
GNSS_CHIP_API_S icoe_api(void);
#endif

#ifdef GNSS_UNICORE
GNSS_CHIP_API_S unicore_api(void);
#endif

#endif
