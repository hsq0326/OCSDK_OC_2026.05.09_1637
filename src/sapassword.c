#include "sapassword.h"
#include "db.h"
#include "crc16.h"
#include "pcf8563.h"
#include "time.h"
#if (RTC)


#define COMM_USER_PASSWORD_CHECK(value,cmd,subcmd,isWiFi) { 		\
	if (!modify_user_passwd(value))									\
	{																\
		l2_response(cmd,subcmd,ERROR_PASSWD,isWiFi);				\
		return ERROR_PASSWD;										\
	}																\
}
static  char key_de_table[][10] = {
				{0,8,5,3,1,6,4,9,7,2,},
				{3,8,9,4,2,6,5,1,7,0,},
				{9,0,4,8,6,7,5,2,1,3,},
				{3,8,1,7,0,5,4,2,9,6,},
				{1,2,4,7,6,8,5,0,3,9,},
				{6,4,2,9,0,7,1,3,8,5,},
				{3,5,4,6,1,7,0,8,9,2,},
				{2,5,0,8,3,9,7,4,6,1,}};

#if TMP_PWD_V21
int32_t key_password_check(uint32_t *half_hours , uint8_t crc)
{
#if TMP_PWD_V21
//    uint8_t key[]= {0x4d,0x3c,0x2b,0x1a,   0x8b,0x7a,0x6f, 0x5e,  0x6f,0x7e,0x8d,0x9c,   0x2e,0x3c,0x4b,0x5a};
    //key = (uint8_t *) (db_dev_info_get()->att.key2);
	//key = (uint8_t *) (db_dev_info_get()->att.key);
	uint8_t *key;
	uint8_t att_key[16];
	uint8_t key_time[3];
	struct tm time;
	rtc_get_time_pcf8563(&time);
	key_time[0] =time.tm_year - 2000 + 1900;
	key_time[1] =time.tm_mon + 1;
	key_time[2] =time.tm_mday;
//	key_time[3] =time.tm_hour;
	memset(att_key,0x00,sizeof(att_key));
	memcpy(att_key,db_dev_info_get()->mfkey,6);
	memcpy(att_key+6,key_time,sizeof(key_time));
	key = (uint8_t *)att_key;
	for (int i=0; i<5; i++)   
#else
	#if (TK_KEY_ENABLE)
		uint8_t *key;
		uint8_t att_key[16];
		uint8_t key_time[3];
		struct tm time;
		rtc_get_time_pcf8563(&time);
		key_time[0] =time.tm_year - 2000 + 1900;
		key_time[1] =time.tm_mon + 1;
		key_time[2] =time.tm_mday;
		memset(att_key,0x00,sizeof(att_key));
		memcpy(att_key,db_dev_info_get()->mfkey,6);
		memcpy(att_key+6,key_time,sizeof(key_time));
		key = (uint8_t *)att_key;
	#else
		uint8_t *key;
		key = (uint8_t *) (db_dev_info_get()->key);
	#endif
    for (int i=0; i<6; i++)
#endif   
	{
		uint16_t crc_local = crc16(*half_hours & 0xffff,\
												key,\
												sizeof(db_dev_info_get()->key));
#if TMP_PWD_V21
        if (crc_local%10 == crc)
#else
		if (crc_local%100 == crc)
#endif            
		{
			return i;
		}
		*half_hours = ((*half_hours + 999999) - 111111)%999999;
		crc = ((crc + 99) - 22)%99;
	}
	return 0xFF;
}

