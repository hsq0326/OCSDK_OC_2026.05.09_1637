#include "um_gpio.h"
#include "um_rtc.h"
#include "um_ril.h"
#include "device_config.h"
#include "user.h"
#include "crc16.h"
#include "pcf8563.h"
#include "tinysyscfg.h"
#include "db.h"
#include "wg_key.h"
#include "tinydb_user.h"
#include "um_os.h"
#include "um_ril.h"
#include <ctype.h>


/*
*检测当前状态时常开还是常闭  normally_op_or_cl -> 状态  返回：1 -> 常开  0 -> 常闭  2 -> 正常状态
*
*/
uint8_t Judge_The_Current_State(uint8_t normally_op_or_cl)
{
	uint8_t normally_op_or_cl_state = normally_op_or_cl;
	if(normally_op_or_cl_state == 1)
		return 1;
	else if(normally_op_or_cl_state == 2)
		return 2;
	else if(normally_op_or_cl_state == 3)
		return 3;
	else
		return 0;
}
#if (KEY != KEY_NONE)
// void KEY_GPIO_isr_callback(um_gpio_num_e pin, uint32_t param)
// {
//     UM_DEBUG("GPIO %d isr active,param=%u\n", pin, param);
// }
#endif

int32_t gpio_init(void)
{
	int32_t ret;
    um_gpio_cfg_t cfg = {
        .mode = UM_GPIO_MODE_ALTERNATE_0, // 普通GPIO模式
        .direction = UM_GPIO_DIRECTION_OUTPUT,
        .pull = UM_GPIO_PULL_UP
    };
    cfg.mode = UM_GPIO_MODE_ALTERNATE_0;
    cfg.direction = UM_GPIO_DIRECTION_OUTPUT;
    cfg.pull = UM_GPIO_PULL_UP;
    ret = um_gpio_init(BEEP_O, &cfg);
    um_gpio_ie_set(BEEP_O, UM_GPIO_IE_1);
	um_gpio_set_level(BEEP_O, UM_GPIO_LEVEL_LOW);
	
	ret = um_gpio_init(LOCK_O, &cfg);
    um_gpio_ie_set(LOCK_O, UM_GPIO_IE_1);
	// um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_LOW);
	if(db_dev_info_get()->gpio_relay_cfg == RELAY_LOCK_HIGH)
		um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_LOW);
	else
		um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_HIGH);

	ret = um_gpio_init(RLED_O, &cfg);
    um_gpio_ie_set(RLED_O, UM_GPIO_IE_1);

	ret = um_gpio_init(RLED_O, &cfg);
    um_gpio_ie_set(GLED_O, UM_GPIO_IE_1);

	
	led_control(LED_RED, true, 0);
#if (ENABLE_BUTTON_CHECK)
	cfg.mode = UM_GPIO_MODE_ALTERNATE_0;
    cfg.direction = UM_GPIO_DIRECTION_INPUT;
    cfg.pull = UM_GPIO_PULL_UP;

	ret = um_gpio_init(BUTTON_IN_PIN, &cfg);
    um_gpio_ie_set(BUTTON_IN_PIN, UM_GPIO_IE_1);
#endif
#if (ENABLE_SENSOR_CHECK)
	ret = um_gpio_init(SENSOR_IN_PIN, &cfg);
    um_gpio_ie_set(SENSOR_IN_PIN, UM_GPIO_IE_1);
#endif
#if 0//(KEY != KEY_NONE)
	cfg.mode = UM_GPIO_MODE_ALTERNATE_0;
    cfg.direction = UM_GPIO_DIRECTION_INPUT;
    cfg.pull = UM_GPIO_PULL_UP;
    ret = um_gpio_init(KEY_INT, &cfg);
    if (ret != 0) {
        UM_DEBUG("KEY_INT init fail,err code:%d\n", ret);
        return -1;
    }
    um_gpio_ie_set(KEY_INT, UM_GPIO_IE_1);
    ret = um_gpio_register_isr(KEY_INT, UM_GPIO_INT_TRIG_BOTH_EDGES, KEY_GPIO_isr_callback);
    if (ret != 0) {
        UM_DEBUG("KEY_INT isr fail error code:%d\n", ret);
    } else {
        um_gpio_disable_isr(KEY_INT);
        um_gpio_clear_isr(KEY_INT);
        ret = um_gpio_enable_isr(KEY_INT);
        if (ret != 0) {
            UM_DEBUG("KEY_INT isr fail error code:%d\n", ret);
        }
    }
