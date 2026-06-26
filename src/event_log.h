#ifndef __EVENT_LOG__
#define __EVENT_LOG__

#include "um_os.h"
#include "stdbool.h"
#include "stdint.h"
#include "string.h"
#include "stdlib.h"
#include "db.h"

#ifdef __cplusplus
extern "C"
{
#endif

#if 1//(ENBALE_EVENT_LOG)
	#define EVENT_LOG_SIZE 		16 			// 一条记录长度

    #define ONCE_UPLOAD_QUANTITY		(4)
    #define ONCE_UPLOAD_QUANTITY_BLE	(10)


    #define ENVENT_LOG_MAX     (1000)
    #define ENVENT_LOG_ID_MAX  (2147483646)//int型最大值

    #define READ_ONE			0x11
    #define READ_ALL			0x88
    #define READ_NB_IOT_ONE		0x31
#endif

    //记录表
    typedef struct __db_event_log_t__
    {
        uint32_t log_id;
        uint32_t user_id; //用户识别号
        uint32_t card_no; //卡号
        uint32_t time;//时间戳
        uint8_t event_type;//事件类型
        uint8_t upload_flag;//上传标志
    } GCC_PACKED db_event_log_t;

    typedef struct __cache_log_t__
    {
        uint32_t m_log_id;
        uint32_t m_offset;//文件流指针
    } GCC_PACKED cache_log_t;

    typedef enum __fdb_tsl_status__ 
    {
        FDB_TSL_UNUSED,
        FDB_TSL_PRE_WRITE,
        FDB_TSL_WRITE,
        FDB_TSL_USER_STATUS1,
        FDB_TSL_DELETED,
        FDB_TSL_USER_STATUS2,
        FDB_TSL_STATUS_NUM,
    } fdb_tsl_status;

enum __EVENT_STYPE
{
    //门事件
/*

    正常验证通过事件，标号为0，包括如下：
        卡验证通过：0
        指纹验证通过：14
        卡加指纹验证通过：17
*/
    EVENT_OK = 0,					    //0正常刷卡开门

/*

    门常开时间段验证事件，标号为1号，包括如下：
        门常开时间段刷卡事件：1
        门常开时间段按指纹事件：16
*/

    EVENT_DOOR_KEEP_OPEN_OK = 1,	    //1门常开时段刷卡记录

/*
    首验证开门事件，标号为2,号，包括如下：
        首卡事件：2
        首指纹事件：18
        首卡与指纹事件：19
*/
    EVENT_FIRST_USER_OK,		        //2首卡激活常开时段刷卡记录

/*
    多用户开门成功事件，编号为3
        多卡验证开门事件：3
        多指纹验证开门事件：15
*/
    EVENT_MULTI_USER_OK,	            //3多卡开门正常开门
    EVENT_SUPPERPASSWORD_OK,	        //4超级密码开门
    EVENT_DOORKEEPOPENACTIVED_OK,	    //5门常开时段到了，开始激活,并启动开门

    //门-读头事件
    EVENT_LINKCONTROL = 6,	            //6联动事件类型

    EVENT_COMMCONTROL,	                //7取消报警事件
    EVENT_COMMOPENDOOR,	                //8通迅远程开门事件
    EVENT_COMMCLOSEDOOR,	            //9通迅远程关门事件
    EVENT_CANCEL_DOORKEEPOPEN = 10,     //10取消常开
    EVENT_START_DOORKEEPOPEN,           //11启用常开

    //辅助输出
    EVENT_COMMOPENALARM,                //12远程开启辅助输出
    EVENT_COMMCLOSEALARM,               //13远程关闭辅助输出

    EVENT_PHONE_OPEN = 19,              // 蓝牙开门成功
    EVENT_TEMPPASSWORD,                 //20临时密码开门
    //正常事件

    EVENT_FACEREC_OPEN = 21,

    EVENT_QRCODE_OK = 23,               //二维码验证成功

    EVENT_FINGER_OK = 24,               //指纹开门成功

/*
    操作间隔太短事件，标号为20号，包括如下：
    刷卡间隔太短：14
*/
    EVENT_OPT_INTERVAL_ERROR = 40,      //40 刷卡间隔太短

/*
    门非激活时间段验证开门事件，包括如下：
    门非激活时间段刷卡事件：41
*/
    EVENT_DOOR_ZONE_ERROR,		        //41 门非激活时间段(刷卡)

    EVENT_ILLEGALTIME_ERROR,            //42  本时段无合法权限
    EVENT_NORIGHT_ERROR,                //43 非法访问(用户已注册无门权限)
    EVENT_ANTIBACK_ERROR, 		        //44  固件反潜
    EVENT_MUTILOCKLINGAGE_ERROR, 	    //45  双门互锁没通过

/*
        多卡验证等待事件：
*/
    EVENT_MULTI_USER_WAIT, 	            //46 多卡开门刷卡等待


    EVENT_VF_ILLEGAL,	                //47非法卡，即用户表中无此卡

    EVENT_DOORCONTACTOVERTIME,	        //48  门磁超时


    EVENT_USER_NOTVALID_TIME,	        //49  卡过了有效期

    EVENT_PASSWORD_ERROR,               //50  密码错误
    EVENT_BUTTONOPEN_ERROR,             //51 门非时间段按出门按钮
    EVENT_DOORKEEPOPEN_ERROR,           //52 门常开时段无法关门
    EVENT_LOSSCARD_ERROR,      		    //53 卡已挂失   (losscard)

    EVENT_BLACKFLG,					    //54 黑名单    (losscard)

    EVENT_VERIFYSTYLE_ERROR, 	        //55 验证方式错误(一体机中增加)
    EVENT_WGTYPE_ERROR,                 //56 韦根格式与配置不符

    EVENT_MULTI_USER_FAILED, 	        //57 多卡开门刷卡失败

    EVENT_FACEREC_FAILED = 59,          //人脸开门失败

    EVENT_CARD_DISABLE   =62,           //禁用用户权限,卡已禁用
    EVENT_TEMP_FAILED    =63,           //体温异常

    EVENT_FINGER_ERROR = 65,            //指纹开门失败

    EVENT_IDENTIY_CARD_OK =67,          //刷身份证开门
    EVENT_IDENTIY_CARD_FAILED =68,      //刷身份证开门失败

    EVENT_CARD_CLONE_ERR =69,           //复制卡
    //告警事件

    EVENT_QRCODE_UNEXPIRED = 72,        //二维码未到使用时间
    EVENT_QRCODE_EXPIRED = 73,          //二维码已过期
    EVENT_QRCODE_FAIL = 74,             //二维码验证失败

    EVENT_GUEST_PASSWORD_UNEXPIRED = 75,//临时密码未到使用时间
    EVENT_GUEST_PASSWORD_EXPIRED = 76,  //临时密码已过期
    EVENT_GUEST_PASSWORD_FAILED = 77,   //临时密码开门失败 

    EVENT_USER_PASSWORD_EXPIRED = 78,   //用户密码已过期
    EVENT_BLUETOOTH_EXPIRED = 79,       //手机蓝牙开门失败


    EVENT_FORCE_ALARM = 80,		        //0 协迫密码开门报警

    EVENT_UNEXPECTED_DOOROPEN,	        // 1  门意外被打开
    EVENT_FIVE_POLL_CARD_FAIL_ALARM,    // 2   无效卡连续刷卡5次
    EVENT_BREAK_ALARM = 83, 		    //防拆报警触发
    EVENT_CALL_IN_ALARM =84,            //一键报警
    EVENT_BREAK_ALARM_IN = 85,          //火警触发
    EVENT_EMERGENCY_CLOSE = 87,         // 紧急常闭状态开门失败
    EVENT_GAS_ALARM     =88,            // 燃气感应报警
    EVENT_FACE_REG_FAILED =90,          //人脸注册失败

    EVENT_IR_ALARM          =97,            // 红外感应报警
    EVENT_SMOKE_ALARM     =98,          // 烟雾感应报警
    EVENT_INVASION_ALARM     =99,          // 门窗入侵报警
    EVENT_WATER_IMMERSION_ALARM     =101,   // 水浸感应报警
    EVENT_CARBON_MONOXIDE_ALARM     =102,   // 一氧化碳

    EVENT_FAIL_ALARM = 104,             // 连续5次开锁失败

    //报警事件

    EVENT_DOOROPEN = 120,	            //120(门打开)
    EVENT_DOORCLOSE,	                //121(门关闭)
    EVENT_BUTTON_PRESS,	                //2按键开门,按键按下
    EVENT_BUTTON_FREE,			        //3按键开门,按键弹起
    EVENT_DOORKEEPOPEN_END,             //4门常开时间段结束
    EVENT_COMM_KEEPOPENDOOR,            //5远程常开

    //设备类事件
    EVENT_MACHINE_START,                //126设备重启

    //门事件
    ECENT_PW_OPENDOOR,                  //7密码开门
    ECENT_SUPREUSEROPEN,                //8超级用户开门
    EVENT_DOOR_LATCHING,	            //9门被锁定 ( )
    ECENT_SUPREUSERCLOSE,               //10超级用户关门
    EVENT_PWD_MULTICARD_OK,	            //11多卡开门正常开门(密码)
    EVENT_PWD_FIRSTCARD_OK,		        //12首卡激活常开时段刷卡记录(密码)

    //辅助输入
    EVENT_AUXIN_OPEN,		            //13辅助输入口开
    EVENT_AUXIN_CLOSE,	                //14辅助输入口关

    //报警时间变更
    EVENT_BREAK_RELEASE = 135,          //防拆报警解除
    EVENT_REG_SUCCESS  = 136,           //上传注册成功
    EVENT_CALL_IN_CLOSE =139,           //一键报警解除
    //门状态事件

    //读头事件
    EVENT_ANTIPASSBACK_OK = 160,	    //100后台验证成功 (包括全局反潜)

    EVENT_ANTIPASSBACK ,                //101后台验证(包括全局反潜请求)

    EVENT_AUXIN_NORMAL ,                //102扩展输入口正常状态
    EVENT_AUXIN_TRIGGER,                //103扩展输入口触发状态
    EVENT_DOUBLE_OPEN,				    //104双开
    EVENT_DOUBLE_CLOSE,				    //105双关
    EVENT_SERVER_AUTH_OK,               //
    EVENT_SERVER_AUTH,                  //167

    EVENT_NETWORK_DISCONNECT = 173,     // 网络断连事件
    EVENT_DEVICE_ABNORMALITY = 174,     //设备异常事件，原因 1：刷卡
    
    EVENT_PUSH_CALLING=200,
    EVENT_CALLING_NOANSWER=205,         //无人接听
    EVENT_CALLING_CONNECTED=206,        //已经接听
    EVENT_CALLING_REJECT=207,           //拒接
    EVENT_CALLING_NO_CONNECTED=208,     //手机没有应答
    EVNET_TRANSFERRING_CALLING=209,     //转接号码事件
    EVNET_CALLING_OPEN=210,             //对讲开门事件
    EVNET_LOW_BATTERY_ALARM=211,       // 电量过低
    //实时状态--专用
    EVENT_DOORSTATUS = 255	            //门状态
};

enum __REASON_STYPE{

    REASON_WIFI_DISCONNECT      = 1,  // mqtt已连接时，WIFI断连
    REASON_WIFI_CONNECT_TIMEOUT = 2,  // WIFI连接超时
    REASON_MQTT_DISCONNECT      = 3,  // mqtt断连事件
    REASON_MQTT_CONNECT_TIMEOUT = 4,  // MQTT连接超时
    REASON_TCP_CONNECT_TIMEOUT  = 5,  // TCP连接超时
    REASON_MQTT_CONNECT_FAIL    = 6,  // 鉴权失败
};

enum __VERIFY_TYPE{
    TYPE_PASSWORD = 0,
    TYPE_CARDNO
};

#if 0  //单挑记录入队、出队及上传
// event_log.h - 添加队列定义
#define MAX_LOG_UPLOAD_QUEUE 10  // 队列最大长度

typedef struct {
    db_event_log_t log;         // 日志数据
    uint32_t offset;            // 文件偏移量
    bool valid;                 // 是否有效
    uint32_t timestamp;         // 入队时间戳
} log_upload_item_t;

typedef struct {
    log_upload_item_t items[MAX_LOG_UPLOAD_QUEUE];
    uint8_t head;               // 队头（读取位置）
    uint8_t tail;               // 队尾（写入位置）
    uint8_t count;              // 当前数量
    osMutexId_t queue_mutex;    // 队列互斥锁（与文件锁分离）
} log_upload_queue_t;

// 函数声明
void log_upload_queue_init(void);
bool log_upload_queue_push(db_event_log_t *log, uint32_t offset);
bool log_upload_queue_pop(log_upload_item_t *item);
void log_upload_task(void *argument);  // 后台上传任务
void event_log_system_init(void);
#endif
#if 0//多条记录入队、出队及上传

#define BATCH_SIZE 5           // 批量大小
#define MAX_LOG_UPLOAD_QUEUE 20 // 队列最大长度

typedef struct {
    db_event_log_t log;         // 日志数据
    uint32_t offset;            // 文件偏移量
    bool valid;                 // 是否有效
    uint32_t enqueue_time;      // 入队时间戳
} log_upload_item_t;

typedef struct {
    log_upload_item_t items[MAX_LOG_UPLOAD_QUEUE];
    uint8_t head;               // 队头
    uint8_t tail;               // 队尾
    uint8_t count;              // 当前数量
    osMutexId_t mutex;          // 队列互斥锁
} log_upload_queue_t;

// 批量收集状态
typedef struct {
    log_upload_item_t items[BATCH_SIZE];
    uint8_t count;
    bool ready_to_upload;
} log_batch_t;

// 函数声明
void log_upload_system_init(void);
void comm_get_once_log_batch(void);
void log_upload_task_batch(void *argument);
bool log_upload_queue_push(db_event_log_t *log, uint32_t offset);
bool log_upload_queue_pop(log_upload_item_t *item);
uint8_t log_upload_queue_pop_batch(log_upload_item_t *items, uint8_t max_count);
void event_log_system_init(void);
#endif

int tiny_db_logs_init(void);
uint32_t get_min_value(uint32_t len, cache_log_t *data);
COMM_RET clean_event_log(void);
int fdb_event_log_append_cb(uint8_t event, uint32_t cardno,uint64_t uid/*,cache_log_t *cachebuf*/, int filefd, cache_log_t cache_data);
bool fdb_event_log_append(uint8_t event, uint32_t cardno,uint64_t uid/*, cache_log_t *cachebuf*/);
bool all_event_log_read_via_BLE_cb(int filefd);
bool ble_unuploaded_event_log_read_cb(fdb_tsl_status current_state, bool change_state, int filefd);
bool ble_unuploaded_event_log_read(uint8_t cmd, uint8_t subcmd, uint8_t isWiFi, fdb_tsl_status current_state, bool change_state,int filefd);
void ble_get_once_log(bool mesh_gatt, uint8_t cmd, uint8_t subcmd, uint8_t isWiFi);
// bool comm_unuploaded_event_log_read(fdb_tsl_status current_state, bool change_state,FILE * filefd);
bool comm_unuploaded_event_log_read(fdb_tsl_status current_state, bool change_state,int filefd, db_event_log_t *log_data, uint32_t *offset);
void comm_get_once_log(void);
void all_event_log_read_via_BLE(bool mesh_gatt, uint8_t cmd, uint8_t subcmd, uint8_t isWiFi);
int db_event_log(uint32_t cardno,uint32_t uid,uint8_t verified,uint8_t door_id,uint8_t EventType);
int upload_event_log(uint32_t cardno,uint32_t uid,uint8_t verified,uint8_t door_id,uint8_t EventType,struct tm *time,uint32_t index);
// int upload_Online_password(uint8_t* key_number);
int upload_Online_password(uint8_t* key_number, uint8_t resource, uint8_t cardType);

#ifdef __cplusplus
}
#endif

#endif