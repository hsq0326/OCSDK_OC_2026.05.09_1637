#include "device_config.h"
#include "wg_key.h"
#include "event_log.h"
#include "tinydb_user.h"
#include "tinysyscfg.h"
#include "user.h"
#include "user_timer.h"
#include "db.h"
#include "sapassword.h"


#include "um_os.h"
#include "um_sys.h"
#include "um_uart.h"
#include "um_wdt.h"
#include "um_ril.h"

#define START_KEY  10
#define ENTER_KEY  11

#define MAX_PASSWORD_ERROR      15

bool g_is_key_gpio_init = false;
extern uint16_t g_wg_data_timer_count;
extern uint16_t Key_WG_In_one_Time_cout;
#if(CLOUD_PASSWORD)
extern uint16_t Key_WG_In_Oline_Time_cout;
#endif
#if(CLOUD_PASSWORD)
bool g_is_wait_cloud_password = false;
#endif
extern uint16_t g_exit_mode_timer_count;
#if (KEY > KEY_NONE)
	uint8_t save_key_input[KEY_BUFFER_MAX]={0};
#endif
	uint8_t key_input[KEY_BUFFER_MAX] =  {0};

#if (WG_CONTROL_OUTPUT) || (WG_CONTROL_INPUT)
static int bitcount (unsigned int n)    
{  
  int count = 0 ; 
  
  while (n)  {  
    count++ ;  
    n &= (n - 1) ;  
  }  
  return count ;  
}  
#endif
#if (WG_CONTROL_INPUT)
/*
 *函数功能：检查韦根是否正确
 *函数参数：data：韦根数据  
            bitCount：韦根参数 34位 或者 26位
 *返回值： 0错误
		   其他：卡号
 */
uint32_t check_wg_ok(uint64_t data,uint32_t bitCount)
{
	uint32_t card; 
	if (bitCount == 34)
	{
		 // 偶校验
		if (((bitcount((data >> 17) & 0x0001ffff))) % 2 != 0 )
		{
			return 0;
		}
		
		//奇校验
		if (((bitcount(data &0x0001ffff)) ) % 2 != 1 )
		{
			return 0;
		}
		card = (uint32_t)((data >> 1) & 0xffffffff);
		return card;
	}
	else if(bitCount == 26)
	{
		// 偶校验
		if (((bitcount((data >> 13) & 0x00001fff))) % 2 != 0 )
		{
			return 0;
		}
			//奇校验
		if (((bitcount(data & 0x00001fff)) ) % 2 != 1 )
		{
			return 0;
		}
		card = (uint32_t)((data >> 1) & 0x00ffffff);
		return card;
	}
	else 
		return 0;
}
io_s wg_io_key[] = {{WG_KEY_D0_PORT}, {WG_KEY_D1_PORT}};
void WG_GPIO_isr_callback(um_gpio_num_e pin, uint32_t param)
{
    // static int index = 0;
    // if(index > 33)
    // {
    //   UM_DEBUG("GPIO %d isr active,param=%u, index:%d\n", pin, param, index);  
    //   index = 0; 
    // }
    // else
    //     index++;
    // UM_DEBUG("GPIO %d isr active,param=%u, level:%d\n", pin, param, level);
    if(param == 0)
    {
        if(pin == WG_KEY_D0_PORT)
            check_wg_gpio(WG_D0,WG_BIT_0,wg_io_key);
        else
            check_wg_gpio(WG_D1,WG_BIT_1,wg_io_key); 
    }    
}
#endif
#if 0
void WG_GPIO14_isr_callback(um_gpio_num_e pin, uint32_t param)
{
    // um_gpio_level_e level;
    // um_gpio_get_level(pin, &level);
    // if(level == UM_GPIO_LEVEL_LOW  && param == 0)
    //     g_gpio14_low_count++;
    // else
    //     g_gpio14_high_count++;
    if(param == 0)
    {
        if(pin == WG_KEY_D0_PORT)
            check_wg_gpio(WG_KEY_D0_PORT,WG_BIT_0,wg_io_key);
    } 
}
void WG_GPIO15_isr_callback(um_gpio_num_e pin, uint32_t param)
{
    // um_gpio_level_e level;
    // um_gpio_get_level(pin, &level);
    // if(level == UM_GPIO_LEVEL_LOW  && param == 0)
    //     g_gpio15_low_count++;
    // else
    //     g_gpio15_high_count++;
    if(param == 0)
    {
        if(pin == WG_KEY_D1_PORT)
            check_wg_gpio(WG_D1,WG_BIT_1,wg_io_key);
    } 
}
#endif
uint64_t wg_data = 0;
uint64_t wg_card_data = 0;
uint8_t wg_index = 0;
void wg_key_int(void)
{
    #if (WG_CONTROL_OUTPUT) || (WG_CONTROL_INPUT)
    int32_t ret;
    um_gpio_cfg_t cfg = {
        .mode = UM_GPIO_MODE_ALTERNATE_0, // 普通GPIO模式
        .direction = UM_GPIO_DIRECTION_OUTPUT,
        .pull = UM_GPIO_PULL_UP
    };
    #endif
#if (WG_CONTROL_OUTPUT)
    ret = um_gpio_init(WG_KEY_D0_PORT, &cfg);
    um_gpio_ie_set(WG_KEY_D0_PORT, UM_GPIO_IE_1);
    um_gpio_set_level(WG_KEY_D0_PORT, UM_GPIO_LEVEL_HIGH);

    ret = um_gpio_init(WG_KEY_D1_PORT, &cfg);
    um_gpio_ie_set(WG_KEY_D1_PORT, UM_GPIO_IE_1);
    um_gpio_set_level(WG_KEY_D1_PORT, UM_GPIO_LEVEL_HIGH);
    if(ret != 0)
        UM_DEBUG("GPIO16 init fail error code:%d\n", ret);
#endif
#if (WG_CONTROL_INPUT)
    cfg.mode = UM_GPIO_MODE_ALTERNATE_0;
    cfg.direction = UM_GPIO_DIRECTION_INPUT;
    cfg.pull = UM_GPIO_PULL_UP;
    ret = um_gpio_init(WG_KEY_D0_PORT, &cfg);
    um_gpio_ie_set(WG_KEY_D0_PORT, UM_GPIO_IE_1);
    ret = um_gpio_register_isr(WG_KEY_D0_PORT, UM_GPIO_INT_TRIG_FALLING, WG_GPIO_isr_callback);
    if (ret != 0) {
        UM_DEBUG("GPIO15 isr fail error code:%d\n", ret);
    } else {
        um_gpio_disable_isr(WG_KEY_D0_PORT);
        um_gpio_clear_isr(WG_KEY_D0_PORT);
        ret = um_gpio_enable_isr(WG_KEY_D0_PORT);
        if (ret != 0) {
            UM_DEBUG("GPIO15 isr fail error code:%d\n", ret);
        }
    }
    cfg.mode = UM_GPIO_MODE_ALTERNATE_0;
    cfg.direction = UM_GPIO_DIRECTION_INPUT;
    cfg.pull = UM_GPIO_PULL_UP;
    ret = um_gpio_init(WG_KEY_D1_PORT, &cfg);
    um_gpio_ie_set(WG_KEY_D1_PORT, UM_GPIO_IE_1);
    ret = um_gpio_register_isr(WG_KEY_D1_PORT, UM_GPIO_INT_TRIG_FALLING, WG_GPIO_isr_callback);
    if (ret != 0) {
        UM_DEBUG("GPIO16 isr fail error code:%d\n", ret);
    } else {
        um_gpio_disable_isr(WG_KEY_D1_PORT);
        um_gpio_clear_isr(WG_KEY_D1_PORT);
        ret = um_gpio_enable_isr(WG_KEY_D1_PORT);
        if (ret != 0) {
            UM_DEBUG("GPIO16 isr fail error code:%d\n", ret);
        }
    }
    g_is_key_gpio_init = true;
#endif
}
#if (WG_CONTROL_INPUT)
void wg_key_enable_irq(void)
{
    if(!g_is_key_gpio_init)
    return ;
    int ret = um_gpio_register_isr(WG_KEY_D0_PORT, UM_GPIO_INT_TRIG_FALLING, WG_GPIO_isr_callback);
    if (ret != 0) {
        UM_DEBUG("GPIO15 isr fail error code:%d\n", ret);
    } else {
        um_gpio_disable_isr(WG_KEY_D0_PORT);
        um_gpio_clear_isr(WG_KEY_D0_PORT);
        ret = um_gpio_enable_isr(WG_KEY_D0_PORT);
        if (ret != 0) {
            UM_DEBUG("GPIO15 isr fail error code:%d\n", ret);
        }
    }
    ret = um_gpio_register_isr(WG_KEY_D1_PORT, UM_GPIO_INT_TRIG_FALLING, WG_GPIO_isr_callback);
    if (ret != 0) {
        UM_DEBUG("GPIO16 isr fail error code:%d\n", ret);
    } else {
        um_gpio_disable_isr(WG_KEY_D1_PORT);
        um_gpio_clear_isr(WG_KEY_D1_PORT);
        ret = um_gpio_enable_isr(WG_KEY_D1_PORT);
        if (ret != 0) {
            UM_DEBUG("GPIO16 isr fail error code:%d\n", ret);
        }
    }
}
void wg_key_disable_irq(void)
{
    um_gpio_disable_isr(WG_KEY_D0_PORT);
    um_gpio_clear_isr(WG_KEY_D0_PORT);
    um_gpio_unregister_isr_func(WG_KEY_D0_PORT);
    um_gpio_disable_isr(WG_KEY_D1_PORT);
    um_gpio_clear_isr(WG_KEY_D1_PORT);
    um_gpio_unregister_isr_func(WG_KEY_D1_PORT);
}

