#include "db.h"
#include "tinysyscfg.h"
#include "um_nv.h"
#include "um_os.h"

app_status_t *g_status = NULL;
app_status_t *status_init(void)
{
    do
    {
        if (g_status != NULL)
            break;
        g_status = malloc(sizeof(app_status_t));
        if (NULL == g_status)
        {
            #if (DEBUG)
            printf("alloc status space failure\n");
            #endif
            break;
        }
    } while (0);
    return g_status;
}

int status_clear(void)
{
    memset(g_status, 0, STATUS_MAX_COUNT);
    return 0;
}
void status_parm_init(void)
{
    if (NULL != status_init())
    {
        #if(DEBUG)
            UM_DEBUG("app status init success!\r\n");
        #endif
        status_clear();
    }
}


// strptime.c - 从开源项目移植的简化版本
char* strptime(const char* buf, const char* fmt, struct tm* tm) 
{
    while (*fmt != '\0' && *buf != '\0') {
        if (*fmt == '%') {
            fmt++;
            switch (*fmt++) {
                case 'Y':  // 年
                    tm->tm_year = atoi(buf) - 1900;
                    buf += 4;
                    break;
                case 'm':  // 月
                    tm->tm_mon = atoi(buf) - 1;
                    buf += 2;
                    break;
                case 'd':  // 日
                    tm->tm_mday = atoi(buf);
                    buf += 2;
                    break;
                case 'H':  // 小时(24小时制)
                    tm->tm_hour = atoi(buf);
                    buf += 2;
                    break;
                case 'M':  // 分
                    tm->tm_min = atoi(buf);
                    buf += 2;
                    break;
                case 'S':  // 秒
                    tm->tm_sec = atoi(buf);
                    buf += 2;
                    break;
                default:
                    return NULL;
            }
        } else if (isspace(*fmt)) {
            fmt++;
            while (isspace(*buf)) buf++;
        } else if (*fmt++ != *buf++) {
            return NULL;
        }
    }
    return (char*)buf;
}

#if (ENABLE_NV_SAVE_CONFIGINFO)
// config_t s_dev;

config_t *db_dev_info_get(void)
{
    return &g_syscfg;
}
static void  dev_init_admin_password(void)
{
#if MODE_WEB
        g_syscfg.admin_password =  0x0;
#else
        g_syscfg.admin_password =  123456;
#endif

#if 0
        g_syscfgadmin_password =  crc16(0,(uint8_t *)g_syscfg.key_net,sizeof(g_syscfg.key_net));
        g_syscfgadmin_password = (g_syscfg.admin_password << 8 | (g_syscfg.admin_password+1)) % 1000000;
#endif
}
// const uint8_t des3_key_int[16] = {0x74, 0x68, 0x69, 0x6e, 0x6d, 0x6f, 0x6f, 0x2e, 0x32, 0x30, 0x31, 0x34, 0x31, 0x30, 0x30, 0x31}; //thinmoo.20141001
void dev_att_proc(void)
{
    int32_t ret = 0;
    uint16_t kvalue_length = 0;
    memset(&g_syscfg,0xff,sizeof(g_syscfg));
    ret = um_nv_read(UM_NV_OC_CUSTOM_KEY_ID_1, sizeof(config_t),&kvalue_length, (uint8_t *)&g_syscfg);
    if (UM_OC_ERR(UM_ERR_CODE_NV_KEY_NOT_FOUND) == ret) {
        UM_DEBUG("nv %d is not exist, will write nv\n", UM_NV_OC_CUSTOM_KEY_ID_1);
        config_t s_dev_default={
            .YunServer="203.195.207.169:6010",
            .SerialNumber="1234567890",
            .rand = 0,
            .admin_password = 0,
            .open_lock_time = 5,
            .wg_format = 34,
            .lock_or_switch = DEV_LOCK,
            .max_count = CARDS_MAX,
            .DeviceID = 0,
            .mfsectoraddr = 1,
            .card_type = TYPE_AB,
            .copy_protection = OPEN_MODE,
            .card_check_method = CARD_NUMBER_OR_SECTOR,
            .admin_card = 999999999,
            .work_mode = REAL_CARD_MODE,
            .card_order = ORDER,
            .host_Or_reader_Mode = HOST_MODE,
            .normally_op_or_cl = Normal_Instruction,
            .m_lock_status = 0,
            .WiegandDataMode = 1,
            .door_sensor_mode = DOOR_SENSOR_NO,
            .sector_relay_mode = RELAY_MODE_OPEN,
            .gpio_relay_cfg = RELAY_LOCK_HIGH,
            .wgInPwdFmt = SINGLE_KEY_VALUE,
            .door1DetectorDuration = 15,
            .enter_added_mode = 0,
            .is_reg_card = 0,
            .is_del_card = 0,
            .is_enter_manger = 0,
            .is_enter_upgrade_mode = 0,
        };
        memset(s_dev_default.mfkey, 0xff ,6);
        memset(s_dev_default.key, 0xff , 16);
        // memcpy(s_dev.att.des3_key, des3_key_int, 16);
        ret = um_nv_write(UM_NV_OC_CUSTOM_KEY_ID_1, (uint8_t *)&s_dev_default, sizeof(config_t));
        if (ret != UM_ERR_OK) {
            UM_DEBUG("write nv err %d\n", ret);
        } else {
            UM_DEBUG("write nv success %d\n", ret);
        }
        goto end;
    }
    else if (ret != UM_ERR_OK) {
        UM_DEBUG("nv %d read error\n", UM_NV_OC_CUSTOM_KEY_ID_1);
        osDelay(1000); 
        um_sys_reboot();
        return;
    }
    UM_DEBUG("nv %d read success, len %d\n", UM_NV_OC_CUSTOM_KEY_ID_1, kvalue_length);
end:
    ret = um_nv_read(UM_NV_OC_CUSTOM_KEY_ID_1, sizeof(config_t),&kvalue_length, (uint8_t *)&g_syscfg);
    // UM_DEBUG("YunServer: %s\n", g_syscfg.YunServer);
    // UM_DEBUG("SerialNumber: %s\n", g_syscfg.SerialNumber);
    UM_DEBUG("test_nv_init_or_read end.ret:%d\n", ret);
    return;
}
/*********************************************************************
 * @fn      db_dev_cfg_reinit
 *
 * @brief   配置参数初始化默认值
 *
 * @return  none
 */
