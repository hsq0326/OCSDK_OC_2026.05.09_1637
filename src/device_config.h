#ifndef _DEVICE_CONFIG_H_
#define _DEVICE_CONFIG_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "string.h"
#include "stdio.h"
#include "um_uart.h"
#include "um_sys.h"
#include "soc_ret.h"

#ifndef GCC_PACKED
#define GCC_PACKED __attribute__((packed))
#endif
#ifndef GCC_ALIGN0
#define GCC_ALIGN0 __attribute__((aligned(4)))
#endif


// #define UM_DEBUG(fmt, args...) do { um_uart_printf("[um_uart] "fmt, ##args); um_uart_printf("\r\n");} while(0)

#define MAX_URC_LEN       256
// char urc_ary[MAX_URC_LEN]={0};
#define UM_DEBUG(fmt, args...) do { \
    static char urc_ary[MAX_URC_LEN]; \
    int _len = snprintf(urc_ary, MAX_URC_LEN, "[um_log] "fmt, ##args); \
    if (_len > 0 && _len < MAX_URC_LEN) { \
        um_uart_write(UM_UART_DEV_1, urc_ary, _len, 0); \
    } \
} while(0)
//sdk闭源函数，只能外部声明
extern soc_ret at_set_service_state(uint16_t attach_state);
extern int uapi_uart_set_rx_timeout(uint32_t bus, uint32_t block_ms);
extern void test_set_pdp_and_dial(char *test_apn, char *username, char *password);


#define MAINVERSION                     "1.0.3.26061110"//"1.0.1.251126"
#define VERSION_CODE                    "OC_2026.05.09_1637" 
#define FW_VER                          3

#define OPENCPU_UMA                     1 // UMA223-H7 opencpu

/*************user config*******************/
#define CARD_NONE 0x00
#define CARD_READ 0x01       //Used for reader only,send wiegand format out after get card number.
#define CARD_REG 0x02        //Used for access controller and lock,support card register,card delete and card verification
#define CARD_DATA_CHECK 0x03 //read and wriete IC card sector,so it will check the privilege directly by reading data from sector

#define KEY_NONE 0x00
#define KEY_WG_ID 0x01 // support ID card module with wiegand in
#define KEY_WG_OUT 0x02
#define KEY_PWD 0x03
#define KEY_TMP 0x04
#define KEY_WG_IN 0x05     // support wiegand reader for standalone access controller
#define KEY_EXT_BOARD 0x05 // support V500 keypad

#define	CONTROL_NONE  			0x00
#define	CONTROL_LOCKED  	    0x01
#define	CONTROL_WG  			0x02
#define	CONTROL_RELAY   		0x03

#define CONTROL                 CONTROL_RELAY

/**********************************************/
#define DEV_NONE   0x00    //NULL
#define DEV_READER 0x01    //RD
#define DEV_MCHINE 0x02    //AM
#define DEV_LIFTER 0x03    //LC
#define DEV_LOCKER 0x04    //lock
// #define DEV_CONTROLER 0x05 //0x06为服务器定义的控制器
#define DEV_CONTROLER 0x05 //0x06为服务器定义的控制器
#define DEV_TOUCH_CONTROLLER 0x07
#define DEV_2DCODE_CONTROLLER 0x08 ///一体机
#define DEV_2DCODE_READER 0x09     ///二维码读头
#define DEV_EXT_BOARD 0x0A
#define DEV_EXT_CONTROLLER 0x0B

#define DEVICE_TYPE     DEV_MCHINE         // DEV_CONTROLER   DEV_MCHINE   DEV_READER

#define TABLE_VER          2     //文件表结构版本
#define LOGS_TABLE_VER     1     //logs文件表结构版本
#define ENABLE_LITTLEFS_TABLE 1  // littlefs

#define CPY_CFG_INFO_ENABLE             1       //启用备份配置参数文件

#define RFID_SLAVE_ADDR_SL2523          0x28
#define RFID_SLAVE_ADDR_SL2823          0x29