void wg_key_reset(void)
{
	wg_data = 0;
	wg_index = 0;
}
uint64_t wg_key_get(void)
{
	return wg_data;
}
uint32_t wg_key_get_bit_count(void)
{
	return wg_index;
}
void check_wg_gpio(WG_IO_e io, WG_Bit_e gpio_value, io_s *pwg_io)
{
    io_s wg_io[] = {{WG_KEY_D0_PORT}, {WG_KEY_D1_PORT}};
    um_gpio_level_e wg_io_status[] = {0, 0};
    int32_t ret;
    memcpy(wg_io, pwg_io, sizeof(wg_io));
    ret = um_gpio_get_level(wg_io[io].gpio_num, &wg_io_status[io]);
    // UM_DEBUG("check_wg_gpio ret:%d, wg_io_status[io]:%d, io:%d\n", ret, wg_io_status[io],io);
    if (ret == 0) {
    #if WG_KEY_LOW
        if(!wg_io_status[io])
    #else
        if (wg_io_status[io])
    #endif
        { 
        #if WG_KEY_LOW
            ret = um_gpio_get_level(wg_io[io].gpio_num, &wg_io_status[(io + 1) % 2]);
            ret = um_gpio_get_level(wg_io[(io + 1) % 2].gpio_num, &wg_io_status[io]);           
        #else
            ret = um_gpio_get_level(wg_io[io].gpio_num, &wg_io_status[io]);
            ret = um_gpio_get_level(wg_io[(io + 1) % 2].gpio_num, &wg_io_status[(io + 1) % 2]);
        #endif
            // UM_DEBUG("1check_wg_gpio wg_io_status[(io + 1):%d, io:%d\n",wg_io_status[(io + 1) % 2], io);
            // UM_DEBUG("1check_wg_gpio wg_io_status[(io):%d, io:%d\n",wg_io_status[io], io);
            if ((wg_io_status[io]) && (!wg_io_status[(io+1)%2]))
            {
                // osDelay(osKernelGetTickFreq() / 50000);//usleep(10); // pulse width is from 20 ~ 100 us
            #if WG_KEY_LOW
                ret = um_gpio_get_level(wg_io[io].gpio_num, &wg_io_status[(io + 1) % 2]);
                ret = um_gpio_get_level(wg_io[(io + 1) % 2].gpio_num, &wg_io_status[io]);
            #else
                ret = um_gpio_get_level(wg_io[io].gpio_num, &wg_io_status[io]);
                ret = um_gpio_get_level(wg_io[(io + 1) % 2].gpio_num, &wg_io_status[(io + 1) % 2]);
            #endif
                // UM_DEBUG("2check_wg_gpio wg_io_status[(io + 1):%d, io:%d\n",wg_io_status[(io + 1) % 2], io);
                // UM_DEBUG("2check_wg_gpio wg_io_status[(io):%d, io:%d\n",wg_io_status[io], io);
                if ((wg_io_status[io]) && (!wg_io_status[(io+1)%2]))
                {
                    if (wg_index >= sizeof(wg_data) * 8)
                    {
                        wg_index = 0;
                    }
                    //按位接收WieGend数据
                    wg_data = wg_data << 1;
                    wg_data |= (gpio_value); //获得当前WieGend数据

                    if (wg_index == 0)
                    {
                        #if (ENABLE_FIRE_ALARM_MODE)
                        g_wg_data_timer_count = 3;
                        #else
                        g_wg_data_timer_count = 3;//wg_soft_timer();
                        #endif                       
                    }
                    wg_index++;
                    // UM_DEBUG("%s wg_index:%u", __func__, wg_index);
                }
            }
        }
    }
}
static bool s_wg_findpassword = false;
static uint8_t s_index;
void on_key_input(uint8_t key)
{
    // bool admin_find_flag = false;
    #if 0//(CARD_DB_ENABLE)
        db_card_t card_tmp;
        // extern cache_card_t *cards;
        extern db_card_t *cards_buf;
    #endif
    #if 0//(USER_DB_ENABLE)
    db_user_t user_data = {0};
    // extern cache_buf_t *users;
    extern db_user_t *users_buf;
    #endif
    // uint16_t s_log_event_value = 0;
    // static uint8_t key_buf[5];
    // static key_input_s poweron_reinit = {key_buf,sizeof(key_buf),0,0,0};
    // static uint8_t error_count = 0;
    // static uint32_t error_start = 0;
    // bool open_door  = false;
    static uint8_t index = 0;
    if (index >= sizeof(key_input))
    {           
        index = 0;
    }
    // bool open_door  = false;
    key = key & 0x0F;
    switch (key)
    {
        #if (!TM1620)
        // '*' key -- super pwd start key
        case START_KEY:
            index = 0;
            db_dev_info_get()->is_enter_manger = false;				
            Key_WG_In_one_Time_cout = 0;				
            #if TM1620
                tm1620_backg(CLEAN_DATA);
            #endif
        break;
        #endif			
        // '#' key -- enter key
        case ENTER_KEY:
            // super admin password
            // UM_DEBUG("admin_password = %u\n", db_dev_info_get()->admin_password);
            // UM_DEBUG("key_input = %s\n", key_input);
            Key_WG_In_one_Time_cout = 0;
            key_input[index] = '\0';
            #if (KEY > KEY_NONE)
                strcpy((char *)save_key_input,(char *)key_input);
            #endif
            s_index = index;
            index = 0;
            s_wg_findpassword = true;
        #if 0
            #if (USER_DB_ENABLE)
            uint32_t wg_password_number = my_atoi((char *)(key_input));
            #endif
            int state_ret = Judge_The_Current_State(db_dev_info_get()->normally_op_or_cl);   //获取常开常闭状态 
            #if (WG_DEBUG)
                UM_DEBUG("%s -----> state_ret: %d, key_input: %s.   L-----%d\r\n", __func__, state_ret, key_input, __LINE__);
            #endif
            um_set_cfun(0);
            if((index > 3) && (index <= 9))
            {
                // if(state_ret == Normal_Instruction)
                {
                    if ((db_dev_info_get()->admin_password != 0) && (atoi((char *)(key_input)) == db_dev_info_get()->admin_password) && (state_ret == Normal_Instruction))
                    {
                        db_dev_info_get()->is_enter_manger = true;
                        Open_allow();
                        admin_find_flag = true;
                        open_door = true;
                        #if(CLOUD_PASSWORD)
                            Key_WG_In_Oline_Time_cout 	= 0;
                        #endif
                    }
                    #if RTC
                    else 
                    {
                        if(state_ret == Normal_Instruction)
                        {
                            uint8_t s_key_input[KEY_BUFFER_MAX] =  {0};
                            strcpy((char *)s_key_input,(char *)key_input);
                            #if TMP_PWD_V21
                            if(index == 6)
                            {
                                if (key_password_decode((uint8_t *)s_key_input))
                                {
                                    open_door = true;
                                    admin_find_flag = true;
                                }
                            }
                            #endif
                            if(index == 8)
                            {
                                if (key_password_decode_alone((uint8_t *)s_key_input))
                                {
                                    open_door = true;
                                    admin_find_flag = true;
                                }
                            }
                        }
                        
                    }
                    #endif
                }
                #if 1
                {	
                    #if (WG_DEBUG)
                    UM_DEBUG("%s------> admin_find_flag:%d,L----%d\r\n", __func__, admin_find_flag,__LINE__);
                    #endif
                    if(state_ret == Normal_Instruction)
                    {
                        if(!admin_find_flag)
                        { 
                        #if (CARD_DB_ENABLE)
                            if (db_find_card(wg_password_number, &card_tmp, cards_buf))
                            {  
                            #if (USER_DB_ENABLE) && (USER_TIME_DB_ENABLE)
                                check_time_passage(wg_password_number, card_tmp.user_id,true);
                            #endif
                            }
                            else if(db_find_card_byuserid(wg_password_number, &card_tmp, cards_buf))// 读头传的是userid，则通过userid查找绑定的卡号
                            {
                            #if (USER_DB_ENABLE) && (USER_TIME_DB_ENABLE)
                                check_time_passage(card_tmp.card_no, card_tmp.user_id,true);
                            #endif
                            }
                            else
                        #endif
                            {
                                #if (USER_DB_ENABLE)
                                    if(db_find_password(wg_password_number, &user_data, users_buf))
                                    {
                                        admin_find_flag = true;
                                    #if  (USER_TIME_DB_ENABLE)
                                        check_time_passage(wg_password_number, user_data.user_id, false);
                                        // poweron_reinit.key_index = 0;
                                        index = 0;
                                        um_set_cfun(1);
                                        return ;
                                    #else
                                        open_door = true;
                                        #if(CLOUD_PASSWORD)
                                            Key_WG_In_Oline_Time_cout 	= 0;
                                        #endif
                                    #endif  
                                    }
                                #endif
                            }
                        }
                        if((!admin_find_flag) && (g_status->g_mqtt_state == 1))
                        {
                            #if(CLOUD_PASSWORD)	
                                g_is_wait_cloud_password = true;
                                #if (WG_DEBUG)
                                    UM_DEBUG("%s------> g_is_wait_cloud_password:%d. L----%d\r\n",__func__,  g_is_wait_cloud_password, __LINE__);
                                #endif
                                upload_Online_password(key_input, TYPE_PASSWORD, 0);       //此处需添加上报密码事件,在线验证
                                g_status->online_verify_type = TYPE_PASSWORD;
                                Key_WG_In_Oline_Time_cout = 50;
                            #endif
                            
                        }
                    }							
                }
                #endif
            }
            else
            {
                #if (WG_DEBUG)
                UM_DEBUG("%s------ Index less than 9 digits. L-----%d\r\n",__func__, __LINE__);
                #endif
                index = 0;   //clear keypad buffer					
            }
            if (open_door == true)
            {
                #if (DEVICE_TYPE == DEV_LIFTER)//(TK_KEY_ENABLE)
                    beep_open(2); 
                    led_control(LED_GREEN,true,2);
                #else
                    Open_allow();
                    relay_open(db_dev_info_get()->open_lock_time);
                #endif
                #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                    fdb_event_log_append(EVENT_SUPPERPASSWORD_OK,atoi((char *)(key_input)), 0);
                #endif
                    // poweron_reinit.key_index = 0;
                    index = 0;
                    open_door = false;
                    // error_count = 0;
                    um_set_cfun(1);
                return;
            }
            // else if ( (index == 6) || (index == 8))
            else if((index >= 4) && (index <= 9))
            {
                #if (WG_DEBUG)
                UM_DEBUG("%s-----> index: %d, g_is_wait_cloud_password :%d .L-----%d\r\n", __func__, index, g_is_wait_cloud_password, __LINE__);
                #endif
                #if(CLOUD_PASSWORD)
                if(!g_is_wait_cloud_password)
                #endif
                {
                    if(state_ret == Emergency_close_Instruction)
                    {
                        beep_serial(2, 100);
                        s_log_event_value = EVENT_EMERGENCY_CLOSE;
                    }
                    else if((state_ret == Open_Instruction) || (state_ret == Close_Instruction) || (state_ret == Emergency_open_Instruction))
                    {
                        s_log_event_value = EVENT_ILLEGALTIME_ERROR;
                        beep_serial(3, 100);
                    }
                    else
                    {
                        if(!admin_find_flag)
                            beep_serial(2, 100);
                        s_log_event_value = EVENT_PASSWORD_ERROR;
                    }
                    #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                        // if(!admin_find_flag)
                            fdb_event_log_append(s_log_event_value,atoi((char *)(key_input)), 0);
                    #else
                        UM_DEBUG("%s------> s_log_event_value:%d\n", __func__, s_log_event_value);
                    #endif
                    
                }
                um_set_cfun(1);
                index = 0;			
                return;
            }
            #if(CLOUD_PASSWORD)
            g_is_wait_cloud_password = false;
            #endif
            #if (WG_DEBUG)
            UM_DEBUG("%s----> g_is_wait_cloud_password is false. index:%d. L----%d\r\n", __func__, index, __LINE__);
            #endif
        #endif
        break;
        
        default:
            // if( index == 0)
            // {								
            // 	// g_exit_mode_timer_count = 3000;
            // 	Key_WG_In_one_Time_cout = 0;
            // }
            
            if (key > 10)
            {
                // error happend
                index = 0;
                Key_WG_In_one_Time_cout = 0;
            }
            else
            {									
                key_input[index++] = key + 0x30;  	
                Key_WG_In_one_Time_cout = 30;              
            }
            if(Key_WG_In_one_Time_cout == 0)
            {
                index = 0;
            }
            break;
    }
}
uint32_t wg_card_no=0;
uint8_t wg_length =0; 
uint32_t copy_wg_card_no = 0;
void wg_findcard(void)
{
    bool admin_find_flag = false;
    #if (CARD_DB_ENABLE)
    db_card_t card_tmp;
    #if (CARDS_CACHE_INDEX) 
    extern cache_card_t *cards;
    #else
    extern db_card_t *cards_buf;
    #endif
    #endif
    int state_ret = Judge_The_Current_State(db_dev_info_get()->normally_op_or_cl);   //获取常开常闭状态 
#if 1
    #if (USER_DB_ENABLE)
    db_user_t user_data = {0};
    extern cache_buf_t *users;
    uint32_t wg_password_number = atoi((char *)(key_input));
    #endif
    uint16_t s_log_event_value = 0;
    bool open_door  = false;
    #if (WG_DEBUG) 
    UM_DEBUG("wg_findcard()-> state_ret: %d,wg_password_number:%u,copy_wg_card_no:%u \r\n", state_ret, wg_password_number,copy_wg_card_no);
    #endif
    if(s_wg_findpassword)
    {
    #if (USER_DB_ENABLE)
        UM_DEBUG("wg_findcard()->,wg_password_number:%u \r\n", wg_password_number);
    #endif
        s_wg_findpassword = false;
        um_set_cfun(0);
        if((s_index > 3) && (s_index <= 9))
        {
            if(s_index <= 6)
            // if(state_ret == Normal_Instruction)
            {
                if ((db_dev_info_get()->admin_password != 0) && (atoi((char *)(key_input)) == db_dev_info_get()->admin_password) && (state_ret == Normal_Instruction))
                {
                    db_dev_info_get()->is_enter_manger = true;
                    Open_allow();
                    admin_find_flag = true;
                    open_door = true;
                    #if(CLOUD_PASSWORD)
                        Key_WG_In_Oline_Time_cout 	= 0;
                    #endif
                }
            }
        #if RTC
            else 
            {
                if(state_ret == Normal_Instruction)
                {
                    uint8_t s_key_input[KEY_BUFFER_MAX] =  {0};
                    strcpy((char *)s_key_input,(char *)key_input);
                    #if TMP_PWD_V21
                    if(s_index == 6)
                    {
                        if (key_password_decode((uint8_t *)s_key_input))
                        {
                            open_door = true;
                            admin_find_flag = true;
                        }
                    }
                    #endif
                    if(s_index == 8)
                    {
                        if (key_password_decode_alone((uint8_t *)s_key_input))
                        {
                            open_door = true;
                            admin_find_flag = true;
                        }
                    }
                }
            }
            #endif	
            #if (WG_DEBUG)
            UM_DEBUG("%s------> admin_find_flag:%d,L----%d\r\n", __func__, admin_find_flag,__LINE__);
            #endif
            if(state_ret == Normal_Instruction)
            {
                if(!admin_find_flag)
                { 
                #if 0//(CARD_DB_ENABLE)
                    if (db_find_card(wg_password_number, &card_tmp, cards))
                    {  
                    #if (USER_DB_ENABLE) && (USER_TIME_DB_ENABLE)
                        check_time_passage(wg_password_number, card_tmp.user_id,true);
                    #endif
                    }
                    else if(db_find_card_byuserid(wg_password_number, &card_tmp, cards))// 读头传的是userid，则通过userid查找绑定的卡号
                    {
                    #if (USER_DB_ENABLE) && (USER_TIME_DB_ENABLE)
                        check_time_passage(card_tmp.card_no, card_tmp.user_id,true);
                    #endif
                    }
                    else
                #endif
                    {
                        #if (USER_DB_ENABLE)
                            if(db_find_password(wg_password_number, &user_data, users))
                            {
                                admin_find_flag = true;
                            #if  (USER_TIME_DB_ENABLE)
                                check_time_passage(wg_password_number, user_data.user_id, false);
                                // poweron_reinit.key_index = 0;
                                s_index = 0;
                                um_set_cfun(1);
                                return ;
                            #else
                                open_door = true;
                                #if(CLOUD_PASSWORD)
                                    Key_WG_In_Oline_Time_cout 	= 0;
                                #endif
                            #endif                                   
                            }
                        #endif
                    }
                }
                if((!admin_find_flag) && (g_status->g_mqtt_state == 1))
                {
                    #if(CLOUD_PASSWORD)	
                        g_is_wait_cloud_password = true;
                        #if (WG_DEBUG)
                            UM_DEBUG("%s------> g_is_wait_cloud_password:%d. L----%d\r\n",__func__,  g_is_wait_cloud_password, __LINE__);
                        #endif
                        upload_Online_password(key_input, TYPE_PASSWORD, 0);       //此处需添加上报密码事件,在线验证
                        g_status->online_verify_type = TYPE_PASSWORD;
                        Key_WG_In_Oline_Time_cout 	= 50;
                    #endif
                }
            }							
        }
        else
        {
            #if (WG_DEBUG)
            UM_DEBUG("%s------ s_index less than 9 digits. L-----%d\r\n",__func__, __LINE__);
            #endif
            s_index = 0;   //clear keypad buffer					
        }
        if (open_door == true)
        {
            #if (DEVICE_TYPE == DEV_LIFTER)//(TK_KEY_ENABLE)
                beep_open(2); 
                led_control(LED_GREEN,true,2);
            #else
                Open_allow();
                relay_open(db_dev_info_get()->open_lock_time);
            #endif
            #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                fdb_event_log_append(EVENT_SUPPERPASSWORD_OK,atoi((char *)(key_input)), 0);
            #endif
            // poweron_reinit.key_index = 0;
            s_index = 0;
            open_door = false;
            // error_count = 0;
            um_set_cfun(1);
            return;
        }
        else if((s_index >= 4) && (s_index <= 9))
        {
            #if (WG_DEBUG)
            UM_DEBUG("%s-----> index: %d, g_is_wait_cloud_password :%d .L-----%d\r\n", __func__, index, g_is_wait_cloud_password, __LINE__);
            #endif
            #if(CLOUD_PASSWORD)
            if(!g_is_wait_cloud_password)
            #endif
            {
                if(state_ret == Emergency_close_Instruction)
                {
                    beep_serial(2, 100);
                    s_log_event_value = EVENT_EMERGENCY_CLOSE;
                }
                else if((state_ret == Open_Instruction) || (state_ret == Close_Instruction) || (state_ret == Emergency_open_Instruction))
                {
                    s_log_event_value = EVENT_ILLEGALTIME_ERROR;
                    beep_serial(3, 100);
                }
                else
                {
                    if(!admin_find_flag)
                        beep_serial(2, 100);
                    s_log_event_value = EVENT_PASSWORD_ERROR;
                }
                #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                    // if(!admin_find_flag)
                        fdb_event_log_append(s_log_event_value,atoi((char *)(key_input)), 0);
                #else
                    UM_DEBUG("%s------> s_log_event_value:%d\n", __func__, s_log_event_value);
                #endif
                
            }
            s_index = 0;
            um_set_cfun(1);			
            return;
        }
        #if(CLOUD_PASSWORD)
        g_is_wait_cloud_password = false;
        #endif
        #if (WG_DEBUG)
        UM_DEBUG("%s----> g_is_wait_cloud_password is false. index:%d. L----%d\r\n", __func__, index, __LINE__);
        #endif
    }
#endif
    if(copy_wg_card_no != 0)
    {
        sprintf((char *)key_input,"%u",copy_wg_card_no);
        um_set_cfun(0);
        // if(!g_status->lock_status)
        {
            if(strlen((char *)key_input) <= 6)
            {
                if ((db_dev_info_get()->admin_password != 0) && (atoi((char *)(key_input)) == db_dev_info_get()->admin_password) && (state_ret == Normal_Instruction))
                {
                    db_dev_info_get()->is_enter_manger = true;
                    Open_allow();
                    relay_open(db_dev_info_get()->open_lock_time);
                #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                    fdb_event_log_append(EVENT_SUPPERPASSWORD_OK,atoi((char *)(key_input)), 0);
                #endif
                    admin_find_flag = true;	
                #if(CLOUD_PASSWORD)						
                    Key_WG_In_Oline_Time_cout = 0;
                #endif
                }
            }
            if(state_ret == Normal_Instruction)
            {                          
                #if (WG_DEBUG)
                UM_DEBUG("%s------ copy_wg_card_no: %u.  \r\n",__func__, copy_wg_card_no);
                #endif
                if(!admin_find_flag)
                {
                #if (CARD_DB_ENABLE)
                    // if (db_find_card(copy_wg_card_no, &card_tmp, cards_buf))
                    // {  
                    // #if (USER_DB_ENABLE) && (USER_TIME_DB_ENABLE)
                    //     check_time_passage(copy_wg_card_no, card_tmp.user_id,true);
                    // #endif
                    // }
                    // else if(db_find_card_byuserid(copy_wg_card_no, &card_tmp, cards_buf))// 读头传的是userid，则通过userid查找绑定的卡号
                    // {
                    // #if (USER_DB_ENABLE) && (USER_TIME_DB_ENABLE)
                    //     check_time_passage(card_tmp.card_no, card_tmp.user_id,true);
                    // #endif
                    // }
                    #if (CARDS_CACHE_INDEX) 
                    if(db_find_card_byuserid(copy_wg_card_no, &card_tmp, cards))// 读头传的是userid，则通过userid查找绑定的卡号
                    #else
                    if(db_find_card_byuserid(copy_wg_card_no, &card_tmp, cards_buf))// 读头传的是userid，则通过userid查找绑定的卡号
                    #endif
                    {
                    #if (USER_DB_ENABLE) && (USER_TIME_DB_ENABLE)
                        check_time_passage(card_tmp.card_no, card_tmp.user_id,true);
                    #else
                        Open_allow();
                        relay_open(db_dev_info_get()->open_lock_time);
                        #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                            fdb_event_log_append(EVENT_OK,copy_wg_card_no, card_tmp.user_id);
                        #endif
                    #endif
                    }
                    else
                #endif
                    {
                        if((db_dev_info_get()->wgInPwdFmt == CONTINUOUS_KEY_VALUE) || (db_dev_info_get()->card_check_method == CARD_NUMBER_ONLINE))
                        {
                        #if(CLOUD_PASSWORD)	
                            g_is_wait_cloud_password = true;
                            #if(WG_DEBUG)   
                                UM_DEBUG("%s------ key_input: %s. L----%d \r\n",__func__, key_input,__LINE__);
                            #endif
                            if(db_dev_info_get()->card_check_method == CARD_NUMBER_ONLINE)
                            {
                                upload_Online_password(key_input, TYPE_CARDNO, 0);                    //此处需添加上报密码事件,在线验证
                                g_status->online_verify_type = TYPE_CARDNO;
                            }
                            else{
                                if(sizeof(key_input) > 6)
                                {
                                    upload_Online_password(key_input, TYPE_CARDNO, 0);                    //此处需添加上报密码事件,在线验证
                                    g_status->online_verify_type = TYPE_CARDNO;
                                }
                                else{
                                    upload_Online_password(key_input, TYPE_PASSWORD, 0);                    //此处需添加上报密码事件,在线验证
                                    g_status->online_verify_type = TYPE_PASSWORD;
                                }                                
                            }                                         
                            Key_WG_In_Oline_Time_cout = 50;
                        #endif                                       
                        }
                        else{
                            #if (WG_DEBUG)
                            UM_DEBUG("%s------ card_no not find.L-----%d\r\n",__func__,__LINE__);
                            #endif
                            beep_serial(2, 100);
                        #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                            fdb_event_log_append(EVENT_VF_ILLEGAL,copy_wg_card_no, 0);    
                        #endif
                        }  
                    }
                } 
            }
            else
            {
                #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T) 
                    #if (CARD_DB_ENABLE)
                        card_log_Instruction(state_ret, copy_wg_card_no, card_tmp.user_id);
                    #else
                        card_log_Instruction(state_ret, copy_wg_card_no, 0);
                    #endif
                #endif
            } 
        }
        um_set_cfun(1);
        copy_wg_card_no = 0;
    }
}
#endif
void app_check_wg_in_timer_handler(void)
{
#if /*(KEY != KEY_NONE) ||*/ (WG_CONTROL_INPUT)
    
    if(wg_index <= 8 )    //wg_index is wiegand data bits count,the keypad data bits count is 4
    {
        #if OUTPUT_2_UART_EXT
            uint8_t outdata[2] = {0};				
            outdata[0] = wg_key_get();
            if(send_data_key_flag)
            {
                send2host(outdata, 1, DATA_KEY);
                #if (CPU_CARD)
                wg_encode_pure(outdata[0],wg_key_get_bit_count());
                #endif
            }
        #else	
            on_key_input(wg_key_get());
            #if (DEVICE_TYPE ==	DEV_CONTROLER)
//					beep_open(100);
            #endif
        #endif
        wg_key_reset();
    #if OUTPUT_2_UART_EXT
        send_data_key_flag = true;
    #endif
    }
    else
    {
        wg_card_data = wg_key_get();
        #if (DEVICE_TYPE == DEV_CONTROLER) || (DEVICE_TYPE == DEV_MCHINE) //huang shaoqi
        wg_length = wg_key_get_bit_count();
        wg_card_no =check_wg_ok(wg_key_get(),wg_key_get_bit_count());
        if(wg_card_no == 0)
        {
            wg_card_data =0;
            wg_length =0;
        }
        else{
                // wg_key_disable_irq();
                UM_DEBUG("%s-----> wg_card_no = %u\n", __func__, wg_card_no);
                // memcpy(card_wg, (uint8_t *)&wg_card_no, sizeof(wg_card_no));
                copy_wg_card_no = wg_card_no;
                wg_card_no = 0;
                wg_key_reset();
            #if (ENABLE_FIRE_ALARM_MODE) && (!ENABLE_RF433_RECEIVE)
                uint8_t alarm_type = copy_wg_card_no&0x0000000f;
                alarm_type_upload(alarm_type);
                beep_open(1);//beep_serial(1, 100);
            #else                  
                
                
            #endif
            // copy_wg_card_no = 0;
        }
        wg_key_reset();
        // wg_key_enable_irq();
        #endif					
    }
#endif
    return ;
}

