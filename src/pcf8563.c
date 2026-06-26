#include "device_config.h"
#include "pcf8563.h"
#include "file_clock.h"

#include "um_i2c.h"
#include "um_sys.h"
#include "um_gpio.h"

#if (RTC)

#define I2C_DEV         UM_I2C_DEV_0

typedef enum 
{
	SEC_ADDR = 2,
	MIN_ADDR,
	HOUR_ADDR,
	DAY_ADDR,
	WEEK_ADDR,
	MON_ADDR,
	YEAR_ADDR,
	TIME_SIZE,
} RTC__REG_ADDR;

uint32_t time_tm_to_stamp(struct tm *t)
{
	uint32_t tt;
	struct tm tmp;
	memcpy(&tmp, t, sizeof(struct tm));
	
	//夏令时 = 没有信息
	tmp.tm_isdst = -1;
	tt = mktime(&tmp)- 28800;
	return tt; 	
}

static uint8_t dec2bcd(uint8_t dec)
{
	uint32_t i = 0;
	uint8_t bcd = 0;
	uint8_t weight = 80;
	
	for (i = sizeof(dec) * 8; i > (sizeof(dec)*8/2); i--)
	{
		if (dec/weight == 1)
		{
			bcd |= (0x01 << (i-1));
		}
		dec = dec % weight;
		weight = weight / 2;
	}
	bcd += (dec);
	
	return bcd;
    // return (dec+(dec/10)*6);
}

static  uint8_t bcd2dec(uint8_t bcd)
{
	uint32_t i = 0;
	uint8_t dec = 0;
	uint8_t weight = 80;
	
	for (i = sizeof(bcd) * 8; i > sizeof(bcd) * 8 / 2; i--)
	{
		if (bcd & (0x01 << (i-1)))
		{
			dec += weight;
		}
		weight = weight / 2;
	}
	dec += bcd & 0x0f;
	return dec;

    // return (bcd-(bcd>>4)*6);
}

