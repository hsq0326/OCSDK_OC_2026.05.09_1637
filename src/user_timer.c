// #include "device_config.h"
#include "um_os.h"
#include "um_sys.h"
#include "um_rtc.h"
#include "user_timer.h"
#include "comm.h"
#include "connect_mqtt.h"
#include "wg_key.h"
#include "tinysyscfg.h"
#include "tinydb_user.h"
#include "user.h"
#include "event_log.h"
#include "file_clock.h"
#include "mcu_comm.h"
#include "db.h"

uint16_t g_led_control = 0;
uint16_t g_beep_count = 0;
#if (DEVICE_TYPE != DEV_READER)
extern uint32_t g_lock_close_timer_count;
#endif
uint16_t Key_WG_In_one_Time_cout = 0;
uint16_t Key_WG_In_Oline_Time_cout = 0;
uint16_t online_count = 0;
uint16_t g_wg_data_timer_count = 0;
uint16_t g_sensor_timer_count = 0;
#if(CLOUD_PASSWORD)
extern bool g_is_wait_cloud_password;
#endif
extern uint16_t g_file_clock_timeout;
extern bool g_restart_flag;
// uint8_t g_gpio14_low_count = 0;
// uint8_t g_gpio14_high_count = 0;
// uint8_t g_gpio15_low_count = 0;
// uint8_t g_gpio15_high_count = 0;
uint16_t g_exit_mode_timer_count = 0;
bool g_receive_heart_flag = false;
#if (USER_TIME_DB_ENABLE)
//   extern EventGroupHandle_t Real_Time_event_group;
  uint16_t Real_Time_detection = 200;  //上电初始值5s,检测一次时间表
#endif
#if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
  uint32_t s_pwd_value =0;
