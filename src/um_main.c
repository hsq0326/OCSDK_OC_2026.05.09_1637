#include <string.h>
#include <stdio.h>
#include "um_sys.h"
#include "um_errno.h"
#include "um_os.h"
#include "um_file.h"
#include "securec.h"
#include "um_sys_demo.h"
#include "um_ril.h"
#include "um_ril_demo.h"
#include "um_uart.h"
// #include "um_gpio_demo.h"
// #include "um_file_demo.h"
#include "um_uart_demo.h"
#include "um_sms.h"
#include "um_usb.h"
#include "um_oc_custom_at_cmd.h"
#ifdef CFG_MIDEA_OC_ENABLE
#include "um_midea_func.h"
#endif
#include "soc_mem.h"

#include "db.h"
#include "connect_tcp.h"
#include "wg_key.h"
#include "user_timer.h"
#include "tinysyscfg.h"
#include "tinydb_user.h"
#include "event_log.h"
#include "file_clock.h"
#include "mcu_comm.h"
#include "mcu_sync_cmd.h"
#include "user.h"
#include "comm.h"
#include "pcf8563.h"
#include "i2c_shared.h"
#if (TOUCH_KEY)
#include "iic_key.h"
#endif
#include "connect_mqtt_cuiot.h"
#include "bmp581.h"
#include "bmi160_adapter.h"
#include "elevator_floor.h"

typedef void (*CreateQueueFunction_t)(void);

#define TASK_PRIORITY_UM_OCPU          (15)
#define STACK_UM_OCPU   0x4000
#define STACK_UM_EVENT   0x2000

#define iot_task_def(TASKNAME, ENTRYPOINT, PRIORITY, STACKSIZE, SWMEM, QUEUECREATE, QUEUEDELETE) \
    {TASKNAME, ENTRYPOINT, ((PRIORITY) + 9), STACKSIZE, SWMEM, QUEUECREATE, QUEUEDELETE}

#ifndef unused
#define unused(var) do { (void)(var); } while (0)
#endif

typedef struct {
    const char             *name_p;
    osThreadFunc_t          entry_fn_p;
    uint16_t                priority;
    uint16_t                stack_size;
    uint16_t                mem_pool;
    CreateQueueFunction_t   create_queue_fn_p;
    CreateQueueFunction_t   delete_queue_fn_p;
} iot_task_definition_t;
extern void um_ntp_demo(void);
extern int tcp_client_demo(void);
#ifdef CFG_JHL_OC_ENABLE
extern void app_main_entry(void);
#endif
#ifdef CFG_MIDEA_OC_ENABLE
extern int ms_main(void);
extern void media_set_license(void);
#endif
//test app program a
#ifdef SUPPORT_APP_PROGRAM_A
#include "customer_app.h"
#endif