void db_dev_cfg_reinit(void)
{
    uint16_t len = 0;
    int ret = um_nv_read(UM_NV_OC_CUSTOM_KEY_ID_1, sizeof(config_t), &len, (uint8_t *)&g_syscfg);
    if (ret != UM_ERR_OK) {
        UM_DEBUG("nv %d read error\n", UM_NV_OC_CUSTOM_KEY_ID_1);
        osDelay(1000); 
        um_sys_reboot();
        return;
    }
    g_syscfg.wg_work_mode = WG_INPUT;
    g_syscfg.open_lock_time = 5;
    g_syscfg.card_type = TYPE_AB;
    g_syscfg.copy_protection = OPEN_MODE; 
    g_syscfg.card_check_method = CARD_NUMBER_OR_SECTOR;                                                          
    g_syscfg.DeviceID = 0;

    g_syscfg.enter_added_mode = false;

    g_syscfg.lock_or_switch = DEV_LOCK;

    dev_init_admin_password();

    #if DEVICE_TYPE == DEV_LIFTER
        g_syscfg.wg_format = 66;
    #else
        #if (MICHINE_CARD_ID)
            g_syscfg.wg_format = 26;
        #else
            g_syscfg.wg_format = 34;
        #endif
    #endif

    g_syscfg.max_count = CARDS_MAX;

    g_syscfg.mfsectoraddr = 1;
    memset(g_syscfg.mfkey, 0xff , 6);

    if(g_syscfg.func_option == 0xFFFFFFFF)
        g_syscfg.func_option = 0;

    g_syscfg.work_mode = REAL_CARD_MODE;
    g_syscfg.admin_card = 999999999;
    g_syscfg.card_order = ORDER;

    g_syscfg.m_lock_status = 0;
    g_syscfg.host_Or_reader_Mode = HOST_MODE;
    g_syscfg.normally_op_or_cl = Normal_Instruction;

    g_syscfg.sector_relay_mode = RELAY_MODE_OPEN;

    g_syscfg.gpio_relay_cfg = RELAY_LOCK_HIGH;      //
    g_syscfg.WiegandDataMode = 1;

    g_syscfg.door_sensor_mode = DOOR_SENSOR_NO;
    g_syscfg.wgInPwdFmt = SINGLE_KEY_VALUE;

    g_syscfg.door1DetectorDuration = 15;

    ret = um_nv_write(UM_NV_OC_CUSTOM_KEY_ID_1, (uint8_t *)&g_syscfg, sizeof(config_t));
    if (ret != UM_ERR_OK) {
        UM_DEBUG("write nv err %d\n", ret);
    } else {
        UM_DEBUG("write nv success %d\n", ret);
    }
    //wg_card_int(g_syscfg.wg_work_mode);//wg_io
}

config_t *tinysyscfg_savecfg(config_t *syscfg)
{
    uint16_t len = 0;
    int ret = um_nv_write(UM_NV_OC_CUSTOM_KEY_ID_1, (uint8_t *)syscfg, sizeof(config_t));
    if (ret != UM_ERR_OK) {
        UM_DEBUG("write nv err %d\n", ret);
    } else {
        UM_DEBUG("write nv success %d\n", ret);
        ret = um_nv_read(UM_NV_OC_CUSTOM_KEY_ID_1, sizeof(config_t), &len, (uint8_t *)&g_syscfg);
        if (ret != UM_ERR_OK) {
            UM_DEBUG("nv %d read error\n", UM_NV_OC_CUSTOM_KEY_ID_1);
            osDelay(1000); 
            um_sys_reboot();
            return &g_syscfg;
        }
    }
    return &g_syscfg;
}
#endif

