#include "tinysyscfg.h"
#include "device_config.h"
#include "tinydb_user.h"
#include "file_clock.h"

#include "um_log.h"
#include "um_sys.h"
#include "um_os.h"

#include "cJSON.h"
#include "um_file.h"

#if (!ENABLE_NV_SAVE_CONFIGINFO)
#define USE_LIBCJSON_API 1

#define DEFAULT_SYSCFG_FILENAME "/littlefs/mitc.conf"
#if (CPY_CFG_INFO_ENABLE)
#define BACKUP_SYSCFG_FILENAME "/littlefs/cpymitc.conf"
#endif


#define DEFAULT_FOPENFILE_READMODE(x, y) \
    do                                   \
    {                                    \
        if ((y) > 0)                 \
        {                                \
            um_fs_close((y));                 \
        }                                \
        (y) = um_fs_open((x), UM_FS_RB);           \
    } while (0);
#define DEFAULT_FOPENFILE_WRITEMODE(x, y) \
    do                                    \
    {                                     \
        if ((y) > 0)                  \
        {                                 \
            um_fs_close((y));                  \
        }                                 \
        (y) = um_fs_open((x), UM_FS_WBAPLUS);            \
    } while (0);
#define DEFAULT_FCLOSEFILE(y) \
    do                        \
    {                         \
        if ((y) > 0)      \
        {                     \
            um_fs_close(y);        \
            y = -1;         \
        }                     \
    } while (0);

#define DEFAULT_FOPENFILE_READFILESIZE(x, y, len) \
    do                                            \
    {                                             \
        DEFAULT_FOPENFILE_READMODE(x, y);         \
        if (y < 0)                            \
        {                                         \
            UM_DEBUG("DEFAULT_FOPENFILE_READFILESIZE   y=NULL.\r\n");\
            break;                                \
        }                                         \
        um_fs_seek(y, 0, SEEK_END);                    \
        len = um_fs_filesize(x);                  \
        um_fs_seek(y, 0, SEEK_SET);                    \
        DEFAULT_FCLOSEFILE(y)                     \
    } while (0);

#define DEFAULT_SYSCFG_DATA_MINLEN 2
#if (CPY_CFG_INFO_ENABLE)
#define COPY_FOPENFILE_WRITEMODE(x, y) \
    do                                    \
    {                                     \
        if ((y) > 0)                  \
        {                                 \
            um_fs_close((y));                  \
        }                                 \
        (y) = um_fs_open((x), UM_FS_WBAPLUS);            \
        DEFAULT_FCLOSEFILE(y)              \
    } while (0);
#endif

static int s_cfgfile = -1;
#if (CPY_CFG_INFO_ENABLE)
static int s_cpy_cfgfile = -1;
#endif
#define TESTMOD 0

#define s_offsetof(s, m) (size_t) & (((s *)0)->m)
#define optoffset(field) s_offsetof(config_t, field)

#define DEFAULTE_SYSCFG_MAXJSONSTRLEN 1024 * 4  // 配置参数区分配空间4k
static char tmp_fifo_jsonstr[DEFAULTE_SYSCFG_MAXJSONSTRLEN] = {0};
typedef int32_t (*param_convert_fun)(char *str, uint8_t *value);
typedef char *(*param_format_fun)(char *str, uint32_t size, uint8_t *value);
typedef int32_t (*param_set_fun)(uint8_t *value);

typedef struct
{
    char *m_param_name;
    int32_t m_param_size;
    char m_default_value[128]; //256
    int32_t m_restore_cfg;
    int32_t m_offset;
    param_convert_fun m_convert_fun;
    param_format_fun m_format_fun;
    param_set_fun m_set_fun;
} GCC_PACKED str_load_t;

typedef struct
{
    char *m_param_name;
    int32_t m_default_value;
    int32_t m_restore_cfg;
    int32_t m_offset;
    int32_t MaxValue;
    int32_t MinValue;
} GCC_PACKED int_load_t;

#if 1//(CPY_CFG_INFO_ENABLE)
const uint8_t default_sn[11]= {"1234567890"};
const uint8_t default_devkey[33]= {"abeac07d3c28c1bef9e730002c753ed4"};//"abeac07d3c28c1bef9e730002c753ed4"
#endif

/**
 * config 转json，内部使用，不开放
 * 
 * @syscfg: config 结构体句柄
 * 
 * Returns 成功返回config指针句柄
 */
static int tinysyscfg_transform_struct2json(config_t *syscfg, char *jsonstr);
/**
 * json 转config，内部使用，不开放
 * 
 * @syscfg: config 结构体句柄
 * 
 * Returns 成功返回config指针句柄
 */
static int tinysyscfg_transform_json2struct(config_t *syscfg, char *jsonstr);