#endif

	return ret;
}
extern uint16_t g_beep_count;
void beep_open(uint32_t time_ms)
{
	// UM_DEBUG("beep_open time_ms:%d\n", time_ms);
	#if(!DEV_EXT_BC240_C3)
		um_gpio_set_level(BEEP_O, UM_GPIO_LEVEL_HIGH);
	#else
		#if (EXPAND  ==  EXPAND_AW9523DRV)
		 	aw9523_setio_value(1, 0x59, BEEP_O, AW9523B_GPIO_HIGH);
		#else
			um_gpio_set_level(BEEP_O, UM_GPIO_LEVEL_HIGH);
		#endif
	#endif
	g_beep_count = time_ms*10;
}
void beep_close(void)
{
	um_gpio_set_level(BEEP_O, UM_GPIO_LEVEL_LOW);
}

// void beep_serial(int times, uint32_t ms)
// {
//     for (int i = 0; i < times; i++)
//     {
// 		um_gpio_set_level(BEEP_O, UM_GPIO_LEVEL_HIGH);
// 		osDelay(ms);
// 		um_gpio_set_level(BEEP_O, UM_GPIO_LEVEL_LOW);
// 		if(times >1)
// 			osDelay(50);
// 		else
// 			osDelay(5);
//     }
// }
/* 在文件顶部附近添加状态机变量 */
typedef enum {
    BEEP_SERIAL_STATE_IDLE = 0,
    BEEP_SERIAL_STATE_ON,
    BEEP_SERIAL_STATE_GAP,
} beep_serial_state_t;

static beep_serial_state_t s_beep_serial_state = BEEP_SERIAL_STATE_IDLE;
static int s_beep_serial_times_left = 0;
static uint16_t s_beep_serial_duration = 0;
static uint16_t s_beep_serial_gap = 0;
static uint16_t s_beep_serial_cnt = 0;
static volatile uint8_t s_beep_serial_new = 0;  // 新增

/* 内部辅助：直接拉高蜂鸣器GPIO，不设置 g_beep_count */
static void beep_gpio_high(void)
{
    #if(!DEV_EXT_BC240_C3)
        um_gpio_set_level(BEEP_O, UM_GPIO_LEVEL_HIGH);
    #else
        #if (EXPAND == EXPAND_AW9523DRV)
            aw9523_setio_value(1, 0x59, BEEP_O, AW9523B_GPIO_HIGH);
        #else
            um_gpio_set_level(BEEP_O, UM_GPIO_LEVEL_HIGH);
        #endif
    #endif
}

/* 修改 beep_serial：不再阻塞，仅初始化状态机 */
void beep_serial(int times, uint32_t ms)
{
    if (times <= 0) {
        return;
    }

    s_beep_serial_times_left = times;
    s_beep_serial_duration   = (ms < 10) ? 1 : ((ms + 9) / 10);  // 100ms 精度，向上取整
    s_beep_serial_gap        = (times > 1) ? 5 : 1;                 // 50ms -> 1 tick (100ms)
    s_beep_serial_cnt        = 0;//s_beep_serial_duration;
    s_beep_serial_state      = BEEP_SERIAL_STATE_ON;
	s_beep_serial_new        = 1;

    beep_gpio_high();
}

/* 每 100ms 在 base_ostimer_callback 中调用 */
void beep_serial_tick_handler(void)
{
	if (s_beep_serial_new) {
        s_beep_serial_new = 0;
        return;
    }
    if (s_beep_serial_state == BEEP_SERIAL_STATE_ON) {
        s_beep_serial_cnt++;
        if (s_beep_serial_cnt >= s_beep_serial_duration) {
            beep_close();
            s_beep_serial_times_left--;
            s_beep_serial_cnt = 0;
            if (s_beep_serial_times_left > 0) {
                s_beep_serial_state = BEEP_SERIAL_STATE_GAP;
            } else {
                s_beep_serial_state = BEEP_SERIAL_STATE_IDLE;
            }
            return;
        }
    } else if (s_beep_serial_state == BEEP_SERIAL_STATE_GAP) {
        s_beep_serial_cnt++;
        if (s_beep_serial_cnt >= s_beep_serial_gap) {
            s_beep_serial_state = BEEP_SERIAL_STATE_ON;
            s_beep_serial_cnt = 0;
            beep_gpio_high();
            return;
        }
    }
}

