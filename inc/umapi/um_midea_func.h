#ifndef __AT_CMD_MIDEA_H__
#define __AT_CMD_MIDEA_H__

#include "nv_common.h"
/*
* @brief 注册midea AT命令表
* @param[in] void
* @return void
*/
void at_cmd_midea_table_register(void);

/*
* @brief 获取midea license
* @param[in] license  license缓冲区
* @param[in] license_len license长度
* @return 0 success, -1 error
*/
int um_midea_license_get(unsigned char* license, int license_len);

/*
* @brief 获取midea factory flag, 0: not factory, 1: factory
* @param[in] void
* @return 0 success, -1 error
*/
int get_mideafac_flag(void);

/*
* @brief 获取midea lbscfg
* @param[out] lbs_cfg
* @return 0 success, -1 error
*/
int um_midea_lbscfg_info_get(MIDEA_LBS_CFG_S* lbs_cfg);

int um_midea_lbsnum_info_get(MIDEA_LBS_NUM_S* lbs_num);

int um_midea_lbsnum_info_set(MIDEA_LBS_NUM_S* info);
#endif