static str_load_t s_params_str[] = {
    //配置名称                      长度                        缺省值                      enable_restore	偏移
    {"DevName", sizeof(g_syscfg.DevName), {0}, 1, optoffset(DevName), NULL, NULL, NULL},
    {"FirmVer", sizeof(g_syscfg.FirmVer), {0}, 0, optoffset(FirmVer), NULL, NULL, NULL},
    {"MAC", sizeof(g_syscfg.MAC), {0}, 0, optoffset(MAC), NULL, NULL, NULL},
    {"SN", sizeof(g_syscfg.SerialNumber), "", 0, optoffset(SerialNumber), NULL, NULL, NULL},
    {"IP", sizeof(g_syscfg.IP), "192.168.1.253", 1, optoffset(IP), NULL, NULL, NULL},
    {"Gateway", sizeof(g_syscfg.gateway), "192.168.1.1", 1, optoffset(gateway), NULL, NULL, NULL},
    {"Netmask", sizeof(g_syscfg.netmask), "255.255.255.0", 1, optoffset(netmask), NULL, NULL, NULL},
    {"DNS", sizeof(g_syscfg.DNS), "114.114.114.114", 1, optoffset(DNS), NULL, NULL, NULL},
#if (DEV_M230_HI200)
    {"YunServer", sizeof(g_syscfg.YunServer), "43.130.6.117:6010", 1, optoffset(YunServer), NULL, NULL, NULL},//43.130.6.117:6010//106.55.168.214:6010  203.195.207.169:6010  192.168.10.29:6010  44.233.175.195:6010
#else
    {"YunServer", sizeof(g_syscfg.YunServer), "203.195.207.169:6010", 1, optoffset(YunServer), NULL, NULL, NULL},
#endif
    {"DevKey", sizeof(g_syscfg.dev_key), "", 0, optoffset(dev_key), NULL, NULL, NULL},
    {"MqttAddr", sizeof(g_syscfg.MqttAddr), "203.195.207.169", 1, optoffset(MqttAddr), NULL, NULL, NULL},
    {"MqttAccount", sizeof(g_syscfg.MqttAccount), "", 1, optoffset(MqttAccount), NULL, NULL, NULL},
    {"MqttPwd", sizeof(g_syscfg.MqttPwd), "", 1, optoffset(MqttPwd), NULL, NULL, NULL},
    {"ClientID", sizeof(g_syscfg.ClientID), "", 1, optoffset(ClientID), NULL, NULL, NULL},
    {"SubscribeTopic", sizeof(g_syscfg.SubscribeTopic), "cloud_subscribe_topic_", 1, optoffset(SubscribeTopic), NULL, NULL, NULL},
    {"DataPublishTopic", sizeof(g_syscfg.DataPublishTopic), "data_publish_topic_1", 1, optoffset(DataPublishTopic), NULL, NULL, NULL},
    {"RtDataPublishTopic", sizeof(g_syscfg.RtDataPublishTopic), "rt_data_publish_topic_1", 1, optoffset(RtDataPublishTopic), NULL, NULL, NULL},
#if 1//CONFIG_CONNECT_LTE
    //4G APN
    {"Apn", sizeof(g_syscfg.Apn), "CMNET", 1, optoffset(Apn), NULL, NULL, NULL},
    {"ApnUser", sizeof(g_syscfg.ApnUser), "", 1, optoffset(ApnUser), NULL, NULL, NULL},
    {"ApnPasswd", sizeof(g_syscfg.ApnPasswd), "", 1, optoffset(ApnPasswd), NULL, NULL, NULL},
#endif
#if ENABLE_OFFLINE_DEVICE
    {"WiFiHostSSID", sizeof(g_syscfg.WiFiHostSSID), "upgrade", 1, optoffset(WiFiHostSSID), NULL, NULL, NULL},        // Thinmoo_Smart     Thinmoo_Host
    {"WiFiHostPasswd", sizeof(g_syscfg.WiFiHostPasswd), "123456789", 1, optoffset(WiFiHostPasswd), NULL, NULL, NULL},  // joinrobot123./   joinrobot123./
#else
    {"WiFiHostSSID", sizeof(g_syscfg.WiFiHostSSID), "Thinmoo_Smart", 1, optoffset(WiFiHostSSID), NULL, NULL, NULL},        // Thinmoo_Smart     Thinmoo_Host
    {"WiFiHostPasswd", sizeof(g_syscfg.WiFiHostPasswd), "joinrobot123./", 1, optoffset(WiFiHostPasswd), NULL, NULL, NULL},  // joinrobot123./   joinrobot123./
#endif
    {"SectorMfkey", sizeof(g_syscfg.SectorMfkey), "FFFFFFFFFFFF", 1, optoffset(SectorMfkey), NULL, NULL, NULL},
    {"des3_key", sizeof(g_syscfg.des3_key), "thinmoo.20141001", 1, optoffset(des3_key), NULL, NULL, NULL},
};

