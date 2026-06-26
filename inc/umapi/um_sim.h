/*
 * @FilePath     : um_sim.h
 * @Description  : 
 * @Author       : Unionman
 * @Date         : 2025-04-07
 * @copyright    : copyright © 2025 by Unionman. All rights reserved.
 */

#ifndef __UM_SIM_H__
#define __UM_SIM_H__

#include <stdint.h>
#include <stdbool.h>
#include "um_errno.h"

/****************************************************************************
 * Included Files
 ****************************************************************************/
 
/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
 
#define UM_IMSI_LEN       16 /*!< IMSI存储长度 */
#define UM_ICCID_LEN      21

/****************************************************************************
 * Public Types
 ****************************************************************************/

/**
 * @defgroup SIM_FUNCTIONS SIM函数接口
 * @{
 */

typedef enum {
    UM_SIM_READY=0,
    UM_SIM_REMOVE=1,
    UM_SIM_INSERTED,
    UM_SIM_NULL  //开机后SIM卡槽未初始化完成
}sim_status_e;

typedef void (*sim_status_callback)(sim_status_e status);

/****************************************************************************
 * Public Data
 ****************************************************************************/


/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

#ifdef __cplusplus
#define EXTERN extern "C"
extern "C"
{
#else
#define EXTERN extern
#endif


/**
 * @brief 获取设备IMSI
 * 
 * @param [out] imsi 存储IMSI，长度16字节，申请内存后传入
 * @param [in]  imsi_len 存储IMSI空间大小
 * @return  
 *   = 0  - 成功 \n
 *   < 0  - 失败, 返回值为错误码.
 *  
 * @details More details
 * 
 */
int32_t um_sim_get_imsi(char* imsi, uint16_t imsi_len);

/**
 * @brief 获取设备ICCID
 * 
 * @param [out] iccid 存储ICCID，长度21字节，申请内存后传入
 *  @param [in]  iccid_len 存储ICCID空间大小
 * @return  
 *   = 0  - 成功 \n
 *   < 0  - 失败, 返回值为错误码.
 *  
 * @details More details
 * 
 */
int32_t um_sim_get_iccid(char* iccid, uint16_t iccid_len);

/**
 * @brief 注册SIM卡状态变化回调
 * @details 注册回调函数以接收SIM卡状态变化通知
 *
 * @param[in] cb 回调函数指针，可以为NULL表示取消注册
 *
 * @note 只能注册一个回调函数，新的注册会覆盖旧的
 * @note 传入NULL可以取消回调注册
 *
 */

int32_t um_sim_set_change_cb(sim_status_callback cb);

/**
 * @brief 获取SIM卡状态
 * @details 获取SIM卡的状态
 *
 * @return SIM卡状态，参见 @ref sim_status_e
 *
 */
int32_t um_sim_get_status(sim_status_e *status);

/** @} */

#undef EXTERN
#ifdef __cplusplus
}
#endif


#endif /* __UM_SIM_H__ */