extern uint8_t save_key_input[KEY_BUFFER_MAX];
#endif
static bool Net_flag = false;
uint8_t Networking_flashing = 0;
void ostimer_callback(void *argument)
{
    unused(argument);
    // uint32_t *arg = (uint32_t *)argument;
#if (USER_TIME_DB_ENABLE)
    uint16_t Real_Time_cout = Real_Time_detection;
#endif   
    // UM_DEBUG("%s arg:%u", __func__, *arg);
    // UM_DEBUG("%s g_status->g_mqtt_state:%u, Networking_flashing:%d", __func__, g_status->g_mqtt_state, Networking_flashing);
    if(g_status->g_mqtt_state != 1)
    {
        ++Networking_flashing;
        if((Networking_flashing > 0) && (Networking_flashing < 2))
        {   
            led_control(LED_RED,true,0);           
        }       
        else if((Networking_flashing > 2) && (Networking_flashing < 4)) 
        {
            Networking_flashing = 0;
            um_gpio_set_level(GLED_O, UM_GPIO_LEVEL_LOW);
            um_gpio_set_level(RLED_O, UM_GPIO_LEVEL_LOW);
        }
        Net_flag = true;
    }
    if(g_status->g_mqtt_state && Net_flag && (db_dev_info_get()->normally_op_or_cl == Normal_Instruction))
    {
        Net_flag = false;  
        led_control(LED_RED,true,0); 
    }
    if(g_wg_data_timer_count > 0)
        g_wg_data_timer_count--;
    if(g_wg_data_timer_count == 1)
    {
        #if (DEBUG)
        // UM_DEBUG("%s wg_index:%u,wg_data:%llu, *arg:%u", __func__, wg_key_get_bit_count(), wg_key_get(), *arg);
        UM_DEBUG("%s wg_index:%u,wg_data:%llu\n", __func__, wg_key_get_bit_count(), wg_key_get());
        #endif
        app_check_wg_in_timer_handler();
    }
    if(g_status->comm_heart_count > 0)
        g_status->comm_heart_count--;
    if(g_status->comm_heart_count == 1)
    {
        g_status->comm_heart_count = NET_HEART_TIMEOUT;
        g_receive_heart_flag = true;
        #if (MQTT)
            mqtt_send_alive();
        #endif
    }
    if(g_receive_heart_flag && (g_status->comm_heart_count == (NET_HEART_TIMEOUT-50)))
    {
        if(g_status->comm_connect > 0)
            g_status->comm_connect--;
        g_status->comm_heart_count = 30;
        if(g_status->comm_connect == 0)
        {
            #if (DEBUG)
            UM_DEBUG("user_timer.c  g_status->comm_connect=%d.g_restart_flag\r\n", g_status->comm_connect);
            #endif
            g_restart_flag = true;
        }
    }
#if (USER_TIME_DB_ENABLE)
    if(Real_Time_cout > 0)
    {
        --Real_Time_cout;
    }
    if(Real_Time_cout == 0)
    {
        Real_Time_cout = 1200;
        // UM_DEBUG("%s------> Real_Time_cout: %d,Real_Time_detection:%d\r\n", __func__, Real_Time_cout,Real_Time_detection);
    #if (DEV_TIME_REAL)
        Real_time_event(true);//Check_Real_Time();
    #endif
    }
    Real_Time_detection = Real_Time_cout;
#endif
#if(CLOUD_PASSWORD)
    if(online_count > 0)
    {
        Key_WG_In_Oline_Time_cout = --online_count;
        if(online_count == 0)
        {
            Key_WG_In_Oline_Time_cout = 0;
        #if (KEY > KEY_NONE)
            if(g_is_wait_cloud_password)
            {
            g_is_wait_cloud_password = false;
            #if (ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
            if(g_syscfg.wgInPwdFmt == CONTINUOUS_KEY_VALUE)
            {
                s_pwd_value = strtoul((char *)(save_key_input), 0,10);
            }
            else
                s_pwd_value = atoi((char *)(save_key_input));
            if(g_status->online_verify_type == TYPE_CARDNO)
                fdb_event_log_append(EVENT_VF_ILLEGAL,s_pwd_value, 0);
            else
                fdb_event_log_append(EVENT_GUEST_PASSWORD_FAILED,s_pwd_value, 0);
            #endif
            beep_serial(4,100);
            }
        #endif
        }
    }
#endif
    if(g_file_clock_timeout > 0)
      g_file_clock_timeout--;
    if(g_file_clock_timeout == 1)
    {
        // get_fileMutex();
        // filemtuex_init();
    }
#if (ENABLE_SENSOR_CHECK)
    if(g_sensor_timer_count > 0)
    g_sensor_timer_count --;
    if(g_sensor_timer_count == 1)
    {
    #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
        bool iostate_sensor = gpio_read_state(SENSOR_IN_PIN);
    #endif
        switch(db_dev_info_get()->door_sensor_mode)
        {
            case DOOR_SENSOR_NO:
                
            break;
            case DOOR_SENSOR_NORMAL_CLOSE:
            {
            #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
            if(iostate_sensor)
                fdb_event_log_append(EVENT_DOORCONTACTOVERTIME,0, 0);
            #endif
            }
            break;
            case DOOR_SENSOR_NORMAL_OPEN:
            {
            #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
            if(!iostate_sensor)
                fdb_event_log_append(EVENT_DOORCONTACTOVERTIME,0, 0);
            #endif
            }
            break;
        }
    }
#endif
}
void ostimer_init(void)
{
    // 初始化定时器属性
    osTimerAttr_t timer_attr = {
        .name = "PeriodicTimer",
        .attr_bits = 0,     // 默认属性
        .cb_mem = NULL,    // 动态分配
        .cb_size = 0       // 动态大小
    };
    static uint32_t data = 100; 
    // 创建定时器
    osTimerId_t timer_id =osTimerNew(ostimer_callback, osTimerPeriodic, &data, &timer_attr);
    if (timer_id != NULL) {
        // 启动定时器（100ms周期）
        osTimerStart(timer_id, osKernelGetTickFreq() / 10);
    }

    return ;
}
uint32_t time_base = 0;
uint32_t get_sys_time(void)
{
    return time_base;
}
void base_ostimer_callback(void *argument)
{
    unused(argument);
    // uint32_t *arg = (uint32_t *)argument;
    time_base++;
    reader_io_check();
    if(g_exit_mode_timer_count > 0)
        g_exit_mode_timer_count--;
    if(g_exit_mode_timer_count == 1)
    {
        db_dev_info_get()->is_reg_card = 0;
        db_dev_info_get()->is_del_card = 0;
        db_dev_info_get()->enter_added_mode = 0;
        db_dev_info_get()->is_enter_manger = 0;

    }
    if(g_beep_count > 0)
      g_beep_count--;
    if(g_beep_count == 1)
    {
        beep_close();
    }
    if(g_led_control > 0)
      g_led_control--;
    if(g_led_control == 1)
    {
       led_control(LED_RED,true,0);
    }
#if (DEVICE_TYPE != DEV_READER)
    if(g_lock_close_timer_count > 0)
    {
        g_lock_close_timer_count--;
    }
    if(g_lock_close_timer_count == 1)
    {
        if(db_dev_info_get()->normally_op_or_cl != Open_Instruction)
        {
            app_lock_close_timer_handler();
        }
    }
#endif
    if(g_status->mcu_heartbeat_count > 0)
        g_status->mcu_heartbeat_count--;
    if(g_status->mcu_heartbeat_count == 1)
    {
        mcu_send_heartbeat();
    }

    beep_serial_tick_handler();
}
void base_ostimer_init(void)
{
    // 初始化定时器属性
    osTimerAttr_t timer_attr = {
        .name = "PeriodicTimer",
        .attr_bits = 0,     // 默认属性
        .cb_mem = NULL,    // 动态分配
        .cb_size = 0       // 动态大小
    };
    static uint32_t data = 100; 
    // 创建定时器
    osTimerId_t timer_id =osTimerNew(base_ostimer_callback, osTimerPeriodic, &data, &timer_attr);
    if (timer_id != NULL) {
        // 启动定时器（10ms周期）
        osTimerStart(timer_id, osKernelGetTickFreq() / 100);
    }

    return ;
}