static int_load_t s_params_int[] = {
    //配置名称                  缺省值		enable_restore	偏移                              最大值         最小值
    {"watchdog", 1, 1, optoffset(m_watchdog), 1, 0},
    {"DevType", DEVICE_TYPE_VALUE, 1, optoffset(DevType), 100, 0},
    {"DoorCount", 1, 1, optoffset(DoorCount), 56, 1},
    {"YunGetInterval", 5, 1, optoffset(YunGetInterval), 1024, 1},
    {"DHCP_Mode", 0, 1, optoffset(DHCP_Mode), 1, 0},
    /* MQTT端口 */
    {"MqttPort", 1883, 1, optoffset(MqttPort), 65535, 0},
    {"RfidType", TYPE_AB, 1, optoffset(RfidType), 5, 0},
    {"CardVerifyType", CARD_NUMBER_OR_SECTOR, 1, optoffset(CardVerifyType), CARD_NUMBER_DEFAULT, 0},
    {"DisableCopyCard", OPEN_MODE, 1, optoffset(DisableCopyCard), 2, 0},
#if CONFIG_DEVTYPE_ACCESS_CTL
    /*rs485梯控*/
    {"EnableEle485", 0, 1, optoffset(EnableEle485), 1, 0},
#endif  
    {"lock_or_switch", DEV_LOCK, 1, optoffset(lock_or_switch), 1, 0},
    {"open_lock_time", 5, 1, optoffset(open_lock_time), 255, 1},
    {"wg_format", 34, 1, optoffset(wg_format), 255, 1},
    {"DeviceID", 1, 1, optoffset(DeviceID), 255, 0},
    {"mfsectoraddr", 1, 1, optoffset(mfsectoraddr), 16, 0},
    {"admin_password", 0, 1, optoffset(admin_password), 999999, 0},
#if (DEVICE_TYPE == DEV_LOCKER)
    {"max_count", 1000, 1, optoffset(max_count), 1000, 0},
    {"phone_count", 0, 1, optoffset(phone_count), 1000, 0},
    {"card_count", 0, 1, optoffset(card_count), 1000, 0},  
    {"net_password", 20141001, 1, optoffset(net_password), 99999999, 0}, 
    {"nb_wakeup_flag", 1, 1, optoffset(nb_wakeup_flag), 2, 0},
#else
    {"max_count", USERS_MAX, 1, optoffset(max_count), 10000, 0},   // USERS_MAX
    {"card_max_count", CARDS_MAX, 1, optoffset(card_max_count), CARDS_MAX, 0},
    {"phone_count", 0, 1, optoffset(phone_count), USERS_MAX, 0},
    {"card_count", 0, 1, optoffset(card_count), CARDS_MAX, 0},
    {"user_time_count", 0, 1, optoffset(user_time_count), 1000, 0},
    {"gpio_relay_cfg", RELAY_LOCK_LOW, 1, optoffset(gpio_relay_cfg), 3, 0},
    // {"card_type", 3, 1, optoffset(card_type), 3, 1},
    // {"copy_protection", 1, 1, optoffset(copy_protection), 4, 1},
    {"net_password", 20141001, 1, optoffset(net_password), 99999999, 0}, 
    {"nb_wakeup_flag", 1, 1, optoffset(nb_wakeup_flag), 2, 0},
    {"log_count",           0,      1,      optoffset(log_count),               CARDS_MAX,  0},
    {"user_count",           0,      1,      optoffset(user_count),               USERS_MAX,  0},
    
    {"ibeacon_mode_status", 1,      1,      optoffset(ibeacon_mode_status),     3,          0},
#endif 
    {"is_enter_upgrade_mode", 0,      1,      optoffset(is_enter_upgrade_mode),     1,          0},
    {"is_reg_card", 0,      1,      optoffset(is_reg_card),     1,          0},
    {"is_del_card", 0,      1,      optoffset     (is_del_card),     1,          0},
    {"is_enter_manger", 0,      1,      optoffset(is_enter_manger),     1,          0},
    {"enter_eid_mode_start", 0,      1,      optoffset(enter_eid_mode_start),     1,          0},
    {"enter_eid_mode", 0,      1,      optoffset(enter_eid_mode),     1,          0},

    {"work_mode",           0,          1,  optoffset(work_mode),             2,          0},
    {"card_order",          1,          1,  optoffset(card_order),            2,          0},
    {"admin_card",          999999999,  1,  optoffset(admin_card),            999999999,  0},

    {"WGOutType",           0,          1,  optoffset(WGOutType),             2,      0},
    {"WGOutOrder",          1,          1,  optoffset(WGOutOrder),            2,      0},
    {"VirtualCard",         0,          1,  optoffset(VirtualCard),           0,      0}, 
    {"normally_op_or_cl",   Normal_Instruction,          1,  optoffset(normally_op_or_cl),     5,      0}, 
#if (DEVICE_TYPE == DEV_READER) 
    {"host_Or_reader_Mode", READER_MODE,          1,  optoffset(host_Or_reader_Mode),   3,      0}, 
#else
    {"host_Or_reader_Mode", HOST_MODE,          1,  optoffset(host_Or_reader_Mode),   3,      0}, 
#endif  
    {"file_table_version", TABLE_VER,          1,  optoffset(file_table_version),   255,      0},
    {"iic_slave_addr", RFID_SLAVE_ADDR_SL2823,          1,  optoffset(iic_slave_addr),   255,      0},
    {"wgInPwdFmt", SINGLE_KEY_VALUE,          1,  optoffset(wgInPwdFmt),   2,      0},
    {"door_sensor_mode", DOOR_SENSOR_NO,          1,  optoffset(door_sensor_mode),   3,      0},
    {"pilot_lamp_mode", LED_NORMAL_MODE,          1,  optoffset(pilot_lamp_mode),   3,      0},
    {"check_in", 0xff,          1,  optoffset(check_in),   0xff,      0},
    {"m_lock_status", 0, 1, optoffset(m_lock_status), 1, 0},
    {"reg_card_mode", APP_NETWORK_MODE, 1, optoffset(reg_card_mode), 1, 0},
    {"m_log_time", 0, 1, optoffset(m_log_time), 0xffffffff, 0},
    {"WiegandDataMode", 1, 1, optoffset(WiegandDataMode), 1, 0},
    {"CpuVerificationMode", CPU_NOVERIFICATION_MODE, 1, optoffset(CpuVerificationMode), 2, 0},
    #if (ENABLE_OFFLINE_DEVICE)
    {"ble_tx_pwr_lvl", BLE_PWR_LVL_VALUE, 1, optoffset(ble_tx_pwr_lvl), ESP_PWR_LVL_P18, 0},
    {"ble_advertising_time", BLE_ADVERTISING_TIMEL_VALUE, 1, optoffset(ble_advertising_time), 2550, 0},
    {"ibeacon_tx_pwr_lvl", BLE_PWR_LVL_VALUE, 1, optoffset(ibeacon_tx_pwr_lvl), ESP_PWR_LVL_P18, 0},
    {"ibeacon_advertising_time", IBEACON_ADVERTISING_TIMEL_VALUE, 1, optoffset(ibeacon_advertising_time), 2550, 0},
    #endif
};

#define PARAM_STRING_COUNT (sizeof(s_params_str) / sizeof(s_params_str[0]))
#define PARAM_INT_COUNT (sizeof(s_params_int) / sizeof(s_params_int[0]))

int tinysyscfg_init(config_t *syscfg)
{
    int ret_status = TINYSYSCFG_RET_STS_FILED;
    int filelen = 0;
    #if (CFG_INFO_DEBUG)
    UM_DEBUG("%s-----config_t size:%d.  L----%d \r\n", __func__,sizeof(config_t),__LINE__);
    #endif
    do
    {
        if (NULL == syscfg)
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("%s-----Param error.  L----%d \r\n", __func__,__LINE__);
            #endif
            break;
        }
        if (s_cfgfile > 0)
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("%s----- Had init it before L----%d\r\n", __func__,__LINE__);
            #endif
            break;
        }
        syscfg = tinysyscfg_get_default_value(syscfg);
        // Check if destination file exists before renaming
