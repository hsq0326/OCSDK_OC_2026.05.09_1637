/*
 * iic_key.c
 *
 *  Created on: May 13, 2026
 *      Author: Administrator
 */
#include "iic_key.h"
#include "device_config.h"
#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include "wg_key.h"
#include "user.h"
#include "db.h"
#include "tinydb_user.h"
#include "event_log.h"
#include "file_clock.h"
#include "sapassword.h"

#include "um_i2c.h"
#include "um_sys.h"
#include "um_gpio.h"

uint8_t online_verify_type = 0;
static uint8_t detected_addr = 0;
extern uint8_t save_key_input[KEY_BUFFER_MAX];

#define I2C_DEV         UM_I2C_DEV_0
static osEventFlagsId_t s_um_i2c_dev0_event = NULL;

#if (TOUCH_KEY)
    #if (TOUCH_KEY_JR9016)
    #define KEY_1 0x0008
    #define KEY_2 0x1000
    #define KEY_3 0x0100

    #define KEY_4 0x0004
    #define KEY_5 0x2000
    #define KEY_6 0x0200

    #define KEY_7 0x0002
    #define KEY_8 0x4000
    #define KEY_9 0x0400

    #define KEY_0 0x8000
    #define KEY_STAR 0x0001
    #define KEY_SHARP 0x0800

    #define B_KEY_1 0x0100
    #define B_KEY_2 0x0200
    #define B_KEY_3 0x0400

    #define B_KEY_4 0x0800
    #define B_KEY_5 0x1000
    #define B_KEY_6 0x0010

    #define B_KEY_7 0x0008
    #define B_KEY_8 0x0004
    #define B_KEY_9 0x0002

    #define B_KEY_0 0x0001
    #define B_KEY_STAR 0x8000
    #define B_KEY_SHARP 0x2000
    #else
    #define KEY_1 0x0100
    #define KEY_2 0x0200
    #define KEY_3 0x0400

    #define KEY_4 0x0800
    #define KEY_5 0x1000
    #define KEY_6 0x0010

    #define KEY_7 0x0008
    #define KEY_8 0x0004
    #define KEY_9 0x0002

    #define KEY_0 0x0001
    #define KEY_STAR 0x8000
    #define KEY_SHARP 0x2000
    #endif
