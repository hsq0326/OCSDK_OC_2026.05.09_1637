/************************************************************************************************
 * Copyright (C), 2020-2025, UNIONMAN Tech. Co., Ltd. 
 ************************************************************************************************
 * File Name  : um_cell_demo.c
 * Abstract   : 
 * Version    : 1.0.0
 * Author     : UM
 * Date       : 2025-09-17
 * Modifies   : [2025-09-17]新增[Author:UM]
************************************************************************************************/
#include <stdio.h>
#include "um_cell.h"
#include "um_log.h"
#include "um_sys.h"
#include "um_ril.h"
#include "um_os.h"
#include "soc_mem.h"

#define MAX_NBCELL_NUM 20
void um_cell_demo(void)
{
    int ret = 0;
    uint8_t serach_num = 0;
    um_cereg_state_t cereg;
    um_radio_cell_info_t sc_info = {0};
    um_radio_cell_info_t cal_int_info = {0};
    um_radio_cell_info_t cal_uint_info = {0};
    um_radio_cell_info_t *nb_info = NULL;

    while(1) {
        // 获取驻网状态
        ret = um_ril_get_cereg_state(&cereg);
        if(ret != UM_ERR_OK) {
            UM_LOG_DEBUG("um_ril_get_cereg_state failed, ret: %d\n", ret);
            osDelay(1000);
            continue;
        }

        // 判断是否已驻网(本地网络或漫游网络)
        if(cereg.state == UM_RIL_CEREG_REGISTERED_HOME || 
           cereg.state == UM_RIL_CEREG_REGISTERED_ROAMING) {
            UM_LOG_DEBUG("device is registered\n");
            break;
        } else {
            UM_LOG_DEBUG("device is not registered, state: %d\n", cereg.state);
        }

        // 延时1秒后继续检测
        osDelay(1000);
    }
    nb_info = (um_radio_cell_info_t *)uapi_zalloc(sizeof(um_radio_cell_info_t) * MAX_NBCELL_NUM);
    if(nb_info == NULL)
        return;

    um_get_server_cell_info(&sc_info);
    UM_LOG_DEBUG("sc_info %d, %d\n", sc_info.mnc,sc_info.mcc);

    um_cell_info_unit_converter(sc_info, &cal_int_info);
    UM_LOG_DEBUG("cal_int_info %d, %d, %d, %d, %d\n", cal_int_info.rsrp, cal_int_info.rsrq, cal_int_info.rssi,\
                   cal_int_info.snr, cal_int_info.srxlev);

    um_positive_int_cell_info_unit_converter(sc_info, &cal_uint_info);
    UM_LOG_DEBUG("cal_uint_info %d, %d, %d, %d, %d\n", cal_uint_info.rsrp, cal_uint_info.rsrq, cal_uint_info.rssi,\
                   cal_uint_info.snr, cal_uint_info.srxlev);

    ret = um_get_neighbour_cell_info(sc_info, nb_info,  MAX_NBCELL_NUM, &serach_num);
    UM_LOG_DEBUG("serach_num = %d ret = %d\n", serach_num, ret);
    
    while(serach_num)
    {
        UM_LOG_DEBUG("nb_info %d, %d", nb_info[serach_num].mnc,nb_info[serach_num].mcc);
        serach_num--;
    }
    uapi_free(nb_info);
}


