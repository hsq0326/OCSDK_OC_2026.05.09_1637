#ifndef __MCU_COMM_H__
#define __MCU_COMM_H__

#include "device_config.h"
#include "um_os.h"
#include "um_sys.h"

#ifdef __cplusplus
extern "C" {
#endif

#define  RX_BUF_SIZE         (1024)
#define  TX1_BUF_SIZE 		 (1024)

#define UM_UART_DEV2_DATA_BUFFER_SIZE 1500

enum SUB_CMD
{
    SUB_CMD_START                  = 0x01,  //开始标志
    SUB_CMD_QUERY                  = 0x02,  //事件问询
    SUB_CMD_SURE                   = 0x03,  //
    SUM_CMD_GET_IO                 = 0x04,  //获取IO状态
    SUB_CMD_SET_IO                 = 0x05,  //设置IO状态
    SUB_CMD_VER                    = 0x06,  //获取序列号
    SUB_CMD_REBOOT                 = 0x07,  //从机重启主机
    SUB_CMD_TIME_OUT               = 0x08,
    SUB_CMD_OPEN_DOOR              = 0x09,  //开门
    SUB_CMD_WATCH_DOG              = 0x0a,  //看门口喂狗
    SUB_CMD_SYNC_TIME              = 0x0b,  //同步时间
    SUB_CMD_DEVICEID               = 0x0c,  //配置从机信息（门编号、扇区地址、扇区秘钥）
    SUB_CMD_DEV_INFO               = 0x0d,  //读取设备信息
#if (CPU_CARD)
    SUB_CMD_CPUCARD                = 0x0E,  //获取cpu卡ID号
    SUB_CMD_CPUKEY                 = 0x0F,  //获取cpu卡版本
#endif
#if (LED_CONTROL_BYHOST)
    SUB_CMD_LED1_CONTROL           = 0x10,  //控制补光灯
    SUB_CMD_LED2ORARM_CONTROL      = 0x11,  //控制第二路继电器
#endif

#if ((EXT221_1) || (EXT230))&& (WG_CONTROL_OUTPUT)
    SUB_CMD_WG_OUTPUT_CARD         = 0x12,  //韦根输出卡号
#endif

#if (CARD_TYPE_CONFIGURABLE)
    SUB_CMD_CARD_TYPE_CONFIGURABLE = 0x13,  //设定卡类型及验证方式
    SUB_CMD_CARD_COPY_PROTECTION   = 0x14,  //防复制开关
#endif

#if 1//(ENABLE_MS523)
    SUB_CMD_RESET_MS523            = 0x15,  //复位刷卡ic等外围器件
#endif

#if 1//(EXT230)
    SUB_CMD_SET_DEV_OPEN_TIME      = 0x16,  //设置开门时长
#endif
    SUB_CMD_WG_OUTPUT_FLOOR        = 0x17,  //韦根输出梯控楼层
    SUB_CMD_GET_TIME               = 0x18,  //获取设备本地时间
    SUB_CMD_BLE_REBOOT             = 0x19,  //重启蓝牙模组
    SUB_CMD_SET_DEV_WG_MODE        = 0x1a,  //设置韦根输入输出模式

    SUB_CMD_GET_CARD_TYPE_INFO     = 0x1b,  //获取门禁板配置参数（卡类型、卡验证方式）

#if (UPGRADE)
    SUB_CMD_UPGRADE_START          = 0x40,  //开始升级
    SUB_CMD_UPGRADE_DATA           = 0x41,  //下发升级包
    SUB_CMD_UPGRADE_END            = 0x42,  //升级结束
#endif
    SUB_CMD_LEDONOFF               = 0x45,  //红绿指示灯开关
#if (KEY_RING)
    SUB_CMD_CTL_EXTERN_LED         = 0x46,  //触摸门铃呼吸灯控制
#endif
    SUB_CMD_QRCODE                 = 0x47,  //离线二维码数据
    SUB_CMD_SET_RELAY_LOCK         = 0x48,  //设定高低电平控锁方式
//  SUB_CMD_SET_CARD_TYPE          = 0x48,
    SUB_CMD_SET_DEV_INFO           = 0x49,  //设置设备参数（韦根26\34、开门时长、控锁方式）
    SUB_CMD_SET_WG_PARAM           = 0x4a,  //设置韦根输出参数（韦根输出卡号模式、正反序、虚拟卡号）
    SUB_CMD_GET_WG_PARAM           = 0x4b,  //获取韦根输出参数（韦根输出卡号模式、正反序、虚拟卡号）

#if(DEVICE_TYPE == CONTROL_RD100)
    SUB_CMD_IBEACON_ONOFF          = 0x4C, // beacon广播的开关
#endif
    SUB_CMD_GET_DEV_KEY            = 0x4D, //获取从机设备key,与后台字节序一致

    SUB_CMD_SET_WIFI               = 0x50,  //配置蓝牙门禁板WiFi
    SUB_CMD_SET_HTTP_URL           = 0x51,  //设置从机wifi升级url
    SUB_CMD_GET_DEVICEID           = 0x52,  //获取设备门编号、扇区地址、扇区密钥

    SUB_CMD_GET_SAVE_DATA          = 0x53,  //获取主机保存的数据包，安卓设备上使用
    SUB_CMD_SET_SAVE_DATA          = 0x54,  //写入主机保存的数据包，安卓设备上使用
    SUB_CMD_DEL_SAVE_DATA          = 0x55,  //删除清空保存的数据包，


#if (EXT100_WK)
#if (WK_JS)
//   SUB_CMD_CTL_VANKE_BUILD_ID    = 0x60,
//   SUB_CMD_CTL_VANKE_PROJT_ID    = 0x61,

     SUB_CMD_CTL_VANKE_OPEN_RESULT = 0x62,  //项目编号和楼号对比结果

#endif
#endif
#if 1//(HGJ304)
    SUB_CMD_REV_DEV_INFO            = 0x65,  //透传信息
    SUB_CMD_REV_DEV_ID              = 0x66,  //设备id、扇区id、Ac_Ic_Key
    SUB_CMD_REV_DEV_CUST_ID         = 0x67,  //社区id
    // SUB_CMD_REV_DEV_AC_QR_MKEY   = 0x68,  //二维码主秘钥
    // SUB_CMD_REV_DEV_AC_QR_BKEY   = 0x69,  //二维码备用秘钥
#endif
    SUB_CMD_REV_DEV_SECTOR_RELAY_MODE      = 0x6a,  //控锁模式

#if (EID_READ)
    SUB_CMD_REV_DEV_EID_START       = 0x6b,  //eid模式开启
    SUB_CMD_REV_DEV_EID_DATA        = 0x6c,  //eid数据通信
    SUB_CMD_REV_DEV_EID_END         = 0x6d,  //eid数据结束
#endif

    SUB_CMD_ADMIN_PWD_REPLY         = 0x6e,  //app修改固定密码结果返回

    SUB_CMD_GET_UPGRADE_ADDR        = 0x6f,  //获取门禁板升级启动地址

    SUB_CMD_GET_MAIN_INFO           = 0x70,  //app获取主板的设备信息响应
    SUB_CMD_GET_MAIN_NET_STATUS     = 0x71,  //app获取主板的网络状态信息响应
    SUB_CMD_GET_MAIN_APN_INFO       = 0x72,  //app获取主板的APN信息响应

    SUB_CMD_SET_MAIN_INFO_REPLY     = 0x73,  //app配置主板参数信息的响应,返回结果至app

    SUB_CMD_GET_MAIN_NORMOALLY_MODE_REPLY    = 0x74, //app获取主板的常开模式响应

    SUB_CMD_GET_MAIN_SEND_SN_DEVKEY          = 0x75, // 序列号异常后，主板将缓存的序列号重新回传

    SUB_CMD_GET_MAIN_SIM_INFO_REPLY          = 0x76, // 获取设备sim卡信息

    SUB_CMD_GET_DEV_MAC                      = 0x77, // 获取从机设备mac地址,与后台字节序一致

    SUB_CMD_SET_SECTOR_INDEX                 = 0x78, // 主机返回的扇区数据记录的序号

    SUB_CMD_SET_CPU_VERIFICATION_MODE        = 0x79, // 设置cpu卡核验模式，0：核验密钥，1：仅核验cpu卡是否进入cos

    SUB_CMD_GET_MAIN_DEV_READER_MODE         = 0x7a, // app获取取主板 一体机/读头 模式值响应
};

enum DATA_TYPE
{
    DATA_DOOR_CLOSE             = 0x00,
    DATA_DOOR_OPEN              = 0x01,
    DATA_NONE                   = 0x10,
    DATA_WG                     = 0x11, //Wiegand event,Keypad event
    DATA_CARD                   = 0x12, //Card Event
    DATA_SN                     = 0x13, //Reply SN to Host
    DATA_PHONE                  = 0x14, //Smart mobile phone open door event
    DATA_SENSOR                 = 0x15, //Door Sensor Event
    DATA_REPLY                  = 0x16, //Reply data
    DATA_BUTTON                 = 0x17, //Button Event
    DATA_VERIFY_SUSSESS         = 0x18, //card verified success on extend board
    DATA_VERIFY_FAILED          = 0x19, //card verified failed on extend board
    DATA_KEY                    = 0x20, //key id
    DATA_TIME                   = 0x21, //sync time
    DATA_DEVICEID               = 0x22, //Configure read card sectors
    DATA_DEV_INFO               = 0x23, //Get device information response
    DATA_ARM                    = 0x24, //Anti demolition alarm
    DATA_TIMEOUT_ARM            = 0x25, //open door timeout alarm
    DATA_CPU_VER                = 0x26, //CPU card Version
    DATA_CPU_ID                 = 0x27, // CPU card ID
#if 1//(EXT230)  //RD02/RD02C统一使用以下命令字
    DATA_SETIP                  = 0x28, //set master IP addr/DNS
    DATA_LINKIP                 = 0x29, //set master link IP addr
    DATA_RDS300                 = 0x2a, //红外感应模块
#else
    DATA_RDS300                 = 0x28,
    DATA_SETIP                  = 0x29, //set master IP addr/DNS
    DATA_LINKIP                 = 0x30, //set master link IP addr
#endif
#if (EXT100_WK)
    DATA_IP_DNS                 = 0x30,
    DATA_WEB_NAME               = 0x31,
    #if WK_CPU_READER
    WK_CPU_DATA                 = 0x40,
    #endif
    #if (WK_JS)
    WK_PROJID_BUILDID_DATA      = 0x41,
    #endif
#endif
    DATA_ACTIVE_TIME            = 0x32, //设置心跳时长
    DATA_DOMAIN_TIME            = 0x33, //设备类型更改
    DATA_WORK_MODE              = 0x34, //读头模式
    DATA_RESTORE_FACTORY        = 0x35, //恢复出厂设置
    DATA_TEST_MODE              = 0x36, //测试模式
    DATA_SET_WIFI_SSID          = 0x39, //wifi名字
    DATA_SET_WIFI_PASSWORD      = 0x3a, //wifi密码
    DATA_GET_LOG_INFO           = 0x3f, //日志信息

#if (UPGRADE)
    DATA_UPGRADE_DATA           = 0x43, //请求升级包
    DATA_UPGRADE_END            = 0x44, //在线升级结束
#endif
    DATA_GET_BUTTON_STATE       = 0x46,     // 获取出门开关模式
#if 1//(CARD_TYPE_CONFIGURABLE)
    DATA_COPY_PROTECTION        = 0x50, //设置复制卡功能
#endif
    DATA_SET_APN                = 0x51, //配置APN
    DATA_HOST_REBOOT_FLAG       = 0x52, //重启主机事件上报
    DATA_FLOOR                  = 0x53, //梯控楼层输出响应
    DATA_GET_TIME               = 0x54, //获取时间响应
    DATA_RESET_RFIC             = 0x55,
    DATA_BLE_REBOOT             = 0x56,
    DATA_OPEN_TIME              = 0x57, //开门时长响应
    DATA_SET_WGMODE             = 0x58, //韦根参数设定响应
    DATA_2D_CODE                = 0x60, //离线二维码校验结果
    DATA_SET_LOCK               = 0x61, //高低电平控锁设置响应
    DATA_SET_CARD_TYPE          = 0x62, //卡类型设置响应
    DATA_SECTOR_VERIFY_FAILED   = 0x63,
    DATA_GET_CARD_TYPE_INFO     = 0x64, //获取卡类型参数响应
    DATA_GET_WG_PARAM_INFO      = 0x65, //获取韦根参数响应

    DATA_GET_DEV_KEY                = 0x66,     // 获取设备key响应
    DATA_GET_DEV_ID                 = 0x67,     // 获取设备门编号、扇区地址、扇区密钥

    DATA_GET_SAVE_DATA              = 0x68,     // 获取主机保存的加密数据响应
    DATA_SET_SAVE_DATA              = 0x69,     // 主机保存的加密数据响应

    DATA_SET_WIFI_INFO              = 0x6a,     // 设置门禁板wifi信息响应

    DATA_EID_DATA_INFO              = 0x6b,     // eid通信过程数据收发
    DATA_EID_END                    = 0x6c,     // eid读取结束
    DATA_HGJ_COMMAND                = 0x70,     // 慧管家小程序ble数据透传
    DATA_HGJ_CARD_SECTOR_DATA       = 0x71,     // 卡扇区数据
    DATA_SET_PWD                    = 0x72,     // 修改固定密码
    DATA_UPGRADE_ADDR               = 0x73,     // 门禁板升级启动地址返回

    DATA_GET_MAIN_INFO              = 0x74,     // app获取主板设备信息
    DATA_GET_MAIN_NET_STATUS        = 0x75,     // app获取主板网络状态信息
    DATA_SET_MAIN_APN_INFO          = 0x76,     // app配置主板apn信息
    DATA_GET_MAIN_APN_INFO          = 0x77,     // app获取主板apn信息
    DATA_CFG_MAIN_NETWORK_TYPE      = 0x78,     // app配置主板网络通讯类型
    DATA_CFG_MAIN_NORMOALLY_MODE    = 0x79,     // app配置主板启用/关闭 常开模式  (0:关闭，1：常闭，2：常开)
    DATA_GET_MAIN_NORMOALLY_MODE    = 0x7a,     // app获取主板启用/关闭 常开模式

    DATA_CFG_MAIN_WIFI              = 0x7b,     // app 配置主板wifi password
    DATA_GET_MAIN_SIM_INFO          = 0x7c,     // app 获取主板sim卡信息
    DATA_GET_DEV_MAC                = 0x7d,     // 主板获取门禁板mac地址

    DATA_SET_DEV_READER_MODE        = 0x7e,     // 配置读头/一体机模式
    DATA_GET_DEV_READER_MODE        = 0x7f,     // 获取读头/一体机模式
    DATA_CFG_MAIN_NORMOALLY_CLOSE_MODE     = 0x80,     // app配置主板启用/关闭 常闭模式
    DATA_GET_MAIN_NORMOALLY_CLOSE_MODE     = 0x81,     // app获取主板启用/关闭 常闭模式
    DATA_CFG_DEV_TRANSPARENT_TRANSMISSION  = 0x90,     // BLE 透传命令（）
};

enum SUB_STATE
{
    SUB_STATE_SUCCESS = 0x00,
    SUB_STATE_MAIN_FRAME,
    SUB_STATE_OP,
    SUB_STATE_CMD,
    SUB_STATE_PARAM,
    SUB_STATE_UNKNOW,
};
enum {
    POS_START = 0,
    POS_ADDR,
    POS_CMD,
    POS_LENGTH,
    POS_DATA = POS_LENGTH + 2,
    POS_CRC16,
    POS_END,
};
typedef enum
{
    RETURN_SUCCESS = 0,
    RETURN_FAILED,
} RETURN_STATE;

typedef enum Door_Typdef_e {
    DOOR_1 = 0,
    DOOR_2,
    DOOR_3,
    DOOR_4,
    DOOR_OTHER
}Door_Typdef;
typedef struct {
    uint8_t event_type;
    uint8_t param1;
    uint8_t param2;
    uint8_t param3;
    uint8_t param4;
} TEvent_frame;

typedef struct {
    uint8_t m_cmd;
    uint8_t m_param1;
    uint8_t m_param2;
    uint8_t m_param3;
    uint8_t m_param4;
} TSub_frame;

typedef enum _ROCK_CARDTYPE_T_
{
    LIBROCK_CARDTYPE_UID_TYPEA = 0, // < 普通IC卡,只取UID
    LIBROCK_CARDTYPE_UUID_TYPEB,    // < B卡,只取 UUID
    LIBROCK_CARDTYPE_SOCTOR_TYPEA,  // < 卡及扇区信息
    LIBROCK_CARDTYPE_UID_CPUC,      // < CPU卡,只包含UID,COS验证已完成
    LIBROCK_CARDTYPE_UID_SSIM,      // < 超级SIM卡,SEID部分，UID部分忽略
    LIBROCK_CARDTYPE_UID_EMID,      // < EM卡ID
    LIBROCK_CARDTYPE_OTHER,         // < OTHER
} ROCK_CARDTYPE_T;

#define FRAME_BASE_LEN   0x07
#define FRAME_START_FLAG 0x55
#define FRAME_CMD_SEND   160
#define FRAME_CMD_REC    161

#if (UART_RECV_DATA_LOOP)
//#define CMD_START             0x55    // 帧头
//#define CMD_LEN_MIN           0x07    // 帧最小长度

/*
#define CMD_LEN_MAX             256   //帧最大长度
#define MAX_BUFF                1024  // 数据缓存大小

typedef struct
{
    uint8_t Addr;
    uint8_t cmd;
    uint16_t Len;
    uint8_t  Data[CMD_LEN_MAX];
    uint16_t Crc;

}_Com;

typedef struct
{
    uint8_t     Buff[MAX_BUFF];                 // 数据缓存
    uint16_t    CP;                             // 接收计数
    uint16_t    DP;                             // 处理计数

    uint16_t    Count;                          // 计数
    uint16_t    Count_Bak;                      // 计数
    uint16_t    Count_Err;                      // 计数

    _Com    Com;

}_CMD;
extern _CMD Cmd;

void deal_host_data(void);
void App_Cmd_Save_Poll(const uint8_t Data);
uint16_t App_Cmd_Get_Poll(void);
*/
typedef struct
{
    char    version[20];          // 主机版本号
    char    server[50];           // 服务器ip
    char    Intercom_service[30]; // 对讲服务
    char    ip[20];               // IP地址
    int        dhcp_mode;            // DHCP/静态ip
    int        user_count;           // 用户数量
    int        card_count;           //卡数量
    int        face_count;           //人脸数量
    char    JApName[32];          //wifi名
    char    JApPassword[32];      //wifi密码
    char    time[20];             //本地时间   "2026-04-15 09:50:30"
}GCC_PACKED _MAIN_INFO;

void send2slave(uint8_t *data, uint32_t size, uint8_t dataType, uint8_t card_type);
void mcu_uart_init(void);
void um_uart1_init_log(void);

void mcu_send_heartbeat(void);

#endif

#ifdef __cplusplus
}
#endif

#endif