//test app program a end
void um_opencpu_main_entry(void *argument)
{
    unused(argument);
    //can run demo here
#ifdef CFG_JHL_OC_ENABLE
    app_main_entry();
#elif CFG_MIDEA_OC_ENABLE
    int flag = -1;
    flag = get_mideafac_flag();
    if(flag == 1)
    {
        ms_main();
    }
#else
    #if 1
    um_uart1_init_demo();
    um_uart_write(UM_UART_DEV_1, "UM_UART_DEV_1\n", 15, 0);
    UM_DEBUG("\n ------um_opencpu_main_entry-------- \n");
    // UM_DEBUG("dev_info_t size: %u\n", sizeof(config_t));
    soc_mem_info info = {0};
    uapi_mem_get_info(&info);
    UM_DEBUG("total: %u\n", info.total);
    UM_DEBUG("used: %u\n", info.used);
    UM_DEBUG("free: %u\n", info.free);
    UM_DEBUG("free_node_num: %u\n", info.free_node_num);
    UM_DEBUG("used_node_num: %u\n", info.used_node_num);
    UM_DEBUG("max_free_node_size: %u\n", info.max_free_node_size);
    UM_DEBUG("malloc_fail_count: %u\n", info.malloc_fail_count);
    UM_DEBUG("peek_size: %u\n", info.peek_size);
    
    mcu_uart_init();
    status_parm_init();
    um_sys_get_imei(g_status->imei, 32);
    #if (!ENABLE_NV_SAVE_CONFIGINFO)
    gpio_init();
    #if (RTC)
    um_i2c_init();
    #endif
    i2c_shared_init();
    #endif
    um_configure_set_net_disc(true); // set cfun0//um_set_and_wait_cfun_result_t(0);
    at_set_service_state(0);
    #if (ENABLE_NV_SAVE_CONFIGINFO)
    dev_att_proc();
    gpio_init();
    #if (RTC)
    um_i2c_init();
    #endif
    i2c_shared_init();
    // UM_DEBUG("YunServer: %s\n", db_dev_info_get()->YunServer);
    // UM_DEBUG("SerialNumber: %s\n", db_dev_info_get()->SerialNumber);
    #else
    int initcfg_ret = tinysyscfg_init(&g_syscfg);
    UM_DEBUG("initcfg_ret:%d \n", initcfg_ret);
    if (initcfg_ret == TINYSYSCFG_RET_STS_FIRSTINIT /*|| (0 == memcmp(g_syscfg.SerialNumber, "1234567890", 10))*/)
    {
        UM_DEBUG("The serial number is not written to the device\r\n");
        // UM_DEBUG("---------------------------------------------");
        // tinysyscfg_savecfg(&g_syscfg);
        // UM_DEBUG("---------------------------------------------");
    }
    else
    {
    }
    #endif
    /* 初始化同步命令模块并执行命令序列获取从机信息 */
    #if 1
    if (sync_cmd_init() == 0) {
        char dev_sn[16] = {0};
        char dev_info[64] = {0};
        uint8_t dev_key[64] = {0};
        cmd_result_t result;
        
        /* 1. 获取序列号 */
        result = sync_cmd_execute(SUB_CMD_VER, dev_sn, sizeof(dev_sn));
        UM_DEBUG("Get SN: %s [%s]\n", dev_sn, sync_cmd_result_str(result));
        if (result == CMD_RESULT_OK) {
            memcpy(g_syscfg.SerialNumber, dev_sn, 11);
        } else {
            /* 获取失败，使用默认值 */
            memcpy(g_syscfg.SerialNumber, "4285960124", 11);
        }
        /* 2. 获取设备信息 */
        result = sync_cmd_execute(SUB_CMD_DEV_INFO, dev_info, sizeof(dev_info));
        UM_DEBUG("Get DevInfo: [%s]\n", sync_cmd_result_str(result));
        if (result == CMD_RESULT_OK) {
            g_status->bleVersion = dev_info[5];
        }

        /* 3. 获取设备Key */
        result = sync_cmd_execute(SUB_CMD_GET_DEV_KEY, dev_key, sizeof(dev_key));
        UM_DEBUG("Get DevKey:%s [%s]\n", dev_key,sync_cmd_result_str(result));
        if (result == CMD_RESULT_OK) {
            char s_ekey[48]= {0};
            char s_devkey[48]= {0};
            uint8_t dev_key_buf[16] = {0};
            uppertolower(s_ekey, s_devkey, 32);
            StrToHex(dev_key_buf, (uint8_t *)s_devkey, 16);
            memcpy_with_netorder(&db_dev_info_get()->key[0],&dev_key_buf[0],4);
            memcpy_with_netorder(&db_dev_info_get()->key[1],&dev_key_buf[4],4);
            memcpy_with_netorder(&db_dev_info_get()->key[2],&dev_key_buf[8],4);
            memcpy_with_netorder(&db_dev_info_get()->key[3],&dev_key_buf[12],4);
            // memcpy(g_syscfg.dev_key, dev_key, 32);
        }
        mcu_send_heartbeat();
    } else {
        UM_DEBUG("sync_cmd_init failed!\n");
        /* 初始化失败，使用默认SN */
        memcpy(g_syscfg.SerialNumber, "4285960124", 11);
    }
    // sync_cmd_uninit();
    #else
    uint32_t start_tick = osKernelGetTickCount();
    static char dev_sn[16] = {0};
    uint8_t send_data = SUB_CMD_VER;
    send2slave(&send_data, 1, SUB_CMD_VER, 0);
    // 轮询检查全局变量（需要修改mcu_comm.c将接收到的SN存入全局变量）
    while ((osKernelGetTickCount() - start_tick) < POLLING_TIMEOUT_MS) {
        // 检查是否收到SN（通过全局标志或变量）
        
        if (g_sn_received) {
            memcpy(dev_sn, g_sn_buffer, 11);
            UM_DEBUG("SN received: %s\n", dev_sn);
            break;
        }
        osDelay(10);
    }

    if (!g_sn_received) {
        UM_DEBUG("SN polling timeout\n");
        memcpy(g_syscfg.SerialNumber, "1234567891", 11);
    } else {
        memcpy(g_syscfg.SerialNumber, g_sn_buffer, 11);
    }
    // memcpy(g_syscfg.SerialNumber, "4285960124", 11);
    #endif
    UM_DEBUG("g_syscfg.SerialNumber:%s \n", g_syscfg.SerialNumber);
    g_status->net_type = 2;
    #if (ENABLE_NV_SAVE_CONFIGINFO)
    memcpy(g_status->ClientID, g_status->imei, sizeof(g_status->imei));
    // strcpy((char *)g_syscfg.FirmVer, MAINVERSION);
    UM_DEBUG("\n g_status.ClientID:%s \n", g_status->ClientID);
    tinysyscfg_savecfg(&g_syscfg);
    #else
    memcpy(g_syscfg.ClientID, g_status->imei, sizeof(g_status->imei));
    // strcpy((char *)g_syscfg.FirmVer, MAINVERSION);
    UM_DEBUG("\n g_syscfg.ClientID:%s \n", g_syscfg.ClientID);
    #endif
    // um_ril_demo();
    // tcp_client_demo();
    check_relay_open(g_syscfg.open_lock_time);
    #if (DEV_TIME_REAL)
    real_time_create_queue();
    #endif
    ostimer_init();
    base_ostimer_init();
    filemtuex_init();
    // log_filemtuex_init();
    #if (CARD_DB_ENABLE)
    cards_init();
    #endif
    #if (USER_DB_ENABLE)  
    users_init();
    #endif
    #if (USER_TIME_DB_ENABLE)
    tiny_db_user_time_init();
    #endif
    #if (/*ENBALE_EVENT_LOG ||*/ ENBALE_EVENT_LOG_T)
    tiny_db_logs_init();
    #endif
    // um_set_and_wait_cfun_result_t(1); // set cfun1
    // osDelay(1000);
    // um_ril_auto_dial_imp();
    um_configure_set_net_disc(false);
    at_set_service_state(1);//um_ril_set_cfun(1);   
    osDelay(1000);
    um_ril_auto_dial_imp();
    // wg_key_int();

    #if (TOUCH_KEY)
    iic_key_init();
    touch_ic_detect();
    #endif
    #if (ENABLE_BMP581)
    if (bmp581_init() == 0) {
        bmp581_task_create();
    }
    #endif
    #if (ENABLE_BMI160)
    if (bmi160_adapter_init() == 0) {
        bmi160_adapter_task_create();
    }
    #endif
    #if (ENABLE_ELEVATOR_FLOOR)
    if (elevator_floor_init() == 0) {
        elevator_floor_task_create();
    }
    #endif
    
    UM_DEBUG("---------------------------------------------------\n");
    uapi_mem_get_info(&info);
    UM_DEBUG("total: %u\n", info.total);
    UM_DEBUG("used: %u\n", info.used);
    UM_DEBUG("free: %u\n", info.free);
    UM_DEBUG("free_node_num: %u\n", info.free_node_num);
    UM_DEBUG("used_node_num: %u\n", info.used_node_num);
    UM_DEBUG("max_free_node_size: %u\n", info.max_free_node_size);
    UM_DEBUG("malloc_fail_count: %u\n", info.malloc_fail_count);
    UM_DEBUG("peek_size: %u\n", info.peek_size);
    UM_DEBUG("---------------------------------------------------\n");
    comm_task_init();
    // comm_connect_loop();
    #else
    soc_mem_info info = {0};
    uapi_mem_get_info(&info);
    
    um_uart_printf("total: %u\n", info.total);
    um_uart_printf("used: %u\n", info.used);
    um_uart_printf("free: %u\n", info.free);
    um_uart_printf("free_node_num: %u\n", info.free_node_num);
    um_uart_printf("used_node_num: %u\n", info.used_node_num);
    um_uart_printf("max_free_node_size: %u\n", info.max_free_node_size);
    um_uart_printf("malloc_fail_count: %u\n", info.malloc_fail_count);
    um_uart_printf("peek_size: %u\n", info.peek_size);
    um_ril_demo();
    #endif
#endif
//test app program a
// #ifdef SUPPORT_APP_PROGRAM_A
//     global_customer_app_map.test_app_map();
// #endif
//test app program a end
}
#if (TOUCH_KEY)
volatile bool g_iic_key_flag = false;
#endif
bool g_save_syscfg_flag = false;
extern bool g_restart_flag;
void um_event_group_entry(void *argument)
{
    unused(argument);
    #if (DEV_TIME_REAL)
    uint32_t flags = 0;
    #endif
    uint32_t i2c_key_flags = 0;
    while(1)
    {
    #if (DEV_TIME_REAL) && (USER_TIME_DB_ENABLE)
        flags = Real_time_event_wait();
        if((flags & 0x1) /*&& (!g_ota_flag)*/)
        {
            Real_time_event(false);
            flags = 0;
            um_set_cfun(0);
            Check_Real_Time();
            um_set_cfun(1);
        }
    #endif
        if(g_save_syscfg_flag)
        {
            g_save_syscfg_flag = false;
            um_set_cfun(0);
            tinysyscfg_savecfg(&g_syscfg);
            um_set_cfun(1);
        }
        if(g_restart_flag)
        {
            // UM_DEBUG("\n-------------------g_restart_flag--------------------\n");
            osDelay(1000); 
            g_restart_flag = false;
            um_sys_reboot();
        }
    #if (WG_CONTROL_INPUT)
        wg_findcard();
    #endif
    #if(TOUCH_KEY)
        i2c_key_flags = i2c_key_event_wait();
        if((i2c_key_flags & 0x1) /*&& (!g_ota_flag)*/)
        {
            i2c_key_task();
            i2c_key_flags = 0;
        }
    #endif
        osDelay(50); 
    }
}