#define ENABLE_CACHE_COUNT              1       // 使用缓存记录卡数，用户数，记录数等统计数

#define DEV_TIME_STRATEGY_CUSTOMIZATION 1       // 定制版时间策略，目前与常规定义相同

#define MODE_WEB                        1

#define CLOUD_PASSWORD 1 //在线密码
#define TMP_PWD_LIMIT  0 // 限制临时密码次数
#define TMP_PWD_V21    0
#define CLOUD_CARDNO   1 //在线卡号验证

#define CARD_NOCHECK_STARTTIME          1  // 卡扇区不校验起始时间

#define ENBALE_EVENT_LOG                0       //开门日志，即时上传，不做离线缓存
#define ENBALE_EVENT_LOG_T              1       //开门日志，离线缓存
#define ENABLE_EVENT_LOG_CACHE          0       //存储log_id 、offset

#define WG_CONTROL_INPUT                0     //WG_INPUT
#define WG_CONTROL_OUTPUT               0     //WG_OUTPUT

#define Multiple_Single_Time_ENBLE      1       //时间策略表存储个数  0 -> 单个,  1 -> 多个

#define ENABLE_NV_SAVE_CONFIGINFO       1       // 使用NV保存配置参数

/************************************************************************************ */
#define CFG_INFO_DEBUG                  1       // 文件调试debug打印信息
#define TINYDB_CARD_DEBUG               1       // 卡表读写调试打印信息
#define TINYDB_USER_DEBUG               1       // 用户表读写调试打印信息
#define TINYDB_LOG_DEBUG                1       // 记录标调试打印信息
#define Time_Group_DEBUG                0       // 时间策略表调试打印信息
#define MQTT_CMD_TABLES                 0       // mqtt命令调试打印信息
#define WG_DEBUG                        0       // wg接收调试
#define KEY_DEBUG                       0       // key 调试打印
/************************************************************************************ */



#define OPEN_LOCK_TIMER             (100)       // 关锁时长基数
#define UART_RECV_DATA_LOOP             1       // uart2中断循环接收host数据，轮询中处理


#if (DEVICE_TYPE == DEV_CONTROLER)
    #define USER_DB_ENABLE                      1 // 加载用户数据文件
    #define CARD_DB_ENABLE                      1 // 加载卡表数据文件
    #define USER_TIME_DB_ENABLE                 1 //加载用户时间策略表
    #define USERS_MAX                           10000   //最大用户数
    #define CARDS_MAX                           10000   //最大卡数量
    #define LOGS_MAX                            1000  //最大记录数量
    #define USER_TIMES_MAX                      8       //最大时间策略表个数

    #define KEY   KEY_TMP

    #define RTC                                 1


    #define CARDS_CACHE_INDEX                   1 // 卡表缓存索引
    #define USERS_CACHE_INDEX                   1 // 用户表缓存索引
    #define ENABLE_OFFLINE_DEVICE               0 // 脱机版本
    #if (ENABLE_OFFLINE_DEVICE)
        #undef MQTT
        #define MQTT                            0
    #endif

    #if (USER_TIME_DB_ENABLE)
    #define DEV_TIME_REAL                       1       // 定时2分钟检测一次常开常闭状态
    #endif


    /*******************GPIO*************** */
    #define WG_KEY_D0_PORT   UM_GPIO_NUM_15
    #define WG_KEY_D1_PORT   UM_GPIO_NUM_16
    #define BLE_TXD          UM_GPIO_NUM_20
    #define BLE_RXD          UM_GPIO_NUM_21
    #define BEEP_O           UM_GPIO_NUM_19
    #define RLED_O           UM_GPIO_NUM_14
    #define GLED_O           UM_GPIO_NUM_34
    #define LOCK_O           UM_GPIO_NUM_18
    #define BUTTON_IN_PIN    UM_GPIO_NUM_35
    #define SENSOR_IN_PIN    UM_GPIO_NUM_36

    #define I2C_MASTER_SCL   UM_GPIO_NUM_38                  /*!< gpio number for I2C master clock */
    #define I2C_MASTER_SDA   UM_GPIO_NUM_39                  /*!< gpio number for I2C master data  */

    #define KEY_INT          UM_GPIO_NUM_17
    /************************************** */
