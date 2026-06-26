/******************************************************************************
 *  Filename: um_nmea_parser.h
 *
 *  Authors: UM
 *
 *  Description: Process NMEA parser API
 *
 *  History:
 *  2022/11/30 - Creation of file

******************************************************************************/
#ifndef UM_NMEA_H
#define UM_NMEA_H

#include <stdint.h>

#define GNSS_NMEA_ONE_LINE_MAX      128
#define GNSS_NMEA_DATA_MAX          (GNSS_NMEA_ONE_LINE_MAX * 15)

//GPS NMEA-0183协议重要参数结构体定义

// NMEA 协议定义的 GNSS 系统 ID
typedef enum
{
    UM_NMEA_ID_MIX = 0, /* 混合 - 代表当前为多卫星系统定位(九联定义内部使用) */
    UM_NMEA_ID_GPS = 1, /* 美国 - 全球定位系统(Global Positioning System, GPS) */
    UM_NMEA_ID_GLO,     /* 俄国 - 全球卫星导航系统(GLOBAL NAVIGATION SATELLITE SYSTEM, GLONASS) */
    UM_NMEA_ID_GAL,     /* 欧盟 - 伽利略卫星定位系统(Galileo satellite navigation system) */
    UM_NMEA_ID_BDS,     /* 中国 - 北斗卫星导航系统(BeiDou Navigation Satellite System, BDS) */
    UM_NMEA_ID_QZSS,    /* 日本 - 准天顶卫星系统(Quasi-Zenith Satellite System, QZSS) */
    UM_NMEA_ID_IRNSS,   /* 印度 - 印度区域导航卫星系统(Indian Regional Navigation Satellite System, IRNSS) */
    UM_NMEA_ID_MAX,

}UM_NMEA_SAT_SYS_E;

// NmeaVer h52
typedef enum
{
    UM_NMEA_MSG_GGA = 0,
    UM_NMEA_MSG_GSA,
    UM_NMEA_MSG_GSV,
    UM_NMEA_MSG_RMC,
    UM_NMEA_MSG_VTG,
    UM_NMEA_MSG_GLL,
    UM_NMEA_MSG_MAX,

    UM_NMEA_MSG_FULL = 0xFF,

}UM_NMEA_MSG_INFO_E;

typedef struct
{
    char nmea_line[GNSS_NMEA_ONE_LINE_MAX];
    uint8_t nmea_line_pos;

}UM_NMEA_LINE_RECORD_S;

typedef struct
{
    char nmea_data[GNSS_NMEA_DATA_MAX];
    uint32_t nmea_data_pos;

}UM_NMEA_DATA_RECORD_S;

typedef struct
{
    UM_NMEA_DATA_RECORD_S nmea_buf[2];
    uint32_t nmea_buf_flag;

}UM_NMEA_BUFFER_S;

typedef struct
{
    char     utc[10];    // UTC 时间, 格式: hhmmss.ss (引自 GPGGA 语句)
    double   lat;        // 纬度, 格式: (-)dd.ddddd 度。范围: -89.99999~89.99999,          - 南纬
    double   lon;        // 经度, 格式: (-)ddd.ddddd 度。范围：-179.99999~179.99999, - 西经
    double   HDOP;       // 水平精度因子
    double   Altitude;   // 天线的海拔高度。单位: 米(引自 GPGGA 语句)
    int32_t      Fix;        // GNSS 定位模式(引自 GPGSA 语句)。1: 未定位, 2: 2D定位, 3: 3D定位
    double   COG;        // 以正北方向为基准的地面航向。测速失败或静态场景速度极小时, 输出为空。(引自 GPVTG 语句)
    double   Spkm;       // 地面速率。单位: 千米/时 (引自 GPVTG 语句)
    double   Spkn;       // 地面速率。单位：节 (引自 GPVTG 语句)
    char     date[10];   // UTC 日期。格式: ddmmyy (引自 GPRMC 语句), dd: 日, mm: 月, yy: 年
    int32_t      Nsat;       // 本系统可见卫星数量。固定两位数, 前导位数不足则补 0 (引自 GPGGA 语句)

}UM_NMEA_LOCATION_S;

/***********************************************************************************************
 * 函 数 名: um_nmea_set_state
 * 功能描述: 设置GNSS芯片初始化状态
 * 输入参数: state - 初始化状态
 * 输出参数: 无
 * 返 回 值: 无
************************************************************************************************/
void um_nmea_set_state(uint32_t state);

/***********************************************************************************************
 * 函 数 名: um_nmea_get_state
 * 功能描述: 获取GNSS芯片初始化状态
 * 输入参数: 无
 * 输出参数: 无
 * 返 回 值: 初始化状态
************************************************************************************************/
uint32_t um_nmea_get_state(void);

/***********************************************************************************************
 * 函 数 名: um_nmea_data_parser
 * 功能描述: 解析NMEA消息到UM_NMEA_LOCATION_S
 * 输入参数: nmea - UM_NMEA_LOCATION_S数据
             data - NMEA原始数据
             len  - NMEA原始数据长度
 * 输出参数: 无
 * 返 回 值: ret : 1
************************************************************************************************/
uint32_t um_nmea_data_parser(UM_NMEA_LOCATION_S *nmea, const char* data, int32_t len);

/***********************************************************************************************
 * 函 数 名: um_nmea_data_parser_ex
 * 功能描述: 解析从串口接收到NMEA数据先按每一行消息保存，最后通过双Buffer交替切换保存完整的NMEA消息
 * 输入参数: data - NMEA原始数据
             len  - NMEA原始数据长度
 * 输出参数: 无
 * 返 回 值: ret : 1
************************************************************************************************/
uint32_t um_nmea_data_parser_ex(const char* data, int32_t len);

/***********************************************************************************************
 * 函 数 名: um_nmea_target_info
 * 功能描述: 获取参数target完整消息
 * 输入参数: target - nmea信息中的消息头
             data   - NMEA数据
             info   - 保存获取到的消息数据
 * 输出参数: 无
 * 返 回 值: -1：失败 0：成功
************************************************************************************************/
int32_t um_nmea_target_info(char *target, char *data, char *info);

/***********************************************************************
 * 函 数 名: um_nmea_data_get
 * 功能描述: 获取完整的NMEA数据
 * 输入参数: 无
 * 输出参数: buff   - [out]获取的NMEA数据
             length - [out]获取的NMEA数据大小
 * 返 回 值: 0 - 正常 / -1 - 异常
***********************************************************************/
int32_t um_nmea_data_get(char **buff, int32_t *length);

#endif