#if (CPY_CFG_INFO_ENABLE)
        bool sys_init_finish_flag = false;
        for(int i=0;i<2;i++)
        {
            switch(i)
            {
                case 0:
                {
                    // struct stat st;
                    // UM_DEBUG("11111111111 um_fs_exist\r\n");
                    if (um_fs_exist(DEFAULT_SYSCFG_FILENAME) != 1) //文件不存在
                    {
                        #if (CFG_INFO_DEBUG)
                        UM_DEBUG("This is the firsh time we init the devices\r\n");
                        #endif
                        ret_status = TINYSYSCFG_RET_STS_FIRSTINIT;
                        break;
                    }
                    filelen = um_fs_filesize(DEFAULT_SYSCFG_FILENAME);
                    #if (CFG_INFO_DEBUG)
                        UM_DEBUG("main file size:%d.L-----%d\r\n", filelen, __LINE__);
                    #endif 
                    // DEFAULT_FOPENFILE_READFILESIZE(DEFAULT_SYSCFG_FILENAME, s_cfgfile, filelen);
                    if (filelen < DEFAULT_SYSCFG_DATA_MINLEN)
                    {
                        #if (CFG_INFO_DEBUG)
                        UM_DEBUG("!!!!!!!! PLS make sure this is the first we open this main config file !   filelen: %d\r\n", filelen);
                        #endif
                        ret_status = TINYSYSCFG_RET_STS_FIRSTINIT;
                        break;
                    }
                    else
                    {
                        if(tinysyscfg_loadcfg(syscfg) < 0)//config load失败
                        {
                            #if (CFG_INFO_DEBUG)
                               UM_DEBUG("tinysyscfg_loadcfg failed.\r\n");
                            #endif 
                            break;
                        }
                        else
                        {
                            if(strlen((char *)syscfg->SerialNumber) < 8)
                            {
                                #if (CFG_INFO_DEBUG)
                                UM_DEBUG("main config->SerialNumber len < 8.syscfg->SerialNumber:%s\r\n", syscfg->SerialNumber);
                                #endif
                                // memcpy(syscfg->SerialNumber, default_sn, 10);
                                // memcpy(syscfg->dev_key, default_devkey, 32);
                            }
                            else{
                                sys_init_finish_flag = true;
                                ret_status = TINYSYSCFG_RET_STS_SUCCESS;
                                tinysyscfg_savecfg(syscfg);
                            }
                            break;
                        }                                                   
                    }
                }
                break;
                case 1:
                {
                    // struct stat st_cpy;
                    UM_DEBUG("3333333333333 um_fs_exist\r\n");
                    if (um_fs_exist(BACKUP_SYSCFG_FILENAME) != 1) //备份文件不存在
                    {
                        #if (CFG_INFO_DEBUG)
                        UM_DEBUG("main file and backup file does not exist.create the file\r\n");
                        #endif
                        ret_status = TINYSYSCFG_RET_STS_FIRSTINIT;
                        DEFAULT_FOPENFILE_WRITEMODE(DEFAULT_SYSCFG_FILENAME, s_cfgfile);
                        DEFAULT_FCLOSEFILE(s_cfgfile);
                        #if (CPY_CFG_INFO_ENABLE)
                        COPY_FOPENFILE_WRITEMODE(BACKUP_SYSCFG_FILENAME, s_cpy_cfgfile);
                        #endif
                        UM_DEBUG("create the file end.L-----%d\r\n", __LINE__);
                    }
                    filelen = 0;
                    UM_DEBUG("11111111 backup file size:%d.L-----%d\r\n", filelen, __LINE__);
                    filelen = um_fs_filesize(BACKUP_SYSCFG_FILENAME);
                    #if (CFG_INFO_DEBUG)
                        UM_DEBUG("backup file size:%d.L-----%d\r\n", filelen, __LINE__);
                    #endif 
                    // DEFAULT_FOPENFILE_READFILESIZE(BACKUP_SYSCFG_FILENAME, s_cpy_cfgfile, filelen);
                    if (filelen < DEFAULT_SYSCFG_DATA_MINLEN)
                    {
                        #if (CFG_INFO_DEBUG)
                        UM_DEBUG("!!!!!!!! PLS make sure this is the first we open this backup config file !   filelen: %d\r\n", filelen);
                        #endif
                        ret_status = TINYSYSCFG_RET_STS_FIRSTINIT;
                        //恢复出厂设置参数
                        syscfg = tinysyscfg_get_default_value(syscfg);
                        tinysyscfg_savecfg(syscfg);
                    }
                    else
                    {
                        if(tinysyscfg_loadcfg_copy(syscfg) < 0)//backup config load失败
                        {
                            #if (CFG_INFO_DEBUG)
                            UM_DEBUG("tinysyscfg_loadcfg_copy failed.\r\n");
                            #endif
                            //恢复出厂设置参数
                            syscfg = tinysyscfg_get_default_value(syscfg);
                            memcpy(syscfg->SerialNumber, default_sn, 10);
                            memcpy(syscfg->dev_key, default_devkey, 32);
                            tinysyscfg_savecfg(syscfg);
                        }
                        else
                        {
                            if(strlen((char *)syscfg->SerialNumber) < 8)
                            {
                                #if (CFG_INFO_DEBUG)
                                UM_DEBUG("backup config->SerialNumber len < 8.syscfg->SerialNumber:%s\r\n", syscfg->SerialNumber);
                                #endif
                                memcpy(syscfg->SerialNumber, default_sn, 10);
                                memcpy(syscfg->dev_key, default_devkey, 32);
                            }
                            tinysyscfg_savecfg(syscfg);
                            sys_init_finish_flag = true;
                            ret_status = TINYSYSCFG_RET_STS_SUCCESS;
                        }
                        break;
                    }
                }
                break;
                default:
                break;
            }
            if(sys_init_finish_flag)
            {
                #if (CFG_INFO_DEBUG)
                UM_DEBUG("load syscfg setting success!\r\n");
                #endif
                break;
            }
        }