void beep_serial_handler(void)
{
    /* 已合并到 base_ostimer_callback 的 beep_serial_tick_handler，此处保留空实现 */
}

static bool N_open_door = false; 
void Open_allow(void)
{
    N_open_door = true;
}
void Close_allow(void)
{
    N_open_door = false;
}
uint32_t g_lock_close_timer_count;
void lock_open(uint32_t times)
{
	g_lock_close_timer_count = times * OPEN_LOCK_TIMER;
    if (g_status->lock_status)
    {
        return ;
    }
	if(db_dev_info_get()->gpio_relay_cfg == RELAY_LOCK_HIGH)
		um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_HIGH); 
	else
		um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_LOW);
	led_control(LED_GREEN, true, 0);
	g_status->lock_status = 1;
}
void app_lock_close_timer_handler(void)
{
	if(db_dev_info_get()->gpio_relay_cfg == RELAY_LOCK_HIGH)
		um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_LOW);
	else
		um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_HIGH);
	led_control(LED_RED, true, 0);
	g_status->lock_status = 0;
    Close_allow();
}
void relay_open(uint32_t time_s)
{
    unused(time_s);
	beep_open(5);
	if(DEV_SWITCH != db_dev_info_get()->lock_or_switch)
	{
		lock_open(time_s);
	}
	else
	{
		static bool switcher_state = true;
		if (switcher_state)
		{
			if(db_dev_info_get()->gpio_relay_cfg == RELAY_LOCK_HIGH)
				um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_HIGH); 
			else
				um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_LOW);
			led_control(LED_GREEN, true, 0);
		}
		else
		{
			if(db_dev_info_get()->gpio_relay_cfg == RELAY_LOCK_HIGH)
				um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_LOW);
			else
				um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_HIGH);
			led_control(LED_RED, true, 0);
		}
		switcher_state = !switcher_state;
	}
}
void check_relay_open(uint32_t time_s)
{
	unused(time_s);
	if(DEV_SWITCH != db_dev_info_get()->lock_or_switch)
	{
		;
	}
	else
	{
		if(db_dev_info_get()->m_lock_status == 1)
		{
			if(db_dev_info_get()->gpio_relay_cfg == RELAY_LOCK_HIGH)
				um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_HIGH); 
			else
				um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_LOW);
			led_control(LED_GREEN, true, 0);
			g_status->lock_status = 0;
		}
		else
		{
			if(db_dev_info_get()->gpio_relay_cfg == RELAY_LOCK_HIGH)
				um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_LOW);
			else
				um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_HIGH);
			led_control(LED_RED, true, 0);
			g_status->lock_status = 0;
		}
	}
}
void Mode_Led_lock(uint8_t mode)
{
	if(mode == Open_Instruction)//开锁
	{
		if(db_dev_info_get()->gpio_relay_cfg == RELAY_LOCK_HIGH)
			um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_HIGH); 
		else
			um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_LOW);
		led_control(LED_GREEN, true, 0);
		g_status->lock_status = 1;
		Open_allow();
	}
	else if(mode == Emergency_close_Instruction)//关锁
	{
		if(db_dev_info_get()->gpio_relay_cfg == RELAY_LOCK_HIGH)
			um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_LOW); 
		else
			um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_HIGH);
		led_control(LED_RED, true, 0);
		g_status->lock_status = 0;
		Close_allow();
	}
	else{
		if(mode == NONE_Instruction)
		{
			if(g_status->g_mqtt_state == 1)
			{
				led_control(LED_RED, true, 0);
			}
			if(db_dev_info_get()->gpio_relay_cfg == RELAY_LOCK_HIGH)
				um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_LOW); 
			else
				um_gpio_set_level(LOCK_O, UM_GPIO_LEVEL_HIGH);
			g_status->lock_status = 0;
			Close_allow();
		}
	}

}
#if 1
uint8_t checkCardLevel(uint8_t *cardData, uint8_t devid)
{
	struct tm curtime = {0};
	uint32_t ucurtime = 0;
	uint32_t starttime = 0, endtime = 0;
	uint8_t nbyte = 0,nbit = 0;
	uint16_t crc = 0,comcrc = 0;
	// UM_DEBUG("checkCardLevel p");
	// for(uint8_t i = 0; i < 48; i++)
	// {
	// 	UM_DEBUG(" %02x",cardData[i]);
	// }
	// UM_DEBUG("\n");
	
#if (TK_CARD_ENABLE)    
	if(cardData[0] != 'X')
#else 
	if(cardData[0] != 'G')
#endif
	{
		return -1;
	}
#if (RTC)	
	rtc_get_time_pcf8563(&curtime);
#endif
#if (TK_CARD_ENABLE)
	memcpy(&starttime, cardData+7,4);
	memcpy(&endtime, cardData+7+4,4);
#else
	memcpy(&starttime, cardData+2,4);
	memcpy(&endtime, cardData+2+4,4);
#endif
	//starttime = *(uint32_t*)(cardData+2);
	//endtime = *(uint32_t*)(cardData+2+4);
	ucurtime = (curtime.tm_year+1900) * 1000000 + (curtime.tm_mon +1) * 10000 + curtime.tm_mday * 100 + curtime.tm_hour;
#if (RFID_DEBUG)
	UM_DEBUG("%s---->ucurtime:%u,starttime:%u,endtime:%u\r\n", __func__, ucurtime, starttime, endtime);
#endif
	#if CARD_NOCHECK_STARTTIME
	if(ucurtime > endtime)
	#else
	if(ucurtime < starttime || ucurtime > endtime)
	#endif
	{
		// printf("checkCardLevel return 2\n");
		return -2;
	}
	crc = crc16(0, cardData, 48 -2);
	memcpy(&comcrc, cardData+  46,2);
#if (RFID_DEBUG)
	UM_DEBUG("%s----> crc:%x, comcrc:%x\r\n", __func__, crc, comcrc);
#endif
	if(crc != comcrc)
	{
		// UM_DEBUG("checkCardLevel return 3\n");
		return -3;
	}
	//devid = db_dev_info_get()->att.DeviceID;
	//devid =241;
#if (TK_CARD_ENABLE)
	if( (cardData[CARD_DEVICE_ID1] != devid) && (cardData[CARD_DEVICE_ID2] != devid) && (cardData[CARD_DEVICE_ID3] != devid) )
	{
		UM_DEBUG("checkCardLevel return 4\n");
		return -4;
	}
#else
	nbyte =  devid/8 + 10;
	nbit = (7 - devid %8);
	
	#if HELP_SHIYAN_CUST
	if( ! (cardData[nbyte] & (1 << nbit)))
	{
		int i =0;
		for(i = 10; i<=45; i++)
		{
			if(cardData[i] != 0)
				return -4;
		}
	}
	#else	
	if( !(cardData[nbyte] & (1 << nbit)))
	{
		// UM_DEBUG("checkCardLevel return 4\n");
		return -4;
	}
	#endif
#endif
	return 0;
}
#endif
#if 0
bool check_admin_password(const uint8_t *password)
{
	int32_t old_password = 0;
	memcpy_with_netorder((uint8_t *)&old_password, password, 3);
	if (old_password == db_dev_info_get()->admin_password)
	{
		return true;
	}
	return false;
}
#endif
void ntohl(uint32_t *src,int n)
{
    uint32_t dst = 0;
    uint8_t *p = (uint8_t *)&dst;

    for (int j=0; j<n; j++)
    {
        for (uint32_t i=0; i<sizeof(*src); i++)
        {
            *(p+i) = *(((uint8_t *)(src)) + sizeof(*src)-i-1);
        }
        *src = dst;
        src++;
    }
}