#elif (DEVICE_TYPE == DEV_MCHINE)
    #define MQTT                                1
    #define CARD_DB_ENABLE                      1 // 加载卡表数据文件
    #define USER_DB_ENABLE                      1 // 加载用户数据文件
    #define USER_TIME_DB_ENABLE                 1 // 加载用户时间策略表
    #define USERS_MAX                           10000  //最大用户数
    #define CARDS_MAX                           10000  //最大卡数量
    #define LOGS_MAX                            2000  //最大记录数量
    #define USER_TIMES_MAX                      8     //最大时间策略表个数

    #define ENABLE_FILES_NOCACHE                1    //不使用缓存索引表,直接读写文件
    #define ENABLE_USER_TIME_CACHE              0    //通行时间表，使用缓存表，容量8

    #define KEY   KEY_TMP//KEY_NONE
    #define RTC                                 1

    #if (!ENABLE_FILES_NOCACHE)
    #define CARDS_CACHE_INDEX                   0 // 卡表缓存索引
    #define USERS_CACHE_INDEX                   0 // 用户表缓存索引
    #define USER_TIMES_CACHE_INDEX              0 // 用户时间表缓存索引

    #define ENABLE_ONLY_CARDS                   0 // 仅保存卡号
    #endif

    #if (KEY != KEY_NONE)
        #define MECHINE_KEY                     0     //机械按键使能
        #define TOUCH_KEY                       1     //触摸按键使能
        #define TOUCH_KEY_JR9016                1     //劲锐佳触摸ic  JR9016
    #endif

    #define ENABLE_SENSOR_CHECK                 0  // 门磁检测
    #define ENABLE_BUTTON_CHECK                 0  // 出门开关

    #define ENABLE_BMP581                       1  // 气压传感器
    #define ENABLE_BMI160                       1  // 六轴惯性传感器
    #define ENABLE_ELEVATOR_FLOOR               1  // 电梯楼层识别

    #define ENABLE_OFFLINE_DEVICE               0 // 脱机版本
    #if (ENABLE_OFFLINE_DEVICE)
        #undef MQTT
        #define MQTT                            0
    #endif

    #if (USER_TIME_DB_ENABLE)
    #define DEV_TIME_REAL                       1       // 定时2分钟检测一次常开常闭状态
    #endif


    /*******************GPIO*************** */
    #define WG_KEY_D0_PORT   UM_GPIO_NUM_15
    #define WG_KEY_D1_PORT   UM_GPIO_NUM_16
    #define BLE_TXD          UM_GPIO_NUM_20
    #define BLE_RXD          UM_GPIO_NUM_21
    #define BEEP_O           UM_GPIO_NUM_19
    #define RLED_O           UM_GPIO_NUM_14
    #define GLED_O           UM_GPIO_NUM_34
    #define LOCK_O           UM_GPIO_NUM_18
    #define BUTTON_IN_PIN    UM_GPIO_NUM_35
    #define SENSOR_IN_PIN    UM_GPIO_NUM_36

    #define I2C_MASTER_SCL   UM_GPIO_NUM_38                  /*!< gpio number for I2C master clock */
    #define I2C_MASTER_SDA   UM_GPIO_NUM_39                  /*!< gpio number for I2C master data  */

    #define KEY_INT          UM_GPIO_NUM_17
    /************************************** */
#endif

#if (DEVICE_TYPE == DEV_CONTROLER)
    #define DEVICE_TYPE_VALUE  113
#elif(DEVICE_TYPE == DEV_MCHINE)
    #define DEVICE_TYPE_VALUE  118
#endif


#ifdef __cplusplus
}
#endif

#endif