#else
        if (um_fs_exist(DEFAULT_SYSCFG_FILENAME) != 1) //文件不存在
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("This is the firsh time we init the devices\r\n");
            #endif
            ret_status = TINYSYSCFG_RET_STS_FIRSTINIT;
            DEFAULT_FOPENFILE_WRITEMODE(DEFAULT_SYSCFG_FILENAME, s_cfgfile);
            DEFAULT_FCLOSEFILE(s_cfgfile);
        }
        filelen = um_fs_filesize(DEFAULT_SYSCFG_FILENAME);
        #if (CFG_INFO_DEBUG)
            UM_DEBUG("main file size:%d.L-----%d\r\n", filelen, __LINE__);
        #endif 
        // DEFAULT_FOPENFILE_READFILESIZE(DEFAULT_SYSCFG_FILENAME, s_cfgfile, filelen);
        if (filelen < DEFAULT_SYSCFG_DATA_MINLEN)
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("!!!!!!!! PLS make sure this is the first we open this main config file !   filelen: %d\r\n", filelen);
            #endif
            ret_status = TINYSYSCFG_RET_STS_FIRSTINIT;
            //恢复出厂设置参数
            syscfg = tinysyscfg_get_default_value(syscfg);
            memcpy(syscfg->SerialNumber, default_sn, 10);
            memcpy(syscfg->dev_key, default_devkey, 32);
            tinysyscfg_savecfg(syscfg);
        }
        else
        {
           if(tinysyscfg_loadcfg(syscfg) < 0)//config load失败
            {
                #if (CFG_INFO_DEBUG)
                    UM_DEBUG("tinysyscfg_loadcfg failed.\r\n");
                #endif 
                //恢复出厂设置参数
                syscfg = tinysyscfg_get_default_value(syscfg);
                memcpy(syscfg->SerialNumber, default_sn, 10);
                memcpy(syscfg->dev_key, default_devkey, 32);
                tinysyscfg_savecfg(syscfg);
            }
            else
            {
                if(strlen((char *)syscfg->SerialNumber) < 8)
                {
                    #if (CFG_INFO_DEBUG)
                    UM_DEBUG("main config->SerialNumber len < 8.syscfg->SerialNumber:%s\r\n", syscfg->SerialNumber);
                    #endif
                    memcpy(syscfg->SerialNumber, default_sn, 10);
                    memcpy(syscfg->dev_key, default_devkey, 32);
                    tinysyscfg_savecfg(syscfg);
                }
                else{
                    ret_status = TINYSYSCFG_RET_STS_SUCCESS;
                    // tinysyscfg_savecfg(syscfg);
                }
            } 
        }
#endif
    } while (0);
    return ret_status;
}

int tinysyscfg_uninit(config_t *syscfg)
{
    memset(syscfg, 0, sizeof(config_t));
    return 0;
}
/*
加载初始配置
*/
config_t *tinysyscfg_get_default_value(config_t *syscfg)
{
    uint32_t i = 0;
    do
    {
        if (NULL == syscfg)
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("%s----- Error param input L-----%d\r\n",__func__, __LINE__);
            #endif
            break;
        }
        for (i = 0; i < PARAM_STRING_COUNT; i++)
        {
            if (s_params_str[i].m_restore_cfg)
            {
                memcpy(((char *)syscfg) + s_params_str[i].m_offset, s_params_str[i].m_default_value, s_params_str[i].m_param_size);
                //printf("%s \r\n", ((char *)syscfg) + s_params_str[i].m_offset);
            }              
        }

        for (i = 0; i < PARAM_INT_COUNT; i++)
        {
            if (s_params_int[i].m_restore_cfg)
                memcpy(((char *)syscfg) + s_params_int[i].m_offset, &(s_params_int[i].m_default_value), 4);
        }
    } while (0);

    return syscfg;
}