void memcpy_with_netorder(void *dst,const void *src,uint32_t n)
{
    uint8_t *dstt = dst;
    const uint8_t *srct = src;
    for (uint32_t i=0; i<n; i++)
    {
        *(dstt+i) = srct[n-i-1];
    }
}

uint32_t my_atoi(const char* src)
{
    uint32_t sum=0;
    while( ( *src != '\0') && (src != NULL) )
    {
        if(*src >= '0' && *src <= '9')
            sum = sum*10 + *src - '0';
        src++;
    }
    return sum;
}

void HexToStr(uint8_t *pbDest, uint8_t *pbSrc, int SrcLen)
{
    int i = 0;
    for (i = 0; i < SrcLen; i++)
    {
        sprintf((char*)(pbDest + i * 2), "%02X", (pbSrc[i] & 0xff));
    }
}

void StrToHex(uint8_t *pbDest, uint8_t *pbSrc, int DestLen)
{
    int i = 0;
    char h1,h2;
    uint8_t s1,s2;
    for (i = 0; i < DestLen; i++)
    {
        h1 = pbSrc[2*i];
        h2 = pbSrc[2*i+1];
        s1 = toupper(h1) - 0x30;
        if (s1 > 9)
        s1 -= 7;

        s2 = toupper(h2) - 0x30;
        if (s2 > 9)
           s2 -= 7;

        pbDest[i] = s1*16 + s2;
     }
}

