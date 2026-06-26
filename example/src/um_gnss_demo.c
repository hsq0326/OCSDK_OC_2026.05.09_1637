/************************************************************************************************
 * Copyright (C), 2020-2025, UNIONMAN Tech. Co., Ltd. 
 ************************************************************************************************
 * File Name  : demo_gnss.c
 * Abstract   : GNSS接口操作示例
 * Version    : 1.0.0
 * Author     : UM
 * Date       : 2021-09-15
 * Modifies   : [2021-09-15]新增[Author:UM]
************************************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "um_sys.h"
#include "um_gnss.h"
#include "um_os.h"

#define sleep(X)        osDelay ((X)*1000)

#define PRINT_BUF_SIZE 65

#define gnss_debug(fmt,args...) do {um_uart_printf(fmt, ##args); um_uart_printf("\r\n");}while(0)

static char print_buf[PRINT_BUF_SIZE];
static void print_string(char* string)
{
    if (!string) return;
    int32_t len = strlen((char*)string);
    int32_t printed = 0;

    while (printed != len) {
        if ((len - printed) > (PRINT_BUF_SIZE - 1)) {
            memcpy(print_buf, string + printed, (PRINT_BUF_SIZE - 1));
            printed += (PRINT_BUF_SIZE - 1);
            print_buf[PRINT_BUF_SIZE - 1] = '\0';
        } else {
            memset(print_buf, 0, PRINT_BUF_SIZE);
            sprintf(print_buf, "%s", string + printed);
            printed = len;
        }
        um_uart_printf("%s", print_buf);
    }
}

static void wait_gnss_init_done(void)
{
    gnss_debug("[wait_gnss_init_done]");
    while(GNSS_RET_OK != um_gnss_init_state())
    {
        sleep(1);
    }
    sleep(1);
    return;
}

static UM_GNSS_RTC_E print_nmea_data(UM_NMEA_MSG_INFO_E target)
{
    char *nmea_data = NULL;
    int data_len = 0;
    UM_GNSS_RTC_E ret = GNSS_RET_OK;

    ret = um_gnss_get_msg_by_type(target, &nmea_data, &data_len);
    if (ret != GNSS_RET_OK) {
        gnss_debug("ret code %d @line %d", ret, __LINE__);
        return ret;
    }
    gnss_debug("[um_gnss_get_msg_by_type] recv data Len : %d", data_len);
    print_string(nmea_data);

    if (nmea_data) {
        free(nmea_data);
        nmea_data = NULL;
        data_len = 0;
    }
    return GNSS_RET_OK;
}


void um_gnss_demo(void)
{
    sleep(3);
    gnss_debug("[%s] === start ===", __FUNCTION__);
    UM_GNSS_RTC_E ret = GNSS_RET_OK;
    UM_GNSS_ONOFF_E gnss_switch = GNSS_OFF;
    UM_NMEA_LOCATION_S loc;
    int i = 0, loct_state = 0, gnss_type = 0;
    char locationBuf[256] = {0};

    gnss_switch = um_gnss_get_onoff();
    if (gnss_switch == GNSS_OFF)
    {
        um_gnss_set_onoff(GNSS_ON);
    }
    wait_gnss_init_done();

    ret = um_gnss_sat_type_set(8);  // 设置北斗卫星系统
    if (ret != GNSS_RET_OK)
    {
        gnss_debug("ret code %d @line %d", ret, __LINE__);
        goto end;
    }

    gnss_type = um_gnss_sat_type_get();
    gnss_debug("[um_gnss_sat_type_set]set Loc type:%d",gnss_type);
    wait_gnss_init_done();

    for(i = 0; i < 60; i++)
    {
        ret = um_gnss_get_positioning(&loct_state);
        if (ret != GNSS_RET_OK || loct_state == 0)
        {
            gnss_debug("[%02d/60] loct_state : %d, wait 1s try again!", (i + 1), loct_state);
            sleep(1);
            continue;
        }
        gnss_debug("[um_gnss_get_positioning] get loct_state : %d", loct_state);
        break;
    }

    for(i = 0; i < 10; i++)
    {
        ret = um_gnss_get_location(&loc);
        if (ret != GNSS_RET_OK) {
            gnss_debug("[%d/10] ret : %d, wait 2s try again!", (i + 1), ret);
        } else {
            snprintf(locationBuf, sizeof(locationBuf) - 1, "[%02d/10] utc : %s, lat : %.4f, lon : %.4f, HDOP : %.1f, Altitude : %.1f, Fix : %d, COG : %.2f, Spkm : %.1f, Spkn : %.1f, date : %s, Nsat : %d", (i + 1), \
                     loc.utc, loc.lat, loc.lon, loc.HDOP, loc.Altitude, loc.Fix, loc.COG, loc.Spkm, loc.Spkn, loc.date, loc.Nsat);
            print_string(locationBuf);
        }
        sleep(2);
    }

    ret = print_nmea_data(UM_NMEA_MSG_GGA);
    if (ret != GNSS_RET_OK)
    {
        gnss_debug("[print_nmea_data] ret code %d @line %d", ret, __LINE__);
        goto end;
    }

    ret = print_nmea_data(UM_NMEA_MSG_FULL);
    if (ret != GNSS_RET_OK)
    {
        gnss_debug("[print_nmea_data] ret code %d @line %d", ret, __LINE__);
        goto end;
    }
end:
    um_gnss_set_onoff(GNSS_OFF);
    gnss_debug("[%s] === end ===", __FUNCTION__);
}