// 统一键码（内部使用，避免不同IC的值冲突）
#define KEY_U_0     0x01
#define KEY_U_1     0x02
#define KEY_U_2     0x04
#define KEY_U_3     0x08
#define KEY_U_4     0x10
#define KEY_U_5     0x20
#define KEY_U_6     0x40
#define KEY_U_7     0x80
#define KEY_U_8     0x100
#define KEY_U_9     0x200
#define KEY_U_STAR  0x400
#define KEY_U_SHARP 0x800
static char get_keyvalue(uint8_t array[])
{
    uint8_t key_wg = 0;
    char tempval = '\0';
    uint16_t key_input = 0;
    uint16_t unified_key = 0;
#if (TOUCH_KEY_JR9016)
    if(detected_addr == KEY_I2C_DEVICE_ADDR){
        key_input = (array[0] << 8) | (array[1]);
    }
    else{
        if(array[0] & (0x01 << 6))
            key_input = (array[1] << 8) | (array[2]);
    }
#else
    key_input = (array[0] << 8) | (array[1]);
#endif
#if (KEY_DEBUG)
    UM_DEBUG("key_input: 0x%04x\r\n", key_input);
#endif
#if 0
    switch (key_input)
    {
        case KEY_0:
        {
            key_wg = 0;
            tempval = '0';
        }
        break;
        case KEY_1:
        {
            key_wg = 1;
            tempval = '1';
        }
        break;
        case KEY_2:
        {
            key_wg = 2;
            tempval = '2';
        }
        break;
        case KEY_3:
        {
            key_wg = 3;
            tempval = '3';
        }
        break;
        case KEY_4:
        {
            key_wg = 4;
            tempval = '4';
        }
        break;
        case KEY_5:
        {
            key_wg = 5;
            tempval = '5';
        }
        break;
        case KEY_6:
        {
            key_wg = 6;
            tempval = '6';
        }
        break;
        case KEY_7:
        {
            key_wg = 7;
            tempval = '7';
        }
        break;
        case KEY_8:
        {
            key_wg = 8;
            tempval = '8';
        }
        break;
        case KEY_9:
        {
            key_wg = 9;
            tempval = '9';
        }
        break;
        case KEY_STAR: // clean all input
        {
            key_wg = 10;
            tempval = '*';
            // memset(key_password_buf, 0, sizeof(key_password_buf));
            // password_count = 0;
        }
        break;
        case KEY_SHARP:
        {
            key_wg = 11;
            tempval = '#';
            // key_password_buf[password_count] = '\0';
            // // check_local_passward(key_password_buf);
            // memset(key_password_buf, 0, sizeof(key_password_buf));
            // password_count = 0;
        }
        break;
        default:
            key_wg = 0;
            tempval = '\0';
            break;
    }
#else
    if(detected_addr == KEY_I2C_DEVICE_ADDR) {
        // BS83B16C 映射
        switch(key_input) {
            case B_KEY_1: unified_key = KEY_U_1; break;
            case B_KEY_2: unified_key = KEY_U_2; break;
            case B_KEY_3: unified_key = KEY_U_3; break;
            case B_KEY_4: unified_key = KEY_U_4; break;
            case B_KEY_5: unified_key = KEY_U_5; break;
            case B_KEY_6: unified_key = KEY_U_6; break;
            case B_KEY_7: unified_key = KEY_U_7; break;
            case B_KEY_8: unified_key = KEY_U_8; break;
            case B_KEY_9: unified_key = KEY_U_9; break;
            case B_KEY_0: unified_key = KEY_U_0; break;
            case B_KEY_STAR: unified_key = KEY_U_STAR; break;
            case B_KEY_SHARP: unified_key = KEY_U_SHARP; break;
            default:     unified_key = 0; break;
        }
    } else {
        switch(key_input) {
            case KEY_1: unified_key = KEY_U_1; break;
            case KEY_2: unified_key = KEY_U_2; break;
            case KEY_3: unified_key = KEY_U_3; break;
            case KEY_4: unified_key = KEY_U_4; break;
            case KEY_5: unified_key = KEY_U_5; break;
            case KEY_6: unified_key = KEY_U_6; break;
            case KEY_7: unified_key = KEY_U_7; break;
            case KEY_8: unified_key = KEY_U_8; break;
            case KEY_9: unified_key = KEY_U_9; break;
            case KEY_0: unified_key = KEY_U_0; break;
            case KEY_STAR: unified_key = KEY_U_STAR; break;
            case KEY_SHARP: unified_key = KEY_U_SHARP; break;
            default:     unified_key = 0; break;
        }
    }

    switch(unified_key) {
        case KEY_U_0:  key_wg = 0;  tempval = '0'; break;
        case KEY_U_1:  key_wg = 1;  tempval = '1'; break;
        case KEY_U_2:  key_wg = 2;  tempval = '2'; break;
        case KEY_U_3:  key_wg = 3;  tempval = '3'; break;
        case KEY_U_4:  key_wg = 4;  tempval = '4'; break;
        case KEY_U_5:  key_wg = 5;  tempval = '5'; break;
        case KEY_U_6:  key_wg = 6;  tempval = '6'; break;
        case KEY_U_7:  key_wg = 7;  tempval = '7'; break;
        case KEY_U_8:  key_wg = 8;  tempval = '8'; break;
        case KEY_U_9:  key_wg = 9;  tempval = '9'; break;
        case KEY_U_STAR:  key_wg = 10; tempval = '*'; break;
        case KEY_U_SHARP: key_wg = 11; tempval = '#'; break;
        default:
            key_wg = 0;
            tempval = '\0';
            break;
    }
#endif
    #if (KEY_DEBUG)
        UM_DEBUG("tempval: %c\r\n\r\n", tempval);
    #endif
    //strcat(key_password_buf, temp);
    // if (tempval)
    //  key_password_buf[password_count - 1] = tempval;
    if(tempval == '\0')
        return '\0';
    beep_open(1);
    // if(!db_dev_info_get()->host_Or_reader_Mode)
    {
        #if ((WG_CONTROL_INPUT)|| (WG_CONTROL_OUTPUT)) && (DEVICE_TYPE != DEV_READER)
        if(db_dev_info_get()->host_Or_reader_Mode)
        {
            // wg_key_int(false);
            // wg_encode(&key_wg, 1);
            // mDelayuS(10*1000);
            // wg_key_int(true);
        }
        else
            wg_encode(&key_wg, 1);
        #else
            wg_encode(&key_wg, 1);
        #endif
    }
    return tempval;
}