/*
加载配置
*/
int tinysyscfg_loadcfg(config_t *syscfg)
{
    uint32_t temp_datalen = 0;
    int ret_status = 0;
    do
    {
        if (NULL == syscfg)
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("%s----- Param input error. L----%d\r\n",__func__, __LINE__);
            #endif
            ret_status = -1;
            break;
        }
        memset(tmp_fifo_jsonstr, 0, DEFAULTE_SYSCFG_MAXJSONSTRLEN);
        temp_datalen = um_fs_filesize(DEFAULT_SYSCFG_FILENAME); 
        UM_DEBUG("tinysyscfg_loadcfg -----> temp_datalen: %u\r\n", temp_datalen);
        // DEFAULT_FOPENFILE_READMODE(DEFAULT_SYSCFG_FILENAME, s_cfgfile);
        s_cfgfile = um_fs_open(DEFAULT_SYSCFG_FILENAME, UM_FS_RB);
        if (0 > s_cfgfile)
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("%s----haven't input syscfg before? shouldn't bee here!! L----%d \r\n",__func__, __LINE__);
            #endif
            ret_status = -1;
            break;
        }
        int read_size = um_fs_read(s_cfgfile, tmp_fifo_jsonstr, DEFAULTE_SYSCFG_MAXJSONSTRLEN);
        #if (CFG_INFO_DEBUG)
        UM_DEBUG("tmp_fifo_jsonstr len :%d ,read_size:%d, L----%d ", strlen(tmp_fifo_jsonstr), read_size, __LINE__);
        // UM_DEBUG("tinysyscfg_loadcfg  L----%d     fread the data we read is \n %s \r\n", __LINE__, read_size, tmp_fifo_jsonstr);
        #endif
        
        // DEFAULT_FOPENFILE_READFILESIZE(DEFAULT_SYSCFG_FILENAME, s_cfgfile, temp_datalen);
        if (strlen(tmp_fifo_jsonstr) < temp_datalen)
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("maybe cfg data read error,file data len is %d & we only read %d data\r\n", temp_datalen, strlen(tmp_fifo_jsonstr));
            // UM_DEBUG("the data we read is %s\r\n", tmp_fifo_jsonstr);
            #endif
        }
        if (tinysyscfg_transform_json2struct(syscfg, tmp_fifo_jsonstr))
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("cfg data transform error\r\n");
            #endif
            ret_status = -1;
            break;
        }

    } while (0);
    DEFAULT_FCLOSEFILE(s_cfgfile);
    return ret_status;
}
/*
加载配置的备份
*/
#if (CPY_CFG_INFO_ENABLE)
int tinysyscfg_loadcfg_copy(config_t *syscfg)
{
    uint32_t temp_datalen = 0;
    int ret_status = 0;
    do
    {
        if (NULL == syscfg)
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("Param input error.L----%d\r\n", __LINE__);
            #endif
            ret_status = -1;
            break;
        }
        memset(tmp_fifo_jsonstr, 0, DEFAULTE_SYSCFG_MAXJSONSTRLEN);
        temp_datalen = um_fs_filesize(BACKUP_SYSCFG_FILENAME); 
        // DEFAULT_FOPENFILE_READMODE(BACKUP_SYSCFG_FILENAME, s_cpy_cfgfile);
        s_cpy_cfgfile = um_fs_open(BACKUP_SYSCFG_FILENAME, UM_FS_RB);
        if (0 > s_cpy_cfgfile)
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("haven't input syscfg before? shouldn't bee here!! L---%d\r\n", __LINE__);
            #endif
            ret_status = -1;
            break;
        }
        int ret = um_fs_read(s_cpy_cfgfile, tmp_fifo_jsonstr, DEFAULTE_SYSCFG_MAXJSONSTRLEN);
        if(ret < 1)
        {
            #if (DEBUG)
            UM_DEBUG("%s----- fread BACKUP file failed ret is %d L---%d\r\n", __func__, ret,__LINE__);
            #endif
        }
        #if (CFG_INFO_DEBUG)
        UM_DEBUG("tmp_fifo_jsonstr len :%d  L----%d ", strlen(tmp_fifo_jsonstr), __LINE__);
        // UM_DEBUG("tinysyscfg_loadcfg_copy  L----%d    fread the data we read is \n %s \r\n", __LINE__, tmp_fifo_jsonstr);
        #endif
        
        // DEFAULT_FOPENFILE_READFILESIZE(BACKUP_SYSCFG_FILENAME, s_cpy_cfgfile, temp_datalen);
        if (strlen(tmp_fifo_jsonstr) < temp_datalen)
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("maybe backups cfg data read error,file data len is %d & we only read %d data\r\n", temp_datalen, strlen(tmp_fifo_jsonstr));
            // UM_DEBUG("the data we read is %s\r\n", tmp_fifo_jsonstr);
            #endif
        }
        if (tinysyscfg_transform_json2struct(syscfg, tmp_fifo_jsonstr))
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("backups cfg data transform error\r\n");
            #endif
            ret_status = -1;
            break;
        }
    } while (0);
    DEFAULT_FCLOSEFILE(s_cpy_cfgfile);
    return ret_status;
}
#endif
/*
保存配置
*/
config_t *tinysyscfg_savecfg(config_t *syscfg)
{
    do
    {
        if (NULL == syscfg)
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("%s--- Param input error.L----%d \r\n", __func__,__LINE__);
            #endif
            break;
        }
        memset(tmp_fifo_jsonstr, 0, DEFAULTE_SYSCFG_MAXJSONSTRLEN);
        // int errNum = 0;
        int filelen = um_fs_filesize(DEFAULT_SYSCFG_FILENAME);
        #if (CFG_INFO_DEBUG)
            UM_DEBUG("%s------>main file size:%d.L-----%d\r\n", __func__, filelen, __LINE__);
        #endif
        s_cfgfile = um_fs_open(DEFAULT_SYSCFG_FILENAME, UM_FS_WRB/*UM_FS_RBPLUS*/);
        if (0 > s_cfgfile)
        {
            // errNum = errno;
            #if (CFG_INFO_DEBUG)
            // UM_DEBUG("%s---- haven't input syscfg before? shouldn't bee here!! errNum:%d, reason:%s. L----%d\r\n", __func__,errNum,strerror(errNum),__LINE__);
            UM_DEBUG("%s---- haven't input syscfg before? shouldn't bee here!! L----%d\r\n", __func__,__LINE__);
            #endif
            
            DEFAULT_FOPENFILE_WRITEMODE(DEFAULT_SYSCFG_FILENAME, s_cfgfile);
            DEFAULT_FCLOSEFILE(s_cfgfile);
            s_cfgfile = um_fs_open(DEFAULT_SYSCFG_FILENAME, UM_FS_WRB/*UM_FS_RBPLUS*/);//创建文件后，尝试再次打开
            if (0 > s_cfgfile)
            {
                // errNum = errno;
                #if (CFG_INFO_DEBUG)
                // UM_DEBUG("%s---- again haven't input syscfg before? shouldn't bee here!! errNum:%d, reason:%s. L----%d\r\n", __func__,errNum,strerror(errNum),__LINE__);
                UM_DEBUG("%s---- again haven't input syscfg before? shouldn't bee here!!  L----%d\r\n", __func__,__LINE__);
                #endif
                break;//打开文件失败，则创建文件，再保存内容至文件中
            }
            // break;
        }
        if (tinysyscfg_transform_struct2json(syscfg, tmp_fifo_jsonstr))
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("%s--- json data transform error L----%d\r\n", __func__,__LINE__);
            #endif
            break;
        }
        UM_DEBUG("main tmp_fifo_jsonstr total %d \r\n", strlen(tmp_fifo_jsonstr));
        // fseek(s_cfgfile, 0, SEEK_SET);
        #if (DEBUG)
        int offset_t = um_fs_seek(s_cfgfile,0,UM_FS_SEEK_CUR);//
        UM_DEBUG("main   offset_t:%d", offset_t);
        #endif
        int ret = um_fs_write(s_cfgfile, tmp_fifo_jsonstr, strlen(tmp_fifo_jsonstr));
        #if (CFG_INFO_DEBUG)
            UM_DEBUG("total %d data ret is %d\r\n", strlen(tmp_fifo_jsonstr), ret);
        #endif
        if(ret < 1)
        {
            // errNum = errno;
            #if (CFG_INFO_DEBUG)
            // UM_DEBUG("main cfg data write error,fwrite ret is %d, errNum:%d,reason:%s [L]---%d\r\n", ret, errNum,strerror(errNum),__LINE__);
            UM_DEBUG("main cfg data write error,fwrite ret is %d [L]---%d\r\n", ret,__LINE__);
            #endif
            #if (CPY_CFG_INFO_ENABLE)
            DEFAULT_FCLOSEFILE(s_cfgfile);
            #endif
            break;
        }
        #if (DEBUG)
        offset_t = um_fs_seek(s_cfgfile,0,UM_FS_SEEK_CUR);//
        UM_DEBUG("111111main   offset_t:%d", offset_t);
        #endif
        // fflush(s_cfgfile);
        // fsync(fileno(s_cfgfile));
        #if (CPY_CFG_INFO_ENABLE)
        um_fs_close(s_cfgfile); //DEFAULT_FCLOSEFILE(s_cfgfile);
        #endif