static const iot_task_definition_t g_oc_tasks[] = {
    iot_task_def("opencpu",           um_opencpu_main_entry,         TASK_PRIORITY_UM_OCPU,    (STACK_UM_OCPU), false,
        NULL,           NULL),
    iot_task_def("event_group",           um_event_group_entry,         TASK_PRIORITY_UM_OCPU-1,    (STACK_UM_EVENT), false,
        NULL,           NULL),
};

#define M_NUM_TASKS     (sizeof(g_oc_tasks) / sizeof(iot_task_definition_t))

osThreadId_t                g_oc_task_handle[M_NUM_TASKS];

void app_opencpu_init(void)
{
    /* Create queues before tasks in case they are used during initialisation. */
    for (uint8_t i = 0; i < M_NUM_TASKS; i++) {
        if (g_oc_tasks[i].create_queue_fn_p) {
            g_oc_tasks[i].create_queue_fn_p();
        }
    }

    for (uint8_t i = 0; i < M_NUM_TASKS; i++) {
        osThreadAttr_t attr;
        memset_s(&attr, sizeof(osThreadAttr_t), 0, sizeof(osThreadAttr_t));
        attr.name = g_oc_tasks[i].name_p;
        attr.stack_size = (uint16_t)(g_oc_tasks[i].stack_size);
        attr.priority = (osPriority_t)g_oc_tasks[i].priority;
        attr.affinity_mask = g_oc_tasks[i].mem_pool;
        g_oc_task_handle[i] = osThreadNew(g_oc_tasks[i].entry_fn_p, 0, &attr);

        if (g_oc_task_handle[i] == NULL) {
            // fix
        }
    }
}

