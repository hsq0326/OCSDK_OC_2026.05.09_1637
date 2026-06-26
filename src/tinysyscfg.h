#ifndef __TINYSYSCFG_H__
#define __TINYSYSCFG_H__

#ifdef __cplusplus
extern "C"
{
#endif

#include "device_config.h"
#include "stdbool.h"
#include "stdint.h"
#include "string.h"
#include "stdlib.h"
#include "stdio.h"
#include "stddef.h"

typedef enum
    {
        TINYSYSCFG_RET_STS_FIRSTINIT = -5,
        TINYSYSCFG_RET_STS_FILED = -2,
        TINYSYSCFG_RET_STS_ERROR = -1,
        TINYSYSCFG_RET_STS_SUCCESS = 0,
    } TINYSYSCFG_RET_STS_T;


typedef struct
{
	//0不在线，1在线
    uint8_t sys_status;         //系统状态
    uint8_t comm_connect;       //通讯服务器状态
    uint8_t network;            //联网状态，1为获取到ip
    char sim_number[32];        //手机号码
    char sim_id[32];            //物联网卡id
    char imei[32];              //4g模组的imei
    uint8_t screen_status;      //屏幕状态
    uint8_t audio;              //音频状态, 人脸置1,qt置0
    uint8_t wifi_signal;        //wifi信号,未连接0,信号值越大,信号越差
    uint8_t net_type;           //网络类型    0以太网, 1 wifi,2 4G 3 无网络
    uint8_t audio_out;          //播放句柄，0没占用，1.正在通话 2.抢占
    uint8_t eth_link;           //以太网，1为linkup
    char ipaddr[32];            //ip地址
    int8_t rssi;                //信号值
    uint8_t subg_schmode;
    uint16_t card_count;        // 卡数量
    uint16_t phone_count;       // 用户数
    uint16_t user_time_count;   // 时间策略数量
    uint16_t log_count;         // 记录数量
    uint8_t tables_code;        // 表格错误码
    uint8_t lock_status;        // 锁状态
    uint8_t simOperators;       // sim卡运营商（0: 无， 1：China Mobile、2：CHN-Unicom、3：China Telecom、200：Other
    char module_name[32];       // 4g模组名字
    uint32_t creg_LAC;          // 基站id
    uint32_t creg_CID;          // 小区id
    uint8_t module_state;       // 4g模组的通讯状态
    uint8_t simCard_state;      // sim卡的状态是否正常
    uint8_t module_type;        // 4g模组类型
    uint8_t cereg_state;        // 驻网状态
    uint8_t ble_ota_status;     // ble ota 升级状态,0-未进入ota、1-ota启动
    uint32_t comm_heart_count;
    int32_t normally_op_or_cl_last;
    uint16_t g_cfgnetwork_flag;
    uint8_t g_connect_ap_errcode;
    uint8_t online_verify_type;
    uint8_t g_mqtt_state;       // mqtt连接状态
    uint8_t bleVersion;         // 蓝牙模块版本号
    uint32_t mcu_heartbeat_count;// 蓝牙模块的心跳周期时长
    uint32_t m_log_id;          // log日志的id号
    uint32_t m_offset;          // log日志的偏移地址
    #if (ENABLE_NV_SAVE_CONFIGINFO)
    char        DevName[128]; //设备名
    int32_t     DevType;
    int         MqttPort;
    char        MqttAddr[64];
    char        MqttAccount[64];
    char        MqttPwd[64];
    char        ClientID[64];
    char        SubscribeTopic[128];
    char        DataPublishTopic[128];
    char        RtDataPublishTopic[128];
    #endif

}GCC_PACKED app_status_t;

#define STATUS_MAX_COUNT    sizeof(app_status_t)

app_status_t *status_init(void);
int status_clear(void);
void status_parm_init(void);
extern app_status_t *g_status;

#if (!ENABLE_NV_SAVE_CONFIGINFO)
typedef struct
{
    char        DevName[128]; //设备名
    int32_t     DevType;
    int32_t     DeviceID;

    int32_t     MaxUserCount;
    int32_t     m_watchdog;
    uint8_t     FirmVer[128]; //固件版本号

    //网络相关
    uint32_t    DHCP_Mode;//1 静态 0 自动
    char        IP[64];
    char        gateway[64];
    char        netmask[64];
    char        MAC[64];
    uint8_t     DNS[64];
    char        WiFiHostSSID[32];
    char        WiFiHostPasswd[32];

    //SN及密钥，由生产工具写入
    uint8_t     SerialNumber[20];
    uint8_t     dev_key[32];
    char        eKey[32];

    int32_t     TimeZone;
    int32_t     DoorCount;
    int         FirstBootTestMode;

#if 1               //CONFIG_CONNECT_LTE
    //4G APN
    char        Apn[32];
    char        ApnUser[32];
    char        ApnPasswd[32];
#endif
//门口机
#if 1 //CONFIG_DEVTYPE_ACCESS_CTL
    char        AdminPwd[10];           //管理密码
    int32_t     DoorDetectortype[4]; //门磁类型 0 无，1，常开，2 常闭
    int32_t    RfidType;           //读卡方式 1.A  2.B  3.A+B
    int32_t    CardVerifyType;     //卡验证方式  1.仅卡 2.卡或扇区 3.卡+扇区 4.CPU卡
    int32_t    DisableCopyCard;    //设置读卡防复制功能 1.开  2.关
    int32_t    WGOutType;          //韦根输出卡号模式 0.真实卡号(默认)  1.虚拟卡号
    int32_t    WGOutOrder;         //正反序 1.正序(默认)  2.反序
    int32_t    VirtualCard;        //虚拟卡号(默认4字节0)
    int32_t    EnableEle485;       //允许485梯控
#endif

    //兼容原中心服务器接口
    char        YunServer[128];
    int32_t     YunGetInterval;
    //MQTT 连接相关
    int         MqttPort;
    char        MqttAddr[64];
    char        MqttAccount[64];
    char        MqttPwd[64];
    char        ClientID[64];
    char        SubscribeTopic[128];
    char        DataPublishTopic[128];
    char        RtDataPublishTopic[128];

    uint8_t     SectorMfkey[12];

    int32_t    rand;
    int32_t    admin_password;
    uint32_t   key[4];
    int32_t    open_lock_time;
    int32_t    wg_format;        
    int32_t    lock_or_switch;
    int32_t    max_count;			//[factory option].
    int32_t    card_max_count;      //卡最大数量
    int32_t    card_count;
    int32_t    phone_count;
    int32_t    user_time_count;
    int32_t    mfsectoraddr;
    uint8_t    mfkey[6];
    int32_t    func_option;//[factory option,default:0];31 bit,highest bit is 0,distinction of 0xFFFFFFFF,it is no value ,one bit one function;	High-low,1:Cloud Password   

    #if 1//(ENABLE_CPU_READER)
        uint8_t des3_key[32];
    #endif      
    int32_t    net_password; 
    int32_t    nb_wakeup_flag; 

    int32_t    log_count;
    int32_t    user_count;
    int32_t    gpio_relay_cfg;

    int32_t    work_mode; 	//开启虚拟卡号模式
    int32_t    card_order;	//卡号字节序（正序、反序）
    int32_t    admin_card;	//虚拟卡号

    int32_t    is_reg_card; 
    int32_t    is_del_card;
    int32_t    card_type;
    int32_t    copy_protection;
    int32_t    is_reinit; // in 30s can be init by key 
    int32_t    enter_added_mode;
    int32_t    key_net[4];
    int32_t    is_enter_manger;
    int32_t    is_enter_upgrade_mode;  
#if 1//(NB_IOT) || (TYPE_B_ENTER)
    int32_t    enter_eid_mode_start;
    int32_t    enter_eid_mode;
#endif     
    int32_t    ibeacon_mode_status;

    int32_t    normally_op_or_cl;                  //常开常闭模式
    int32_t    host_Or_reader_Mode;                 //读头或一体机模式  1 -> 一体机模式  0 -> 读头模式

    int32_t    file_table_version;                // 文件表结构版本

    int32_t    iic_slave_addr;
    int32_t    wgInPwdFmt;
    int32_t    door_sensor_mode;
    int32_t    pilot_lamp_mode;                   // 指示灯控制模式
    // uint8_t     password_count;
    int32_t    check_in;
    int32_t    m_lock_status;                    // 手动控制模式下，记录锁的状态，防止设备重启后，恢复默认状态。
    int32_t    reg_card_mode;                    // 刷卡添加模式，兼容新版和旧版
    uint32_t   m_log_time;                       // 刷卡ic 异常时的 时间记录
    uint32_t   WiegandDataMode;                  // 韦根输出模式 0：userid, 1:卡号
    uint32_t   CpuVerificationMode;              // cpu卡核验模式
}GCC_PACKED config_t;

 extern config_t g_syscfg;
 int tinysyscfg_init(config_t *syscfg);
 
 config_t *db_dev_info_get(void);

    /**
 * tinysyscfg_get_default_value - 使用初始配置,可用于恢复出厂设置
 * 
 * @syscfg: config 结构体句柄
 * 
 * Returns 成功返回config指针句柄
 */

    config_t *tinysyscfg_get_default_value(config_t *syscfg);

    /**
 * tinysyscfg_get_default_value - 加载config配置
 * 
 * @syscfg: config 结构体句柄
 * 
 * Returns 成功返回config指针句柄
 */
   int tinysyscfg_loadcfg(config_t *syscfg);

#if 1//(CPY_CFG_INFO_ENABLE)   
    int tinysyscfg_loadcfg_copy(config_t *syscfg);
#endif
/**
 * tinysyscfg_get_default_value - 保存config配置
 * 
 * @syscfg: config 结构体句柄
 * 
 * Returns 成功返回config指针句柄
 */
    config_t *tinysyscfg_savecfg(config_t *syscfg);
#endif

#ifdef __cplusplus
extern "C"
}
#endif

#endif