#if (WG_CONTROL_OUTPUT)
static void wg_send_data0(void)
{
#if (WG_CONTROL_OUTPUT)
    um_gpio_set_level(WG_KEY_D1_PORT, UM_GPIO_LEVEL_HIGH);
    um_gpio_set_level(WG_KEY_D0_PORT, UM_GPIO_LEVEL_LOW);
    delay_us(70);
    um_gpio_set_level(WG_KEY_D0_PORT, UM_GPIO_LEVEL_HIGH);
    osDelay(2);
#endif
}

static void wg_send_data1(void)
{
#if (WG_CONTROL_OUTPUT)
    um_gpio_set_level(WG_KEY_D0_PORT, UM_GPIO_LEVEL_HIGH);
    um_gpio_set_level(WG_KEY_D1_PORT, UM_GPIO_LEVEL_LOW);
    delay_us(70);
    um_gpio_set_level(WG_KEY_D1_PORT, UM_GPIO_LEVEL_HIGH);
    osDelay(2);
#endif
}

static void wg_reset(void)
{
#if (WG_CONTROL_OUTPUT)
    um_gpio_set_level(WG_KEY_D0_PORT, UM_GPIO_LEVEL_HIGH);
    um_gpio_set_level(WG_KEY_D1_PORT, UM_GPIO_LEVEL_HIGH);
    osDelay(4);
#endif
}
#endif
void wg_encode(uint8_t *data, uint8_t size)
{
    unused(data);
    unused(size);
#if (WG_CONTROL_OUTPUT)
    uint8_t send_data[10] = {0};
    uint32_t bitCount = 0;
    wg_reset();
    if(size == 1)
    {
        bitCount = 4;
        send_data[0]= data[0];
    #if(KEY_DEBUG)
        printf("wg_encode------> data:%d\r\n", data[0]);
    #endif
        for (int32_t i=(bitCount-1); i>=0; i--)
		{
			if (send_data[0] & (0x01 << i))
			{
				wg_send_data1();
			}
			else
			{
				wg_send_data0();
			}
		}
        wg_reset();
        return ;
    }
    // swap the byte order
    for (uint8_t i = 0; i < size; i++)
    {
        send_data[i] = data[i];
    }
    uint32_t tmp_s = 0;
    uint32_t tmp_e = 0;
    if (size == 8)
    {
        tmp_s = (send_data[0] << 24) | (send_data[1] << 16) | (send_data[2] << 8) | (send_data[3]);
        tmp_e = (send_data[4] << 24) | (send_data[5] << 16) | (send_data[6] << 8) | (send_data[7]);
    }
    else if (size == 6)
    {
        tmp_s = (send_data[0] << 16) | (send_data[1] << 8) | (send_data[2]);
        tmp_e = (send_data[3] << 16) | (send_data[4] << 8) | (send_data[5]);
    }
    else if (size == 4)
    {
        tmp_s = (send_data[0] << 8) | (send_data[1]);
        tmp_e = (send_data[2] << 8) | (send_data[3]);
    }
    else if (size == 3)
    {
        tmp_s = (send_data[0] << 4) | (send_data[1] >> 4);
        tmp_e = ((send_data[1] & 0x0f) << 8) | (send_data[2]);
    }

    uint32_t bit_count = bitcount(tmp_s);
    if (bit_count % 2 == 0) // 偶校验
    {
        wg_send_data0();
    }
    else
    {
        wg_send_data1();
    }
    // send data
    for (uint8_t i = 0; i < size; i++)
    {
        for (int8_t j = 7; j >= 0; j--)
        {
            if (send_data[i] & (0x01 << j))
            {
                wg_send_data1();
            }
            else
            {
                wg_send_data0();
            }
        }
    }
    bit_count = bitcount(tmp_e);
    if (bit_count % 2 == 0) // 奇校验
    {
        wg_send_data1();
    }
    else
    {
        wg_send_data0();
    }
    wg_reset();
#endif
}