void um_i2c_init(void)
{
    um_gpio_cfg_t gpio_cfg = {
        .mode = UM_GPIO_MODE_ALTERNATE_1, 
        .direction = UM_GPIO_DIRECTION_OUTPUT,
        .pull = UM_GPIO_PULL_UP
    };

    um_gpio_init(I2C_MASTER_SDA, &gpio_cfg);
    um_gpio_init(I2C_MASTER_SCL, &gpio_cfg);
    um_gpio_ie_set(I2C_MASTER_SDA, UM_GPIO_IE_1);
    um_gpio_ie_set(I2C_MASTER_SCL, UM_GPIO_IE_1);
}
void rtc_set_time_pcf8563(const uint8_t *time, bool bcd_flag)
{
    int32_t ret = 0;
    um_i2c_cfg_t cfg = {
        .addr_type = UM_I2C_ADDR_TYPE_7BIT,
        .mode = UM_I2C_MODE_MASTER,
        .clk = UM_I2C_CLK_100KHZ,
        .timeout_ms = 1000
    };
	// uint32_t bytes_written = 0;
	uint8_t byte;

	unsigned char rtc_command[]={0x00,0x12,0x00,0x11,0x05,0x16,0x08,0x04,0x16};
	if(bcd_flag)
	{
		rtc_command[SEC_ADDR]	= dec2bcd(time[5]);
		rtc_command[MIN_ADDR]	= dec2bcd(time[4]);
		rtc_command[HOUR_ADDR]	= dec2bcd(time[3]);
		rtc_command[DAY_ADDR]	= dec2bcd(time[2]);
		rtc_command[WEEK_ADDR]	= dec2bcd(time[6]);
		rtc_command[MON_ADDR]	= dec2bcd(time[1]);
		rtc_command[YEAR_ADDR]	= dec2bcd(time[0]);		
	}
	else
	{
		rtc_command[SEC_ADDR]	= (time[5]);
		rtc_command[MIN_ADDR]	= (time[4]);
		rtc_command[HOUR_ADDR]	= (time[3]);
		rtc_command[DAY_ADDR]	= (time[2]);
		rtc_command[WEEK_ADDR]	= (time[6]);
		rtc_command[MON_ADDR]	= (time[1]);
		rtc_command[YEAR_ADDR]	= (time[0]);
	}
	#if (DEBUG)
	UM_DEBUG("rtc_command: ");
    for (int i = 0; i < 9; i++) {
        UM_DEBUG("%02X ", rtc_command[i]);
    }
	#endif
	iic_clock();
    // 打开I2C设备
    if (um_i2c_open(I2C_DEV, &cfg) != UM_I2C_OK) {
        UM_DEBUG("I2C open failed!\n");
		iic_unclock();
        return ;
    }
	uint8_t reg_addr = (0x00 % 256);
    // 写数据到从设备
    // if ((ret = um_i2c_write(I2C_DEV, RTC_I2C_DEVICE_ADDR, &reg_addr, 1)) != UM_I2C_OK) {
    //     UM_DEBUG("I2C write failed! ret = %d\n", ret);
    //     um_i2c_close(I2C_DEV);
    //     return ;
    // }
    // if ((ret = um_i2c_write(I2C_DEV, RTC_I2C_DEVICE_ADDR, rtc_command, sizeof(rtc_command))) != UM_I2C_OK) {
    //     UM_DEBUG("I2C write failed! ret = %d\n", ret);
    //     um_i2c_close(I2C_DEV);
    //     return ;
    // }
	uint8_t write_buf[10];
	write_buf[0] = (0x00 % 256);                              // 寄存器地址
	memcpy(&write_buf[1], rtc_command, 9);            // 数据
	if ((ret = um_i2c_write(I2C_DEV, RTC_I2C_DEVICE_ADDR, write_buf, sizeof(write_buf))) != UM_I2C_OK) {
		UM_DEBUG("I2C write failed! ret = %d\n", ret);
		um_i2c_close(I2C_DEV);
		iic_unclock();
		return ;
	}

    reg_addr = (0x02 % 256);
	uint8_t reg_data = rtc_command[SEC_ADDR]&0x7f;
	uint8_t write_data[2]={0,0};
	write_data[0]=reg_addr;
	write_data[1]=reg_data;
	do {
         // 写数据到从设备
        // if ((ret = um_i2c_write(I2C_DEV, RTC_I2C_DEVICE_ADDR, &reg_addr, 1)) != UM_I2C_OK) {
        //     UM_DEBUG("I2C write failed! ret = %d\n", ret);
        //     um_i2c_close(I2C_DEV);
        //     return ;
        // }
        if ((ret = um_i2c_write(I2C_DEV, RTC_I2C_DEVICE_ADDR, write_data, 2)) != UM_I2C_OK) {
            UM_DEBUG("I2C write failed! ret = %d\n", ret);
            um_i2c_close(I2C_DEV);
			iic_unclock();
            return ;
        }
    } while(um_i2c_write_read(I2C_DEV, RTC_I2C_DEVICE_ADDR, &reg_addr, 1, &byte, 1) != UM_I2C_OK);

    um_i2c_close(I2C_DEV);
	iic_unclock();

	return ;
}
uint32_t rtc_get_time_pcf8563(struct tm *time)
{
    int32_t ret = 0;
    um_i2c_cfg_t cfg = {
        .addr_type = UM_I2C_ADDR_TYPE_7BIT,
        .mode = UM_I2C_MODE_MASTER,
        .clk = UM_I2C_CLK_100KHZ,
        .timeout_ms = 1000
    };
	struct tm t1 = {0};
	unsigned char data[12];
	iic_clock();
	// 打开I2C设备
    if (um_i2c_open(I2C_DEV, &cfg) != UM_I2C_OK) {
        UM_DEBUG("I2C open failed!\n");
        return 0;
    }
	uint8_t reg_addr = (0x02 % 256);
    // 写寄存器到从设备
    // if ((ret = um_i2c_write(I2C_DEV, RTC_I2C_DEVICE_ADDR, &reg_addr, 1)) != UM_I2C_OK) {
    //     UM_DEBUG("I2C write failed! ret = %d\n", ret);
    //     um_i2c_close(I2C_DEV);
    //     return 0;
    // }
	// // 读数据从从设备
    // if (um_i2c_read(I2C_DEV, RTC_I2C_DEVICE_ADDR, &data[2], 7) != UM_I2C_OK) {
    //     UM_DEBUG("I2C read failed!\n");
    //     um_i2c_close(I2C_DEV);
    //     return 0;
    // }
	if((ret = um_i2c_write_read(I2C_DEV, RTC_I2C_DEVICE_ADDR,&reg_addr, 1, &data[2], 7)) != UM_I2C_OK)
	{
		UM_DEBUG("I2C read failed!\n");
        um_i2c_close(I2C_DEV);
        return 0;
	}
	#if (DEBUG)
    UM_DEBUG("I2C read success! Data: ");
    for (int i = 2; i < 9; i++) {
        UM_DEBUG("%02X ", data[i]);
    }
	#endif
    // 关闭I2C设备
    um_i2c_close(I2C_DEV);

	iic_unclock();
	
	t1.tm_sec 	= bcd2dec(data[SEC_ADDR] 	& 0x7f);
	t1.tm_min 	= bcd2dec(data[MIN_ADDR]  	& 0x7f);
	t1.tm_hour 	= bcd2dec(data[HOUR_ADDR]  	& 0x3f);
	t1.tm_mday 	= bcd2dec(data[DAY_ADDR]  	& 0x3f);
	t1.tm_wday 	= bcd2dec(data[WEEK_ADDR]  	& 0x07);
	t1.tm_mon 	= bcd2dec(data[MON_ADDR]	& 0x1f) - 1;
	t1.tm_year 	= bcd2dec(data[YEAR_ADDR] 	& 0x3f) + 2000 - 1900;
	t1.tm_isdst = 0;
	#if (DEBUG)
    UM_DEBUG("get_time t1.tm_sec:%d,t1.tm_min:%d,t1.tm_hour:%d,t1.tm_mday:%d,t1.tm_wday:%d,t1.tm_mon:%d,t1.tm_year:%d\n",
	t1.tm_sec,t1.tm_min,t1.tm_hour,t1.tm_mday,t1.tm_wday,t1.tm_mon,t1.tm_year);
	#endif
	uint32_t tt = mktime(&t1)-(8*60*60);
	
	if (time)
	{
		t1.tm_year 	= bcd2dec(data[YEAR_ADDR] & 0x3f) + 2000 - 1900;
		memcpy(time, &t1, sizeof(struct tm));
		if(time->tm_wday == 0)
		{
			time->tm_wday = 7;
		}
	}
	return tt;
}
#endif

struct tm *time_string_to_tm(const char *string,struct tm *time)
{
    if(string == NULL || time == NULL)
    return NULL;
	// 2015/03/24 11:57:30
	memset(time,0,sizeof(struct tm));
	strptime(string, "%Y-%m-%d %H:%M:%S",time);
	return time;
}

time_t  time_string_to_stamp(const char *string)
{
	if(string == NULL)
    return 0;
	struct tm time;
	if(atoi(string) == 0)
	{
		return 0;
	}
	time_string_to_tm(string,&time);

	return (mktime(&time)-(8*60*60));
}

