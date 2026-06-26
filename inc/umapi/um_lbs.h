/**
 * @file        um_lbs.h
 * @brief       LBS接口
 * @author      By Unionman IoT
 * @date        2025/10/20
 *
 * @ NOTE：lbs 定位时会连接定位服务器，需要使用http连接，因此调用
 * @ int32_t um_lbs_location(um_lbs_callback cb,void *cb_arg);
 * @ 函数期间会占用1路http,定位完成之后会释放该路http
 */

#ifndef __UM_LBS_H__
#define __UM_LBS_H__


/****************************************************************************
 * Included Files
 ****************************************************************************/
#include <stdint.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
#define AP_MAC_ADDR_LEN_MAX     (12)
#define AP_MAC_ADDR_NUM_MAX     (6)


/****************************************************************************
 * Public Types
 ****************************************************************************/
/**LBS平台枚举*/
typedef enum
{
    UM_LBS_PLAT,
    UM_LBS_CTWING_PLAT,
    UM_LBS_PLAT_END                
} um_lbs_location_platform_e;


typedef enum {
    UM_LBS_LOC,
    UM_WIFI_LOC,
    MAX_LOG_TYPE
}um_lbs_location_type_e;


/**LBS定位错误信息*/
typedef enum
{
    UM_LBS_LOCATION_OK = 0,               /*!<定位成功*/
    UM_LBS_NET_ERR = -1,                  /*!<网络异常*/
    UM_LBS_TIMEOUT = -2,                  /*!<请求超时*/
    UM_LBS_KEY_ERR = -3,                  /*!<KEY非法或过期*/
    UM_LBS_PARAM_INVALID = -4,            /*!<请求参数无效*/
    UM_LBS_OVER_DAYQUTA = -5,             /*!<请求超出日配额*/
    UM_LBS_OVER_QUOTA = -6,               /*!<请求超出总配额*/
    UM_LBS_OVER_QPS = -7,                 /*!<请求超出QPS*/
    UM_LBS_REQUEST_ERR = -8,              /*!<定位请求失败*/
    UM_LBS_RESULT_ERR = -9,               /*!<定位请求结果失败*/
    UM_LBS_IMEI_INVALID = -10,            /*!<无效的IMEI*/
    UM_LBS_UNKNOW_ERR = -100              /*!<未知错误*/
} um_lbs_callback_event_e;

typedef enum
{
    UM_LBS_SUCCESS = 0,
    UM_LBS_HTTP_NO_SUPPORT,
    UM_LBS_HTTP_FAIL,
    UM_LBS_PARA_ERR,
    UM_LBS_JSON_PARSER_ERR,
    UM_LBS_LOCATE_FAIL,
    UM_LBS_NO_MSID_TYPE,
    UM_LBS_LONGITUDE_TYPE_ERR,
    UM_LBS_NO_POSITION_RESULT,
    UM_LBS_NO_LONGITUDE,
    UM_LBS_NO_LATITUDE,
    UM_LBS_STATUS_CODE_ERR,
    UM_LBS_NO_RESP_CODE,
    UM_LBS_UNKNOWN_ERR
}um_lbs_statue_e;

typedef enum
{
    UM_LBS_LOCATE_SUCCESS = 0,
    UM_LBS_LOCATE_FAILURE,
    UM_LBS_LOCATE_UNKNOWN_ERR
}um_lbs_locate_statue_e;

/** LBS定位结果，具体信息根据平台反馈结果而定，无结果项返回为 NULL */
typedef struct
{ 
    um_lbs_callback_event_e state;  /*!<定位结果状态*/  
    char *longitude;                /*!<经度*/
    char *latitude;                 /*!<纬度*/ 
    char *radius;                   /*!<精度半径*/
    long long timestamp;            /*!<时间戳*/
}um_lbs_location_rsp_t;

typedef struct
{
  uint8_t  bssid[AP_MAC_ADDR_LEN_MAX + 1];  /* Basic Service SetIDentifier，AP MAC */
  int32_t  rssi;
}um_ap_info_t;


/** 定位配置参数 */
typedef struct
{   
    uint8_t ap_num;
    uint8_t time_out;                  /*!<超时时间 sec,(10-60s)*/
    uint8_t nearbts_enable;            /*!<是否启用邻区*/
    uint8_t appcode[64];               /*!<应用编码 由平台提供 */
    um_lbs_location_type_e lbs_type;
    um_ap_info_t ap_list[AP_MAC_ADDR_NUM_MAX];
}um_lbs_location_attr_t;

typedef struct
{
    char app_key[64];
    char access_number[64];
    char time_stamp[16];
    char sign[32 * 2 + 1];
    char first_key[4];
    char second_key[4];
    char third_key[4];
}um_lbs_ctwing_attr_t;

typedef struct
{
    char last_latitude[16];
    char last_longitude[16];
    um_lbs_locate_statue_e last_statue;
}um_lbs_ctwing_last_locate_t;

typedef struct
{
    char * error;
    char *longitude;
    char *latitude;
    um_lbs_statue_e state;
}um_lbs_ctwing_location_rsp_t;

/**LBS定位回调函数*/
typedef void (*um_lbs_callback)(um_lbs_callback_event_e event, void *location, void *cb_arg);

/****************************************************************************
 * Public Data
 ****************************************************************************/


/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
#define EXTERN extern "C"
extern "C"
{
#else
#define EXTERN extern
#endif
/*
*@brief LBS初始化
*@param[in] platform 定位平台
*@param[in] attr 定位配置参数
*
*@return  
*       0：成功\n
*      -1：参数错误\n
*      -2：未知错误 
*/
int32_t um_lbs_init(um_lbs_location_platform_e platform,void *attr);

/*
*@brief LBS获取位置信息(异步)
*@param[in] cb 获取结果的回调函数
*@param[in] cb_arg 回调函数参数
*
*@return 
*        0：成功 n
*		-1：参数错误\n 
*		-2：未知错误\n 
*		-3：LBS忙
*/
int32_t um_lbs_location(um_lbs_callback cb,void *cb_arg);

/*
*@brief LBS逆初始化(因为LBS定位结果为异步上送，建议在回调函数中使用)
*
*/
void um_lbs_deinit(void);

/*
*@brief 获取平台定位配置信息（暂不支持）
*
*@param[in] platform 定位平台
*@param[out] attr 不同平台配置参数结构体
*
*@return 
*        0:成功\n 
*       -1：参数错误\n
*       -2：未知错误\n
*       -3：数据为空\n
*/
int32_t um_lbs_get_attr(int platform,void *attr);

int32_t um_lbs_ctwing_locate(char *app_key, char *app_secret, char *ac_num, um_lbs_callback cb);

um_lbs_ctwing_last_locate_t* um_lbs_ctwing_get(void);

#undef EXTERN
#ifdef __cplusplus
}
#endif

#endif /* __UM_LBS_H__ */