#if (TOUCH_KEY_JR9016)
uint8_t password[KEY_BUFFER_MAX] = {0};
uint8_t password_index = 0;
uint8_t no_buttons_time = 0;
#if(CLOUD_PASSWORD)
extern uint16_t Key_WG_In_Oline_Time_cout;
extern bool g_is_wait_cloud_password;
#endif
void search_password(uint8_t *password, int len)
{
//    uint8_t save_password_input[11]={0};
    uint8_t find_flag = 0;
    bool open_door = false;
    no_buttons_time = 0;
    #if 0//(CARD_DB_ENABLE)
        db_card_t card_tmp;
        // extern cache_card_t *cards;
        db_card_t *cards_buf;
    #endif
    #if (USER_DB_ENABLE)
        db_user_t user_data = {0};
        extern cache_buf_t *users;
        // extern db_user_t *users_buf;
    #endif
    uint16_t s_log_event_value = 0;
    #if 0//(KEY_DEBUG)
        UM_DEBUG("password len = %d\r\n",len);
        for(int i = 0; i < len; i++)
        {
            UM_DEBUG("%c ",password[i]);
        }
        UM_DEBUG("\r\n");
    #endif
    password[len] = '\0';
//    strcpy((char *)save_password_input,(char *)password);
    #if (KEY > KEY_NONE)
        strcpy((char *)save_key_input,(char *)password);
    #endif
    int32_t password_number = atoi((char *)(password));
    int state_ret = Judge_The_Current_State(db_dev_info_get()->normally_op_or_cl);   //获取常开常闭状态
    #if(KEY_DEBUG)
        UM_DEBUG("password_number = %u\r\n",password_number);
    #endif
    um_set_cfun(0);
    if((len >= 4) && (len <= 9))
    {
        if(len <= 6)
        {
            // if(state_ret == Normal_Instruction)
            {
                if ((db_dev_info_get()->admin_password != 0) && (password_number == db_dev_info_get()->admin_password) && (state_ret == Normal_Instruction))
                {
                    find_flag = 1;
                    open_door = true;
                    s_log_event_value = EVENT_SUPPERPASSWORD_OK;
                #if (CLOUD_PASSWORD)
                    Key_WG_In_Oline_Time_cout = 0;
                #endif
                }
            }
        }
    #if RTC
        if(state_ret == Normal_Instruction)
        {
            if(!find_flag)
            {
                uint8_t s_key_input[KEY_BUFFER_MAX] =  {0};
                strcpy((char *)s_key_input,(char *)password);
                #if TMP_PWD_V21
                if(len == 6)
                {
                    if (key_password_decode((uint8_t *)s_key_input))
                    {
                        find_flag = 1;
                        open_door = true;
                        s_log_event_value = EVENT_TEMPPASSWORD;
                    }
                }
                #endif
                if(len == 8)
                {
                    if (key_password_decode_alone((uint8_t *)s_key_input))
                    {
                        find_flag = 1;
                        open_door = true;
                        s_log_event_value = EVENT_TEMPPASSWORD;
                    }
                }
            }
        }
    #endif
        if(state_ret == Normal_Instruction)
        {
            if((!find_flag))
            {
            #if 0//(CARD_DB_ENABLE)
                if (db_find_card(password_number, &card_tmp, cards_buf))
                {  
                #if (USER_DB_ENABLE) && (USER_TIME_DB_ENABLE)
                    check_time_passage(password_number, card_tmp.user_id,true);
                #endif
                }
                else if(db_find_card_byuserid(password_number, &card_tmp, cards_buf))// 读头传的是userid，则通过userid查找绑定的卡号
                {
                #if (USER_DB_ENABLE) && (USER_TIME_DB_ENABLE)
                    check_time_passage(card_tmp.card_no, card_tmp.user_id,true);
                #endif
                }
                else
            #endif
                {
                    #if (USER_DB_ENABLE)
                        if(db_find_password(password_number, &user_data, users))
                        {
                            find_flag = true;
                        #if  (USER_TIME_DB_ENABLE)
                            check_time_passage(password_number, user_data.user_id, false);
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
            
            #if(CLOUD_PASSWORD)
                if(db_dev_info_get()->host_Or_reader_Mode == HOST_MODE)
                {
                    g_is_wait_cloud_password = true;
                    #if (KEY_DEBUG)
                        UM_DEBUG("password_number = %s\r\n",password);
                    #endif
                    upload_Online_password(password, TYPE_PASSWORD, 0);    //此处需添加上报密码事件
                    Key_WG_In_Oline_Time_cout = 50;
                    online_verify_type = TYPE_PASSWORD;
                }
            #endif
            }
        }
    }
    if(open_door)
    {
        Open_allow();
        relay_open(db_dev_info_get()->open_lock_time);
        #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
        fdb_event_log_append(s_log_event_value,password_number, 0);
        #endif
        um_set_cfun(1);
    }
    else if((len >= 4) && (len <= 9))
    {
    #if(CLOUD_PASSWORD)
        if(!g_is_wait_cloud_password)
    #endif
        {
            if(state_ret == Emergency_close_Instruction)
            {
                s_log_event_value = EVENT_EMERGENCY_CLOSE;
                beep_serial(3,80);
            }
            else if((state_ret == Open_Instruction) || (state_ret == Close_Instruction) || (state_ret == Emergency_open_Instruction))
            {
                s_log_event_value = EVENT_ILLEGALTIME_ERROR;
                beep_serial(3,80);
            }
            else{
                s_log_event_value = EVENT_PASSWORD_ERROR;
                if(!find_flag)
                    beep_serial(2,80);
            }
            #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                // if(!find_flag)
            fdb_event_log_append(s_log_event_value,atoi((char *)(password)), 0);
            #endif
        }
        um_set_cfun(1);
        return ;
    }
    #if(CLOUD_PASSWORD)
        g_is_wait_cloud_password = false;
    #endif
}
void i2c_key_input(char key_value)
{
    uint8_t button_flag = 0;
//    char key_value = '\0';
//    key_value = read_key_val();
    #if (KEY_DEBUG)
        UM_DEBUG("key_value[] = %c\r\n",key_value);
        UM_DEBUG("password_index = %d\r\n",password_index);
    #endif
    switch (key_value)
    {
        case '*':
                password_index = 0;
                no_buttons_time = 0;
            break;
        case '#':
            #if (DEVICE_TYPE == DEV_MCHINE)
                if(db_dev_info_get()->host_Or_reader_Mode)
                    button_flag = 1;
            #elif (DEVICE_TYPE == DEV_READER)
                    button_flag = 1;
                    // password[password_index] = '\0';
            #endif
                no_buttons_time = 0;
            break;
        default:
            if(password_index > KEY_BUFFER_MAX)
            {
                password_index = 0;
                no_buttons_time = 0;
            }
            else
            {
                if(key_value != '\0')
                {
                    password[password_index++] = key_value;
                    no_buttons_time = 50;//5s
                }
                else
                {
                    #if (KEY_DEBUG)
                    UM_DEBUG("key_value[] = 0\r\n");
                    #endif
                }
            }
            break;
    }
    if(button_flag)
    {
        search_password(password, password_index);
        password_index = 0;
        button_flag = 0;
    }
//    key_value = '\0';
}
#endif

char read_key_val(void)
{
    int32_t ret = 0;
    char key_value = '\0';
    uint8_t reg_addr = 0;
    uint8_t rd_data[4];
    memset(rd_data, 0, sizeof(rd_data));

    um_i2c_cfg_t cfg = {
        .addr_type = UM_I2C_ADDR_TYPE_7BIT,
        .mode = UM_I2C_MODE_MASTER,
        .clk = UM_I2C_CLK_100KHZ,
        .timeout_ms = 1000
    };
    iic_clock();
    // 打开I2C设备
    if (um_i2c_open(I2C_DEV, &cfg) != UM_I2C_OK) {
        UM_DEBUG("read_key_val I2C open failed!\n");
        return key_value;
    }
    if(detected_addr == JR9016_KEY_I2C_DEVICE_ADDR)
        reg_addr = 0x00;
    else
        reg_addr = BS83B16C_READKEY_REG_ADDR;
    if((ret = um_i2c_write_read(I2C_DEV, detected_addr, &reg_addr, 1, rd_data, 3)) != UM_I2C_OK)
	{
		UM_DEBUG("111111 I2C read failed!\n");
        goto END;
	}
	#if (KEY_DEBUG)
    UM_DEBUG("I2C read success! Data: ");
    for (int i = 0; i < 3; i++) {
        UM_DEBUG("%02X ", rd_data[i]);
    }
	#endif
END:
    // 关闭I2C设备
    um_i2c_close(I2C_DEV);
	iic_unclock();
    key_value = get_keyvalue(rd_data);
    return key_value;
}

// 检测指定 I2C 地址是否有设备响应
// 返回 1: 有响应, 0: 无响应
static uint8_t i2c_probe_addr(uint8_t addr)
{
    int32_t ret = 0;
    uint8_t rd_data[4];
    um_i2c_cfg_t cfg = {
        .addr_type = UM_I2C_ADDR_TYPE_7BIT,
        .mode = UM_I2C_MODE_MASTER,
        .clk = UM_I2C_CLK_100KHZ,
        .timeout_ms = 1000
    };
    iic_clock();
	// 打开I2C设备
    if (um_i2c_open(I2C_DEV, &cfg) != UM_I2C_OK) {
        UM_DEBUG("i2c_probe_addr I2C open failed!\n");
        return 0;
    }
    uint8_t reg_addr = BS83B16C_READKEY_REG_ADDR;
    if((ret = um_i2c_write_read(I2C_DEV, addr, &reg_addr, 1, rd_data, 3)) != UM_I2C_OK)
	{
		UM_DEBUG("i2c_probe_addr I2C read failed!\n");
        um_i2c_close(I2C_DEV);
        iic_unclock();
        return 0;
	}
	#if 0//(KEY_DEBUG)
    UM_DEBUG("I2C read success! Data: ");
    for (int i = 0; i < 3; i++) {
        UM_DEBUG("%02X ", rd_data[i]);
    }
	#endif
    // 关闭I2C设备
    um_i2c_close(I2C_DEV);

	iic_unclock();
    return 1;
}

// 开机时调用，自动检测触摸 IC
void touch_ic_detect(void)
{
    if(i2c_probe_addr(JR9016_KEY_I2C_DEVICE_ADDR)) {
        detected_addr = JR9016_KEY_I2C_DEVICE_ADDR;
        // JR9016 可能还有额外的初始化或键值映射配置
    } else if(i2c_probe_addr(KEY_I2C_DEVICE_ADDR)) {
        detected_addr = KEY_I2C_DEVICE_ADDR;
    } else {
        detected_addr = JR9016_KEY_I2C_DEVICE_ADDR; // 未检测到,默认设置为JR9016的地址
    }
//    UM_DEBUG("detected_addr: %02x \r\n", detected_addr);
}
volatile char g_key_value = '\0';
volatile char s_key_value = '\0';
extern volatile bool g_iic_key_flag;
void key_GPIO_isr_callback(um_gpio_num_e pin, uint32_t param)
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
        if(pin == KEY_INT)
        {
            osEventFlagsSet(s_um_i2c_dev0_event, 0x1);
//             s_key_value = read_key_val();
// #if (KEY_DEBUG)
//        UM_DEBUG("IRQ -->g_key_value[] = %c\r\n",g_key_value);
// #endif
//         if(s_key_value != '\0')
//         {
//             g_key_value = s_key_value;
//             g_iic_key_flag = true;
//         }
        }
    }    
}
#if 0
void i2c_key_task(void *args)
{
    unused(args);
    for (;;) {
        uint32_t flags = (uint32_t)osEventFlagsWait(s_um_i2c_dev0_event, 0x1, osFlagsWaitAny, osWaitForever);
        if (flags > 0) {
            s_key_value = read_key_val();
#if (KEY_DEBUG)
       UM_DEBUG("IRQ -->g_key_value[] = %c\r\n",g_key_value);
#endif
        if(s_key_value != '\0')
        {
            i2c_key_input(s_key_value);
        }
        }
    }
}
#endif
uint32_t i2c_key_event_wait(void)
{
    uint32_t flags = (uint32_t)osEventFlagsWait(s_um_i2c_dev0_event, 0x1, osFlagsWaitAny, 5);
    return flags;
}
void i2c_key_task(void)
{
    s_key_value = read_key_val();
#if (KEY_DEBUG)
       UM_DEBUG("task -->g_key_value[] = %c\r\n",g_key_value);
#endif
    if(s_key_value != '\0')
    {
        i2c_key_input(s_key_value);
    } 
}
void iic_key_init(void)
{
    int32_t ret;
    s_um_i2c_dev0_event = osEventFlagsNew(NULL);
#if 0
    // osThreadAttr_t attr;
    // memset(&attr, 0, sizeof(osThreadAttr_t));
    // attr.name ="lpuart_recv";
    // attr.stack_size = 2048*2;
    // attr.priority = 20;
    // osThreadNew(i2c_key_task, 0, &attr);
#endif
    um_gpio_cfg_t cfg = {
        .mode = UM_GPIO_MODE_ALTERNATE_0, // 普通GPIO模式
        .direction = UM_GPIO_DIRECTION_OUTPUT,
        .pull = UM_GPIO_PULL_UP
    };
    cfg.mode = UM_GPIO_MODE_ALTERNATE_0;
    cfg.direction = UM_GPIO_DIRECTION_INPUT;
    cfg.pull = UM_GPIO_PULL_UP;
    ret = um_gpio_init(KEY_INT, &cfg);
    um_gpio_ie_set(KEY_INT, UM_GPIO_IE_1);
    ret = um_gpio_register_isr(KEY_INT, UM_GPIO_INT_TRIG_FALLING, key_GPIO_isr_callback);
    if (ret != 0) {
        UM_DEBUG("GPIO17 isr fail error code:%d\n", ret);
    } else {
        um_gpio_disable_isr(KEY_INT);
        um_gpio_clear_isr(KEY_INT);
        ret = um_gpio_enable_isr(KEY_INT);
        if (ret != 0) {
            UM_DEBUG("GPIO17 isr fail error code:%d\n", ret);
        }
    }
}
#endif