bool is_timeout(volatile uint32_t half_hours)
{
	half_hours = half_hours & 0xffffff;
	struct tm  time;
//    uint8_t tmp_day = 0;
//    uint8_t unit_num = 0;
#if 1
	time.tm_sec = 00;
	time.tm_min = 00;
	time.tm_hour = 00;
	time.tm_mday = 9;
	time.tm_wday = 00;
	time.tm_mon = 11 - 1 ;
	time.tm_year = 15 + 2000 - 1900;

	volatile uint32_t time_stamp_start =  time_tm_to_stamp(&time) ; //1279517056
#else
	// count start with 2015 year 11 month                                                                                               
	volatile uint32_t time_stamp_start = 1276925056;
#endif
	volatile uint32_t time_stamp_end = rtc_get_time_pcf8563(&time);

#if TMP_PWD_V21
////        tmp_day = half_hours /10000;
////        unit_num = half_hours  %10;
////        if((time.tm_mday %10 != tmp_day) || (unit_num != db_dev_info_get()->att.DeviceID && db_dev_info_get()->att.DeviceID !=0 ))
////        {
////            return true;
////        }
//		if(db_dev_info_get()->att.DeviceID ==0)
//		{
//			return false;
//		}
//		time_stamp_end = (time_stamp_end - time_stamp_start) / 3600;
//        // half hour 3830 3913
//        if (time_stamp_end >  half_hours)
//        {
//            //time out
//            return true;
//        }else
//        {
//            if((half_hours - time_stamp_end) > 168)
//            {
//                //the stay time more then 1 week(24*7 = 168),not alllowed, 
//                return true;
//            }
//        }
	char pwd[10] = {0};
	uint16_t uint_id;
	uint8_t hours;
	// rtc_get_time_pcf8563(&time);
	sprintf(pwd,"%05d",half_hours);
	pwd[0] &= 0xf3;
	pwd[3] &= 0xf3;
	half_hours = atoi(pwd);
	half_hours = half_hours & 0xffffff;
	
	uint_id = (half_hours/100);
	hours   = (half_hours%100);
	if(0 == db_dev_info_get()->DeviceID)//??   DOOR
	{
		if((hours > 24) || (hours < time.tm_hour))//????   TIME ERROR 
		{
			return true;
		}
	}
	else if(db_dev_info_get()->DeviceID == uint_id)
	{
		if((hours > 24)|| (hours < time.tm_hour))
		{
			return true;
		}
	}
	else
	{
		return true;
	}
	
	return false;
        
#else
	time_stamp_end = (time_stamp_end - time_stamp_start) / 3600;
	// half hour 3830 3913
	if (time_stamp_end >  half_hours)
	{
			//time out
			return true;
	}else
	{
			if((half_hours - time_stamp_end) > 168)
			{
					//the stay time more then 1 week(24*7 = 168),not alllowed, 
					return true;
			}
	} 
	return false;	
#endif
}
bool key_password_decode(uint8_t  *pwd)
{
	uint32_t half_hours = 0;
	uint32_t i = 0;
	uint32_t hours_en = atoi((char *)pwd);
#if TMP_PWD_V21     
	struct tm time;
	uint8_t mday,myear;
	uint8_t crc = hours_en % 10;
	rtc_get_time_pcf8563(&time);
	mday = time.tm_mday;
	myear = (time.tm_year-2000+1900)%10;
#else
    uint8_t crc = hours_en % 100;
#endif    
	while (*pwd != '\0')
	{
		*pwd -= 0x30;
#if TMP_PWD_V21 
		*pwd = key_de_table[(4-i+crc+mday+myear)%8][*pwd];
#elif TK_KEY_ENABLE
		*pwd = key_de_table[(5-i+crc+db_dev_info_get()->att.DeviceID)%8][*pwd];
#else
    *pwd = key_de_table[(5-i+crc)%8][*pwd];
#endif        
		//*pwd = key_de_table[(i+crc)%8][*pwd];
		half_hours = half_hours*10 + *pwd;
		pwd++;
		i++;
#if TMP_PWD_V21        
		if (i >= 5)
#else
    	if (i >= 6) 
#endif        
		{
			break;
		}
	}
#if TMP_PWD_V21  
    uint8_t limitCount = ((half_hours/1000) % 10) & 0x04;
#endif 
	uint8_t count = key_password_check(&half_hours,crc);
	if (count == 0xFF)
	{
		return false;
	}
#if TK_KEY_ENABLE
	if (is_floor(half_hours))
	{
		return false;
	}
#else
	if (is_timeout(half_hours))
	{
		return false;
	}
#endif
    
#if TMP_PWD_LIMIT 
	#if TMP_PWD_V21 
			if (limitCount == 0 )
			{
				return true;
			}
	#endif
	#if TMP_PWD_V21 
			tmp_pwd_e res = db_find_tmp_pwd(hours_en,true);    
			if (res == PWD_OK)
			{
				return false;
			}   
	#else
			tmp_pwd_e res = db_find_tmp_pwd(half_hours|(count << 24),true);
			if (res == PWD_OK)
			{
				return true;
			}
			else if (res == PWD_TIMES_EXPIRE)
			{
				return false;
			}
	#endif
	#if TMP_PWD_V21  
		else if (limitCount > 0 )    
	#else        
		else if (count > 0 )
	#endif        
	{
		// save password
    #if TMP_PWD_V21 
        tmp_pwd_e res = db_add_tmp_pwd(hours_en,1);    
    #else        
		db_add_tmp_pwd(half_hours|(count << 24),count-1);
    #endif    
	}
#endif    
	return true;  
}

#endif

int32_t key_password_check_alone(uint32_t *half_hours , uint8_t crc)
{
	uint8_t *key;
	key = (uint8_t *)(db_dev_info_get()->key);
    for (int i = 0; i < 6; i++)
	{
		uint16_t crc_local = crc16(*half_hours & 0xffff, key, sizeof(db_dev_info_get()->key));
		if (crc_local % 100 == crc)            
		{
			return i;
		}
		
		*half_hours = ((*half_hours + 999999) - 111111) % 999999;
		crc = ((crc + 99) - 22) % 99;
	}
	
	return 0xFF;
}

bool is_timeout_alone(volatile uint32_t half_hours)
{
	half_hours = half_hours & 0xffffff;
	struct tm time;
	time.tm_sec = 0;
	time.tm_min = 0;
	time.tm_hour = 0;
	time.tm_mday = 9;
	time.tm_wday = 0;
	time.tm_mon = 11 - 1;
	time.tm_year = 15 + 2000 - 1900;
	volatile uint32_t time_stamp_start =  time_tm_to_stamp(&time);   // 1279517056
	volatile uint32_t time_stamp_end = rtc_get_time_pcf8563(NULL);
	time_stamp_end = (time_stamp_end - time_stamp_start) / 3600;
	// half hour 3830 3913
	if (time_stamp_end > half_hours)
	{// time out
		return true;
	}
	else
	{
		if((half_hours - time_stamp_end) > 168)
		{// the stay time more then 1 week(24*7 = 168),not alllowed, 
			return true;
		}
	}
	return false;
}
// bool key_password_decode(char *pwd)//char 修改 uint8_t 规避gcc编译报错
bool key_password_decode_alone(uint8_t *pwd)
{
	uint32_t half_hours = 0;
	uint32_t i = 0;
	uint32_t hours_en = atoi((char *)pwd);
    uint8_t crc = hours_en % 100;   
	while (*pwd != '\0')
	{
		*pwd -= 0x30;
        *pwd = key_de_table[(5-i+crc)%8][*pwd];
		half_hours = half_hours*10 + *pwd;
		pwd++;
		i++;
        if (i >= 6)       
		{
			break;
		}
	}
	uint8_t count = key_password_check_alone(&half_hours, crc);
	if (count == 0xFF)
	{
		return false;
	}
	if(is_timeout_alone(half_hours))
	{
		return false;
	}
	return true;  
}
#endif