void um_opencpu_entry(void)
{
    app_opencpu_init();

    return;
}

void um_opencpu_nv_config(void)
{
    /* 该函数执行的比较早，不要添加打印和复杂的耗时操作，如果需要修改默认模式，请打开注释代码 */
#if 0
    um_usb_mode_cfg_t usb_cfg = {.remote_wakeup_type = UM_USB_USE_REMOTE_WAKEUP,
                                 .ndis_dial_type = UM_USB_NDIS_E5_MODE,
                                 .net_card_type = UM_USB_PPP_RNDIS_NET_CARD};

    um_set_usb_config(&usb_cfg);
    um_ril_set_ue_autostart_mode(UM_RIL_AUTOSTART_MODE_NDIS);
#endif
    /* 配置 uart at   是否配置深睡开启XO时钟 */
#if 0
    um_set_at_uart_config(115200, 1, 1);
#endif
#ifdef CFG_UM_SMS_ENABLE
    um_sms_set_support_sms(UM_SMS_SUPPORT_ENABLE);
#endif
    return;
}

void um_opencpu_cmd_table_register(void)
{
    /* 注册新增AT命令，如果不新增AT，可以注释掉 at_cmd_oc_custom_table_register */
    //at_cmd_oc_custom_table_register();
    return;
}