#if (CPY_CFG_INFO_ENABLE)
        filelen = 0;
        filelen = um_fs_filesize(BACKUP_SYSCFG_FILENAME);
        #if (CFG_INFO_DEBUG)
            UM_DEBUG("%s------>backup file size:%d.L-----%d\r\n", __func__, filelen, __LINE__);
        #endif              
        s_cpy_cfgfile = um_fs_open(BACKUP_SYSCFG_FILENAME, UM_FS_WRB/*UM_FS_RBPLUS*/);
        if (0 > s_cpy_cfgfile)
        {
            // errNum = errno;
            #if (CFG_INFO_DEBUG)
            // UM_DEBUG("%s--- backup haven't input syscfg before? shouldn't bee here!! errNum:%d, reason:%s. L----%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
            UM_DEBUG("%s--- backup haven't input syscfg before? shouldn't bee here!!  L----%d\r\n",__func__,__LINE__);
            #endif
            #if (CPY_CFG_INFO_ENABLE) // 备份文件不存在则新建一个
            COPY_FOPENFILE_WRITEMODE(BACKUP_SYSCFG_FILENAME, s_cpy_cfgfile);
            #endif
            s_cpy_cfgfile = um_fs_open(BACKUP_SYSCFG_FILENAME, UM_FS_WRB/*UM_FS_RBPLUS*/);
            if(0 > s_cpy_cfgfile)
            {
                // errNum = errno;
                #if (CFG_INFO_DEBUG)
                //  UM_DEBUG("%s--- again backup haven't input syscfg before? shouldn't bee here!! errNum:%d, reason:%s. L----%d\r\n",__func__,errNum,strerror(errNum),__LINE__);
                UM_DEBUG("%s--- again backup haven't input syscfg before? shouldn't bee here!! L----%d\r\n",__func__,__LINE__);
                #endif
                break;
            }
        }
        #if (DEBUG)
        offset_t = 0;
        offset_t = um_fs_seek(s_cpy_cfgfile,0,UM_FS_SEEK_CUR);//
        UM_DEBUG("backup   offset_t:%d", offset_t);
        #endif
        int ret_cpy = um_fs_write(s_cpy_cfgfile, tmp_fifo_jsonstr, strlen(tmp_fifo_jsonstr));
        #if (CFG_INFO_DEBUG)
        UM_DEBUG("backup total %d data ret_cpy is %d\r\n", strlen(tmp_fifo_jsonstr), ret_cpy);
        // UM_DEBUG("backup tmp_fifo_jsonstr:%s\r\n", tmp_fifo_jsonstr);
        #endif
        if(ret_cpy < 1)
        {
            // errNum = errno;
            #if (CFG_INFO_DEBUG)
            // UM_DEBUG("backup cfg data write error,fwrite ret_cpy is %d, errNum:%d,reason:%s [L]---%d\r\n", ret_cpy, errNum,strerror(errNum),__LINE__);
            UM_DEBUG("backup cfg data write error,fwrite ret_cpy is %d [L]---%d\r\n", ret_cpy, __LINE__);
            #endif
        }
        #if (DEBUG)
        offset_t = um_fs_seek(s_cpy_cfgfile,0,UM_FS_SEEK_CUR);//
        UM_DEBUG("11111 backup   offset_t:%d", offset_t);
        #endif
        // fflush(s_cpy_cfgfile);
        // fsync(fileno(s_cpy_cfgfile));       
        um_fs_close(s_cpy_cfgfile); //DEFAULT_FCLOSEFILE(s_cpy_cfgfile);
#endif
    } while (0);
#if (!CPY_CFG_INFO_ENABLE)
    DEFAULT_FCLOSEFILE(s_cfgfile);
#endif   
    return syscfg;
}

/*
结构体json化
*/
#ifndef USE_LIBCJSON_API
json_gen_result_t result;
#endif
int tinysyscfg_transform_struct2json(config_t *syscfg, char *jsonstr)
{
    int ret_status = -1;
#ifndef USE_LIBCJSON_API
    char tmp[64] = {0};
#endif
    uint32_t i = 0;
    do
    {
        if (NULL == syscfg || NULL == jsonstr)
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("Param input error(%s:L------%d)\r\n", __FUNCTION__, __LINE__);
            UM_DEBUG("syscfg is %p jsonstr is %p\r\n", syscfg, jsonstr);
            #endif
            break;
        }
        else
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("Param input right(%s:L-----%d)\r\n", __FUNCTION__, __LINE__);
            #endif
        }
#ifdef USE_LIBCJSON_API
        /*create json string root*/
        cJSON *root;
        root = cJSON_CreateObject();
        if (!root)
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("get root faild !\n");
            #endif
            break;
        }
        for (i = 0; i < PARAM_STRING_COUNT; i++)
        {
            #if (DEBUG)
            UM_DEBUG("get %s value %s\r\n", s_params_str[i].m_param_name, ((char *)syscfg) + s_params_str[i].m_offset);
            #endif
            cJSON_AddStringToObject(root, s_params_str[i].m_param_name, ((char *)syscfg) + s_params_str[i].m_offset);
        }

        for (i = 0; i < PARAM_INT_COUNT; i++)
        {
            // int32_t temp_val = 0;
            int32_t temp_val = 0;
            memcpy(&temp_val, ((char *)syscfg) + s_params_int[i].m_offset, 4);
            #if (DEBUG)
            UM_DEBUG("get %s value %d\r\n", s_params_int[i].m_param_name, temp_val);
            #endif
            cJSON_AddNumberToObject(root, s_params_int[i].m_param_name, temp_val);
        }
        char *str = cJSON_PrintUnformatted(root);
        if (str)
        {
            strcpy(jsonstr, str);
            // printf("encode json str:%s\r\n", jsonstr);
            // memcpy(jsonstr,str, strlen(str));
            cJSON_free(str);
        }
        
        if (root)
            cJSON_Delete(root);
        #if (CFG_INFO_DEBUG)
        // UM_DEBUG("encode json str:%s\r\n", jsonstr);
        #endif
        ret_status = 0;