void StrToDec(uint8_t *pbDest, uint8_t *pbSrc, int nLen)
{
    int i = 0;
    char h1,h2;
    uint8_t s1,s2;
    for (i = 0; i < nLen; i++)
    {
        h1 = pbSrc[2*i];
        h2 = pbSrc[2*i+1];
        s1 = h1 - 0x30;
        if (s1 > 9)
        s1 -= 7;

        s2 = h2 - 0x30;
        if (s2 > 9)
        s2 -= 7;
        pbDest[i] = s1*10 + s2;//时间同步，0x18表示18年
     }
}

void str2hex(char* str, char* hex)
{
    const char *cHex = "0123456789abcdef";

    int i = 0;

    while (*str)
    {
        hex[i*2]    = cHex[(*str & 0xf0) >> 4];
        hex[i*2+1]  = cHex[(*str & 0x0f)];

        str++;
        i++;
    }

    hex[i*2] = 0;
}
void uppertolower(char* src, char* dest, uint32_t SrcLen)
{
    uint32_t i = 0;
    for (i = 0; i < SrcLen; i++)
    {
        if (((src[i] >= 'A') && (src[i] <= 'Z')) /*|| ((src[i] >= 'a') && (src[i] <= 'z'))*/)
        {
            dest[i] = src[i] ^ 32;
        }
        if(( *src == '\0') || (src == NULL))
        {
            break;
        }
    }
}
#if (ENABLE_CHECK_CARDDATA_ORDER)
int mfkey_decode(uint8_t *src_key, uint8_t *dest_key)
{
    int ret = 0;
    // uint8_t ret_buf[12] = {0};
    uint8_t temp_key[14] = {0};
    uint8_t temp_src[7] = {0};
    uint8_t result[6] = {74, 90, 77, 84, 109, 111};//{0x4a,0x5a,0x4d,0x54,0x6d,0x6f};
    tmos_memset(dest_key, 0xff, 6);
    tmos_memcpy(temp_src, src_key, 6);
//    for(uint8_t i=0;i<6;i++)
//        PRINT("%x ", temp_src[i]);
    HexToStr(temp_key, temp_src, 6);
//    PRINT("\r\n mfkey_decode     temp_key:%s", (char *)temp_key);
    if(memcmp(temp_key, "FFFFFFFFFFFF", 12) == 0)
    {
        return -1;
    }
    for(int i = 0; i < 6; ++i) {
//        if(src_key[i] != 0xff)
        {
            // src_key[i] ^= result[i];
            dest_key[i] = src_key[i] ^ result[i];
        }
    }
    return ret;
}
#endif

void delay_us(uint32_t us)
{
    uint64_t start = um_rtc_get_time_us();
    while ((um_rtc_get_time_us() - start) < us) {
    }
}
void um_set_cfun(uint8_t state)
{
	if(state == 0)
	{
		if(g_status->g_mqtt_state == 1)
			;//um_ril_indicate_release_conn();
		else if(g_status->cereg_state == UM_RIL_CEREG_NOT_SEARCHING || g_status->cereg_state == UM_RIL_CEREG_SEARCHING 
			|| g_status->cereg_state == UM_RIL_CEREG_DENIED)
			at_set_service_state(0);//um_ril_set_cfun(0);
	}
	else
	{
		if(g_status->cereg_state == UM_RIL_CEREG_NOT_SEARCHING || g_status->cereg_state == UM_RIL_CEREG_SEARCHING 
                || g_status->cereg_state == UM_RIL_CEREG_DENIED)
            {
                at_set_service_state(1);//um_ril_set_cfun(1);
                osDelay(1000);
                um_ril_auto_dial_imp();
            }
	}
}

char *time_tm_to_string( char *string,int32_t size,struct tm *time)
{
    // assert(string != NULL);
    // assert(time != NULL);
    
	// 2015/03/24 11:57:30
	strftime(string,size, "%Y-%m-%d %H:%M:%S" , time);  

	return string;
}