void card_log_Instruction(int state_ret, uint32_t card, uint32_t userid)
{
	uint16_t s_log_event_value = 0;	
#if(DEVICE_TYPE == DEV_MCHINE)
	if(db_dev_info_get()->host_Or_reader_Mode)
#endif
	{
		if(state_ret == Open_Instruction || state_ret == Emergency_open_Instruction)
		{
			s_log_event_value = EVENT_DOOR_KEEP_OPEN_OK;
			beep_open(1);//beep_serial(1,100);
		}
		else if(state_ret == Close_Instruction)
		{
			beep_serial(2, 100);
			s_log_event_value = EVENT_ILLEGALTIME_ERROR;
		}
		else if(state_ret == Emergency_close_Instruction)
		{
			s_log_event_value = EVENT_EMERGENCY_CLOSE;
			beep_serial(3, 100);
		}
		else
		{
			s_log_event_value = EVENT_VF_ILLEGAL;
		}
		// 
		#if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
			fdb_event_log_append(s_log_event_value,card, userid);
        #else
            UM_DEBUG("card_log_Instruction----->s_log_event_value:%d,card:%u,userid:%u\r\n ", s_log_event_value, card, userid);
		#endif
	}
}
extern uint16_t g_led_control;
void led_control(led_type_e type, bool isOn, uint32_t time_ms)
{
    if (!isOn)
	{
        um_gpio_set_level(GLED_O, UM_GPIO_LEVEL_LOW);
        um_gpio_set_level(RLED_O, UM_GPIO_LEVEL_HIGH);
    }
    else
    {
        if (type == LED_RED)
		{
            um_gpio_set_level(GLED_O, UM_GPIO_LEVEL_LOW);
            um_gpio_set_level(RLED_O, UM_GPIO_LEVEL_HIGH);
        }
        else
        {
            um_gpio_set_level(RLED_O, UM_GPIO_LEVEL_LOW);
            um_gpio_set_level(GLED_O, UM_GPIO_LEVEL_HIGH);
        }
    }
    if (time_ms > 0)
	{
		g_led_control = time_ms*10;
	}
}

