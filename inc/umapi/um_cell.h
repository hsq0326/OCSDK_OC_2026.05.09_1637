/**
 * @file um_cell.h
 * @brief 扫频、查询小区信息头文件
 * @details 提供扫频、查询小区、邻区等功能的API接口
 * @version 1.0
 * @date 2025-07-07
 * @author unionman IOT
 *
 * @note 当前版本特性：
 *
 * @copyright Copyright (c) 2025
 */

#ifndef __UM_CELL_H__
#define __UM_CELL_H__

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "um_errno.h"

#ifdef __cplusplus
#define EXTERN extern "C"
extern "C"
{
#else
#define EXTERN extern
#endif

/**
 * @defgroup UM_CELL_DB_DBM_CONVERT DBM单位转换常量定义
 * @{
 */
#define UM_CELL_DB_DBM_CONVERT 10

/**
 * @defgroup UE_MAX_NUM_INTER_FREQ 最大异频邻区数量定义
 * @{
 */
#define UE_MAX_NUM_INTER_FREQ   8

/**
 * @defgroup UM_PLMN_SEARCH_STATUS_E 扫频状态定义
 * @{
 */
typedef enum{
    UM_PLMN_SEARCH_IDLE = 0,
    UM_PLMN_SEARCH_SATRT,
    UM_PLMN_SEARCH_IN_SEARCH,
}UM_PLMN_SEARCH_STATUS_E;

/**
 * @defgroup 小区SIB5信息结构体定义
 * @{
 */
typedef struct {
    uint32_t earfcn;
    uint8_t thresh_x_low;
    uint8_t thresh_x_high;
    uint8_t cell_resel_priority;
} ue_scell_sib5_info;

/**
 * @defgroup 小区SIB5信息数组结构体定义
 * @{
 */
typedef struct {
    uint8_t inter_num;
    ue_scell_sib5_info inter_freq_info[UE_MAX_NUM_INTER_FREQ];
} ue_scell_sib5_info_list;

/**
 * @defgroup 小区信息结构体定义
 * @{
 */
typedef struct{
    uint16_t mcc;
    uint16_t mnc;
    uint32_t tac;
    uint32_t cell_id;
    uint16_t pci;
    int16_t rsrp;
    int16_t rsrq;
    int16_t rssi;
    int16_t snr;
    int16_t srxlev;
    uint32_t earfcn;
    bool is_tdd;
/*以下内容并非所有小区都有*/
    uint16_t freq_band_ind;
    uint8_t ul_bandwidth;
    uint8_t dl_bandwidth;
    uint8_t thresh_x_low;
    uint8_t thresh_x_high;
    uint8_t  cell_resel_priority;
    uint8_t  s_non_intra_search;
    uint8_t thresh_serving_low;
    uint8_t s_intra_search;
    ue_scell_sib5_info_list sib5;
}um_radio_cell_info_t;

/**
 * @brief 获取服务小区信息
 * @details 获取服务小区信息
 *
 * @param[out] 返回服务小区信息
 *
 *
 */
EXTERN int um_get_server_cell_info(um_radio_cell_info_t *info);

/**
 * @brief 获取邻区小区信息
 * @details 获取邻区小区信息
 *
 * @param[in] 输入服务小区信息
 * @param[out] 返回邻区小区信息
 * @param[in] 最大扫描邻区数量
 * @param[out] 实际扫描邻区的数量
 * @note 最大扫描邻区数量限制20以内
 *
 *
 */
EXTERN int um_get_neighbour_cell_info(um_radio_cell_info_t sc_info, 
            um_radio_cell_info_t *nc_info,uint8_t max_nc_num, uint8_t *search_num);

 /**
 * @brief 小区信息部分信息单位换算成实际值
 * @details 服务小区信息单位转换
 *
 * @param[in] 转换前小区信息
 * @param[out] 转换后小区信息
 *
 *
 */
EXTERN int um_cell_info_unit_converter(um_radio_cell_info_t before, um_radio_cell_info_t *after);

/**
 * @brief 小区信息部分信息单位换算成正整数
 * @details 服务小区信息单位转换
 *
 * @param[in] 转换前小区信息
 * @param[out] 转换后小区信息
 *
 *
 */
EXTERN int um_positive_int_cell_info_unit_converter(um_radio_cell_info_t before, um_radio_cell_info_t *after);

/**
 * @brief 背景搜
 * @details 背景搜
 *
 * @param[in] 背景搜持续时间
 *
 */
EXTERN void um_bg_search_exec(uint32_t timeout_ms);

#undef EXTERN
#ifdef __cplusplus
}
#endif

#endif /* __UM_CELL_H__ */

/**
 * @}
 */

