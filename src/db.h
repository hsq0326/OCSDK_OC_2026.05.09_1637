#ifndef _DB_H_
#define _DB_H_

#ifdef __cplusplus
extern "C" {
#endif
#include <ctype.h>
#include "stdbool.h"
#include "stdint.h"
#include <string.h>
#include "stdio.h"
#include "stdlib.h"
#include "time.h"
#include "device_config.h"

#ifndef unused
#define unused(var) do { (void)(var); } while (0)
#endif

enum {
	DB_USER,
	DB_EVENT,
};

enum {
	RELAY_LOCK_HIGH = 0x01,
	RELAY_LOCK_LOW = 0x02,
};

enum {
	VERIFY_PHONE,
	
};

enum {
	EVENT_OPEN,
};

typedef enum {
	PWD_NOT_FOUND = -1,
	PWD_TIMES_EXPIRE,
	PWD_OK,
} tmp_pwd_e;

typedef enum {
	ERROR_OK = 0x00,
	ERROR_CRC,
	ERROR_FORMAT, // format error
	ERROR_PASSWD,
	ERROR_POWER,
	ERROR_DB,
	ERROR_USER_NOT_REG,
	ERROR_RAND_CHECK,  //7
	ERROR_GET_RAND,
	ERROR_LENGTH,
	ERROR_MODE, // not add mode 
	ERROR_KEY_CKECK,
	ERROR_UNSUPPORT,
	ERROR_MAX_COUNT,
	ERROR_UART_COMM,
	ERROR_ADD_CARD_EMPTY,	// 刷卡添加的缓存卡号为空
	ERROR_OPEN_LOG,  		// 开门成功并可读取开门日志
	ERROR_FAILD,			// 操作失败
	ERROR_EMPTY_COUNT  		// 卡数量为空	
}COMM_RET;

enum {
	DEV_LOCK = 0,
	DEV_SWITCH,
};

enum{
	REAL_CARD_MODE = 0x00,
	VIRTUAL_CARD_MODE = 0x01,
};

enum {
	ORDER		= 0x01,//正序
	NETORDER	= 0x02,//反序
};

enum{
	WG_OUTPUT =0,
	WG_INPUT,
};

enum {
	TYPE_A =0x01,
	TYPE_B =0x02,
	TYPE_AB=0x03,
};
enum {
	CARD_NUMBER = 0x01,								 //仅卡号验证
	CARD_NUMBER_OR_SECTOR,							 //卡号或扇区
	CARD_NUMBER_AND_SECTOR,							 //卡号加扇区验证
	CARD_NUMBER_CPU,								 //CPU验证
	CARD_NUMBER_SIM					 = 0x05,         //超级sim卡验证
	CARD_NUMBER_SIM_OR_CPU			 = 0x06,         // cpu卡或超级sim卡
	CARD_NUMBER_SIM_OR_CPU_OR_NUMBER = 0x07, //卡号或cpu卡或超级sim卡
	CARD_NUMBER_ONLINE 		=0x08,		   //卡号在线验证
	CARD_NUMBER_CPU_NO_SECRET_KEY	=0x09, //CPU卡验证方式,仅验证rsts

	CARD_NUMBER_DEFAULT = 0x0f,
};

enum{
	OPEN_MODE = 0x01,   //防复制打开模式
	CLOSE_MODE = 0x02,	//防复制关闭模式
};

enum{
	READER_MODE = 0x00,	//读头模式
	HOST_MODE = 0x01,   //一体机模式 -- 在线设备
	OFFLINE_HOST_MODE = 0x02,  //一体机模式 ----脱机版
};
enum {
	DOOR_SENSOR_NO = 0x00,             // 无门磁
	DOOR_SENSOR_NORMAL_OPEN  = 0x01,   // 常开门磁
	DOOR_SENSOR_NORMAL_CLOSE = 0x02,   // 常闭门磁
};
enum {
	SINGLE_KEY_VALUE =0x00,			   // 单键值
	CONTINUOUS_KEY_VALUE =0x01,		   // 连续键值
};
enum {
	LED_NORMAL_MODE = 0x00,			   // 正常模式
	LED_PILOT_LAMP  = 0x01,		       // 定制模式
};

enum{
	DIRECTLY_MODE = 0x00,	    //直接添加卡模式
	APP_NETWORK_MODE = 0x01,    //APP 请求添加模式
};

enum{
	CPU_VERIFICATION_MODE = 0x00,   //cpu卡核验密钥
	CPU_NOVERIFICATION_MODE = 0x01,	//
};

enum{
    RELAY_MODE_NONE = 0x00,
    RELAY_MODE_OPEN = 0x01,
};

typedef enum _operation_result {
	OPERATION_SUCCESSFUL,
	OPERATION_FAILURE
} operation_result;


typedef enum _event_type {
	BLE_ENEVT = 1, 		// 蓝牙开门
	CARD_EVNET,			// 刷卡开门
	PWD_EVENT,			// 临时密码开门
	NET_EVENT,			// 远程开门
	BUT_EVENT,			// 出门开关开门
	FINGER_EVENT,		// 指纹开门
	QRCODE_EVEVT,		// 二维码开门
	ADMIN_PWD_EVENT,	// 固定密码开门
	USER_PWD_EVENT,		// 用户个人密码
	CARD_B_ENEVT,       // 身份证开门
	KEY_EVENT,           // 钥匙开门
	DEFAULT_EVENT,
} event_type;

typedef enum
{
	Close_Instruction	= 0x00,         //常闭模式
	Open_Instruction 	= 0x01,         //常开模式
	Normal_Instruction	= 0x02,         //正常模式
	Emergency_close_Instruction = 0x03, //紧急常闭模式
	Emergency_open_Instruction = 0x04, //紧急常开模式
	NONE_Instruction	= 0x05,         //空闲模式
} DEV_INSTRUCTION;

#if (ENABLE_NV_SAVE_CONFIGINFO)
// typedef struct dev_att{

// }GCC_PACKED dev_att_s;

typedef struct {
    // dev_att_s att;
	char YunServer[64];
    uint8_t SerialNumber[12];             //[factory option].
    // uint8_t mac[6];             //[factory option].
    uint32_t rand;
    int32_t admin_password;
    uint32_t key[4];
    uint32_t open_lock_time;
    uint32_t wg_format;
    uint8_t lock_or_switch;
    uint16_t max_count;         //[factory option].
    // uint8_t server_ip[4];
    // uint16_t server_port;
    // uint8_t JApName[20];
    // uint8_t JApPassword[20];
    uint8_t DeviceID;
    uint8_t mfsectoraddr;
    uint8_t mfkey[6];
    uint32_t func_option;//[factory option,default:0];31 bit,highest bit is 0,distinction of 0xFFFFFFFF,it is no value ,one bit one function;   High-low,1:Cloud Password
#if (READ_2D_PWD_LIMIT)
    uint16_t pwd_limit_count;
#endif

    uint8_t card_mode;

    uint8_t gpio_relay_cfg;
    uint8_t wg_work_mode;//Τ���������ģʽ
    uint8_t hdw_number;
#if 1//(GPRS_NET || LTE_NET)
    uint8_t sim_apn[32];
    uint8_t sim_apn_username[32];
    uint8_t sim_apn_passwd[32];
#endif
#if 1//(CARD_TYPE_CONFIGURABLE)
    uint8_t card_type;
    uint8_t copy_protection;
    uint8_t card_check_method;
#endif
#if (ENABLE_CPU_READER)
    uint8_t des3_key[16];
#endif
    
    uint32_t admin_card;    //���⿨��
    uint8_t  card_order;    //�����ֽ������򡢷���
	uint8_t  work_mode;     //�������⿨��ģʽ
    uint8_t sector_relay_mode;     //������֤ͨ�����Ƿ�����
    uint8_t host_Or_reader_Mode;  //读头或一体机模式  1 -> 一体机模式  0 -> 读头模式
    uint8_t normally_op_or_cl;  //常开常闭模式

	uint8_t m_lock_status;                    // 手动控制模式下，记录锁的状态，防止设备重启后，恢复默认状态。
	uint8_t WiegandDataMode;                  // 韦根输出模式 0：userid, 1:卡号
	uint8_t door_sensor_mode;
	uint8_t    wgInPwdFmt;    //连续键值输入/单个键值输入
	uint8_t door1DetectorDuration; //门磁超时报警时长

    bool is_reg_card;
    bool is_del_card;
    bool is_reinit; // in 30s can be init by key
    bool enter_added_mode;
    // uint32_t key_net[4];
    bool is_enter_manger;
    bool is_enter_upgrade_mode;
}GCC_PACKED config_t;

extern config_t g_syscfg;
config_t *db_dev_info_get(void);

void dev_att_proc(void);
void db_dev_cfg_reinit(void);
config_t *tinysyscfg_savecfg(config_t *syscfg);
#endif

#ifdef __cplusplus
}
#endif

#endif