#else
        json_gen_str_t jstr = {};
        memset(&jstr, 0, sizeof(json_gen_str_t));
        json_gen_str_start(&jstr, tmp, sizeof(tmp), flush_str, &result);

        json_gen_start_object(&jstr);

        for (i = 0; i < PARAM_STRING_COUNT; i++)
        {
            json_gen_obj_set_string(&jstr, s_params_str[i].m_param_name, ((char *)syscfg) + s_params_str[i].m_offset);
        }

        for (i = 0; i < PARAM_INT_COUNT; i++)
        {
            int temp_val = 0;
            memcpy(&temp_val, ((char *)syscfg) + s_params_int[i].m_offset, 4);
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("get %s value %d\r\n", s_params_int[i].m_param_name, temp_val);
            #endif
            json_gen_obj_set_int(&jstr, s_params_int[i].m_param_name, temp_val);
        }
        json_gen_end_object(&jstr);
        json_gen_str_end(&jstr);
        ret_status = OS_SUCCESS;
        memcpy(jsonstr, result.buf, result.offset);
        #if (CFG_INFO_DEBUG)
        UM_DEBUG("########## JSON STR is %s\r\n", jsonstr);
        #endif
#endif
    } while (0);
    return ret_status;
}

/*
json数据解析
*/
int tinysyscfg_transform_json2struct(config_t *syscfg, char *jsonstr)
{
    int ret_status = -1;
    #ifndef USE_LIBCJSON_API
    char str_val[128];
    #endif
    int int_val = 0;
    uint32_t i = 0;
    do
    {
        if (NULL == syscfg || NULL == jsonstr)
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("%s--- Param input error\r\n", __func__);
            #endif
            break;
        }
#ifdef USE_LIBCJSON_API
        cJSON *root = cJSON_Parse(jsonstr);
        if (!root)
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("%s---- get root faild !\n", __func__);
            #endif
            break;
        }
#if (DEBUG)
        UM_DEBUG("#######################\r\n");
        UM_DEBUG("decode the param :\r\n");
#endif
        cJSON *srcdata;
        for (i = 0; i < PARAM_STRING_COUNT; i++)
        {
            srcdata = cJSON_GetObjectItem(root, s_params_str[i].m_param_name);
            if (NULL != srcdata && srcdata->type == cJSON_String)
            {
                #if (DEBUG)
                UM_DEBUG("%s=%s\r\n", s_params_str[i].m_param_name, srcdata->valuestring);
                #endif
                memset(((char *)syscfg) + s_params_str[i].m_offset, 0, s_params_str[i].m_param_size);
                strcpy(((char *)syscfg) + s_params_str[i].m_offset, srcdata->valuestring);
                // memcpy(((char *)syscfg) + s_params_int[i].m_offset, &srcdata->valuestring, strlen(srcdata->valuestring));
                // printf("%s \r\n", ((char *)syscfg) + s_params_str[i].m_offset);
            }
        }

        for (i = 0; i < PARAM_INT_COUNT; i++)
        {
            srcdata = cJSON_GetObjectItem(root, s_params_int[i].m_param_name);
            if (NULL != srcdata && srcdata->type == cJSON_Number)
            {
                #if (DEBUG)
                UM_DEBUG("%s=%d\r\n", s_params_int[i].m_param_name, srcdata->valueint);
                #endif
                memcpy(((char *)syscfg) + s_params_int[i].m_offset, &srcdata->valueint, sizeof(int_val));
            }
        }
        #if (DEBUG)
        UM_DEBUG("#######################\r\n");
        #endif
        if (root)
            cJSON_Delete(root);
        ret_status = 0;

#else
        jparse_ctx_t jctx;
        if (json_parse_start(&jctx, jsonstr, strlen(jsonstr)) != OS_SUCCESS)
        {
            #if (CFG_INFO_DEBUG)
            UM_DEBUG("Parser failed\n");
            #endif
            break;
        }
#if (CFG_INFO_DEBUG)
        UM_DEBUG("#######################\r\n");
        UM_DEBUG("decode the param :\r\n");
#endif
        for (i = 0; i < PARAM_STRING_COUNT; i++)
        {
            if (OS_SUCCESS == json_obj_get_string(&jctx, s_params_str[i].m_param_name, str_val, sizeof(str_val)))
            {
                #if (CFG_INFO_DEBUG)
                UM_DEBUG("%s=%s\r\n", s_params_str[i].m_param_name, str_val);
                #endif
                memcpy(((char *)syscfg) + s_params_str[i].m_offset, str_val, s_params_str[i].m_param_size);
            }
        }

        for (i = 0; i < PARAM_INT_COUNT; i++)
        {

            if (OS_SUCCESS == json_obj_get_int(&jctx, s_params_int[i].m_param_name, &int_val))
            {
                #if (CFG_INFO_DEBUG)
                UM_DEBUG("%s=%d\r\n", s_params_str[i].m_param_name, int_val);
                #endif
                memcpy(((char *)syscfg) + s_params_int[i].m_offset, &int_val, sizeof(int_val));
            }
        }
        #if (CFG_INFO_DEBUG)
        UM_DEBUG("#######################\r\n");
        #endif
        ret_status = json_parse_end(&jctx);
        #if (CFG_INFO_DEBUG)
        UM_DEBUG("########ret_status: %d\r\n",ret_status);
        #endif
#endif
    } while (0);
    return ret_status;
}

config_t *db_dev_info_get(void)
{
	return &g_syscfg;
}
#endif