#if ( (DEV_INIT >= DEV_INIT_BY_BUTTON) || (DEVICE_TYPE == DEV_2DCODE_READER) || ((DEVICE_TYPE == DEV_EXT_BOARD) || (DEVICE_TYPE == DEV_LIFTER) && (!APP_UART_READ)) )
#define IO_INPUT_RESULT 1
#define WG_FMT_SWAP_DEFAULT  1
#define MODE_LED     0
#define MODE_BEEP    1
#define MODE_LOCK    2
#define MODE_SENSOR  3

bool gpio_read_state(um_gpio_num_e num)
{
    um_gpio_level_e level;
    int32_t ret = um_gpio_get_level(num, &level);
    if (ret == 0) {
        if(level == UM_GPIO_LEVEL_HIGH)
            return true;
        else
            return false;
    }
    else
    return true;
}

#if (ENABLE_SENSOR_CHECK)
extern uint16_t g_sensor_timer_count;
#if (!ENABLE_OFFLINE_DEVICE)
static uint8_t  door_status = DOOR_STATUS_CLOSE;
#endif
static void sensor_check_event(bool bit)
{
#if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
    uint16_t s_log_event_value = 0;
#endif
    static bool door_state_last =false;
    static bool door_state_current =false;
    static bool user_event_door_state =false;
    UM_DEBUG("bit:%d door_sensor_mode:%u\n", bit, g_syscfg.door_sensor_mode);
    switch(g_syscfg.door_sensor_mode)
    {
        case DOOR_SENSOR_NO:
            if(bit)
            {
            #if (!ENABLE_OFFLINE_DEVICE)
                UM_DEBUG("Default no door magnetic mode.L-------%d\r\n", __LINE__);
            #endif
            }
            user_event_door_state = false;
        break;
        case DOOR_SENSOR_NORMAL_CLOSE:
        {
            if(bit)
                door_state_current = true;
            else
                door_state_current = false;
            if(door_state_current != door_state_last)
            {
                door_state_last =door_state_current;
                user_event_door_state = true;
            }
            else
            {
                user_event_door_state = false;
            }                                   
        }
        break;
        case DOOR_SENSOR_NORMAL_OPEN:
        {
            if(!bit)
                door_state_current = true;
            else
                door_state_current = false;
            if(door_state_current != door_state_last)
            {
                door_state_last = door_state_current;
                user_event_door_state = true;
            }
            else
            {
                user_event_door_state = false;
            }  
        }
            break;
        default:
            UM_DEBUG("Default no door magnetic mode.L-------%d\r\n", __LINE__);
            user_event_door_state = false;
            break;
    }
    #if (DEBUG)
    UM_DEBUG("user_event_door_state:%d door_state_last:%u\n", user_event_door_state, door_state_last);
    #endif
    if(user_event_door_state)
    {
        if(door_state_last)
        {
            door_status = DOOR_STATUS_OPEN;
            if(g_status->lock_status)
            {
                #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                s_log_event_value = EVENT_DOOROPEN;
                #endif
            }
            else{
                beep_open(4);
                #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                s_log_event_value = EVENT_UNEXPECTED_DOOROPEN;
                #endif
            }
            #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                if(s_log_event_value)
                    fdb_event_log_append(s_log_event_value,0, 0);
                s_log_event_value = 0;
            #endif 
            g_sensor_timer_count = (db_dev_info_get()->door1DetectorDuration*10);
        }
        else
        {
            if(door_status == DOOR_STATUS_OPEN)
            {
                door_status = DOOR_STATUS_CLOSE; 
                g_sensor_timer_count = 0; 
                #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                    fdb_event_log_append(EVENT_DOORCLOSE,0, 0);
                #endif
            }
        }
    }
}
#endif
#if (ENABLE_BUTTON_CHECK) || (ENABLE_SENSOR_CHECK)
static void input_check(uint32_t pin, bool state, int mode )
{
        static bool io_status[] = {!IO_INPUT_RESULT,!IO_INPUT_RESULT,!IO_INPUT_RESULT,!IO_INPUT_RESULT,!IO_INPUT_RESULT};
        static bool ret = false;
        ret = (gpio_read_state(pin) == state);
        if (ret && (io_status[mode] != IO_INPUT_RESULT))
        {
            #if (CONTROL == CONTROL_WG)
                #if READ_VERSION_3
                    if (mode == MODE_LED)
                    {
                        led_control(LED_GREEN,true,0);
                    }
                    else
                    {
                        GPIO_SetActive(BEEP_PORT,BEEP_PIN);
                    }
                #else
                        led_control(LED_GREEN,true,0);
                        GPIO_SetActive(BEEP_PORT,BEEP_PIN);
                #endif
            #elif  (CONTROL == CONTROL_RELAY)
            {
                    if (mode == MODE_LOCK)
                    {
                        #if OUTPUT_2_UART_EXT
                        bool iostate = GPIO_GetPinStatus(port, pin);
                        uint8_t data[2] = {0};
                        data[0] = iostate;
                        send2host((uint8_t *)data,1,DATA_BUTTON);
                        #else
                            #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                            uint16_t s_log_event_value = 0;
                            #endif
                            int state_ret = Judge_The_Current_State(db_dev_info_get()->normally_op_or_cl);   //获取常开常闭状态
                            if((state_ret == Close_Instruction) || (state_ret == Open_Instruction))
                            {
                                beep_open(1);//beep_serial(1,100);   
                                #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                                s_log_event_value = EVENT_BUTTONOPEN_ERROR;  
                                #endif
                            }
                            else if (state_ret == Emergency_close_Instruction)
                            {
                                beep_open(1);//beep_serial(1,100);
                                #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                                s_log_event_value = EVENT_EMERGENCY_CLOSE;
                                #endif
                            }
                            else
                            {
                                relay_open(db_dev_info_get()->open_lock_time);
                                #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                                s_log_event_value = EVENT_BUTTON_PRESS;
                                #endif
                            }
                            #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                                if(s_log_event_value)
                                    fdb_event_log_append(s_log_event_value,0, 0);
                                s_log_event_value = 0;
                            #endif
                            UM_DEBUG("\n BUTTON low ret :%d \n", ret);
                        #endif

                        // static uint32_t last_time = 0;
                        // static uint32_t count = 0;
                        // if (last_time != 0 && (get_sys_time() - last_time) < 10)
                        // {
                        //     count++;
                        // }
                        // else
                        // {
                        //     count = 0;
                        //     g_exit_mode_timer_count = 20;//
                        // }
                        // last_time = get_sys_time();
    #if !MODE_WEB
            if (count == 2 && db_dev_info_get()->user_count == 0)
            {
                db_dev_info_get()->enter_added_mode = true;
                count = 0;
                app_enter_led_timer_used = app_easy_timer(10, app_enter_led_timer_handler);//

                last_time = 0;

                // 60s锟斤拷锟剿筹拷
                app_exit_mode_timer_used = app_easy_timer(3000, app_exit_mode_timer_handler);//

            }
    #endif
                    }
                    else if (mode == MODE_SENSOR)
                    {
                        #if OUTPUT_2_UART_EXT
                        bool iostate = GPIO_GetPinStatus(port, pin);
                        uint8_t data[2] = {0};
                        data[0] = iostate;
                        send2host((uint8_t *)data,1,DATA_SENSOR);
                        #else
                            #if (ENABLE_SENSOR_CHECK)
                            bool iostate = gpio_read_state(SENSOR_IN_PIN);
                            sensor_check_event(iostate);
                            UM_DEBUG("\n SENSOR low iostate :%d \n", iostate);
                            #endif
                        #endif
                    }
                    #if ( (CPU_CARD) || (EXT220) )
                    else if(mode == MODE_ARM)
                    {
                        #if OUTPUT_2_UART_EXT
                        bool iostate = GPIO_GetPinStatus(port, pin);
                        uint8_t data[2] = {0};
                        data[0] = iostate;
                        send2host((uint8_t *)data,1,DATA_ARM);
                        #endif
                    }
                    #endif

            }
            #endif

            io_status[mode] = IO_INPUT_RESULT;
        }
        else if ((io_status[mode] == IO_INPUT_RESULT) && !ret)
        {
            #if (CONTROL == CONTROL_WG)
                #if READ_VERSION_3
                if (mode == MODE_LED)
                {
                    led_control(LED_RED,true,0);
                }
                else
                {
                    GPIO_SetInactive(BEEP_PORT,BEEP_PIN);
                }
                #else
                    led_control(LED_RED,true,0);
                    GPIO_SetInactive(BEEP_PORT,BEEP_PIN);
                #endif
            #else
                if (mode == MODE_LOCK)
                {
                    UM_DEBUG("\n BUTTON high ret :%d \n", ret);
                }
                else if (mode == MODE_SENSOR)
                {
                    #if OUTPUT_2_UART_EXT
                        bool iostate = GPIO_GetPinStatus(port, pin);
                        uint8_t data[2] = {0};
                        data[0] = iostate;
                        send2host((uint8_t *)data,1,DATA_SENSOR);
                    #else
                        #if (ENABLE_SENSOR_CHECK)
                        bool iostate = gpio_read_state(SENSOR_IN_PIN);
                        sensor_check_event(iostate);
                        UM_DEBUG("\n SENSOR high iostate :%d \n", iostate);    
                        #endif
                    #endif
                }
                #if ( (CPU_CARD) || (EXT220) )
                else if (mode == MODE_ARM)
                {
                    #if OUTPUT_2_UART_EXT
                    bool iostate = GPIO_GetPinStatus(port, pin);
                    uint8_t data[2] = {0};
                    data[0] = iostate;
                    send2host((uint8_t *)data,1,DATA_ARM);
                    #endif
                }
                #endif
            #endif
            io_status[mode] = !IO_INPUT_RESULT;
        }
}
#endif
#endif
void reader_io_check(void)
{
#if 0
    if (GPIO_GetPinStatus(BEEP_IN_PORT, BEEP_IN_PIN) == true)
    {
        door_close = true;
    }
    else
    {
        door_close = false;
    }

    if (GPIO_GetPinStatus(LED_IN_PORT, LED_IN_PIN) == true) //锟斤拷锟斤拷
    {
        lock_close = true;
    }
    else
    {
        lock_close = false;
    }
    if (!open_door && !door_close)
    {
        alarm = true;
        GPIO_SetActive(BEEP_PORT, BEEP_PIN);
        delay_ms(100);
        GPIO_SetInactive(BEEP_PORT, BEEP_PIN);
    }
    else
    {
        alarm = false;
    }
#elif (DEV_INIT >= DEV_INIT_BY_BUTTON)
    #if ((DEVICE_TYPE != DEV_TOUCH_CONTROLLER) && !LOCK_MODULE_AIERJ)    //Important!!!
        #if (ENABLE_BUTTON_CHECK)
        #if (!GPIO_BUTTON_RELAY_OUT)
            input_check(BUTTON_IN_PIN,false,MODE_LOCK);
        #endif
        #endif
        #if (DEVICE_TYPE == DEV_EXT_CONTROLLER)
            input_check(SENSOR_IN_PIN,false,MODE_SENSOR);
            #if ( (CPU_CAED) || (EXT220) )
            input_check(ARM_PORT,ARM_PIN,false,MODE_ARM);
            #endif
        #else
            #if (ENABLE_SENSOR_CHECK)
                #ifdef SENSOR_IN_PIN
                input_check(SENSOR_IN_PIN,false,MODE_SENSOR);
                #endif
            #endif
        #endif
    #endif
#elif (CONTROL == CONTROL_WG)
        #if (READ_VERSION_3)
            input_check(BEEP_IN_PIN,false,MODE_BEEP);
            input_check(LED_IN_PIN,false,MODE_LED);
        #else
            input_check(BEEP_IN_PIN,true,MODE_BEEP);
        #endif
#elif BLE_LOCK
    #if LOCK_MODULE_AIERJ
        //no input check for moudle,to avoid some error input check
    #else
        #if !LOCK_MOTOR_PWM_HKMG
//          lock_input_check(OPEN_SWITCH_PORT, OPEN_SWITCH_PIN,false,0);//pb
            #ifdef LOCK_SWITCH_PORT
                    lock_input_check(LOCK_SWITCH_PIN,false,2);
            #endif
//          lock_input_check(MECH_SWITCH_PORT, MECH_SWITCH_PIN,false,1);//pb
    #if (FINGER)
            lock_input_check(FINGER_IN_PIN, true, MODE_FINGER);//锟斤拷锟皆斤拷锟斤拷锟斤拷锟斤拷为指锟狡达拷锟斤拷锟脚ｏ拷锟竭碉拷平锟斤拷效
    #endif
        #endif
    #endif
#endif
}


