/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_PUBLIC_NAS_ERR_CODE_H
#define HI2131_L3_NAS_PUBLIC_NAS_ERR_CODE_H

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

/*****************************************************************************
  1 其他头文件包含
*****************************************************************************/


/*****************************************************************************
  2 宏定义
*****************************************************************************/
#define     NAS_ERR_CODE_BASE       0x20000000UL
#define     NAS_ERR_CODE_MAX        0xFFFFFFFFUL

#define NAS_INTRA_MSG_PENDING_ERROR        0xFFFFFFFF

/*****************************************************************************
  3 枚举定义
*****************************************************************************/

enum ERR_CODE {
    // 以下枚举为返回实际意义的值
    NAS_SUCC                =   0x0,
    NAS_FSM_ERROR,                          // 状态机处理出错
    NAS_FSM_DISCARD,                        // 未处理完，继续进入下一阶段处理
    NAS_FSM_CACHED_LOW,                     // 进入低优先级缓存队列
    NAS_FSM_CACHED_HIGH,                    // 进入高优先级缓存队列

    // 错误码定义，从NAS_ERR_CODE_BASE开始
    NAS_ERR_NULL_PTR        =   NAS_ERR_CODE_BASE,
    NAS_ERR_INVALID_PARA    =   (NAS_ERR_CODE_BASE + 0x1),
    NAS_ERR_MALLOC_FAIL     =   (NAS_ERR_CODE_BASE + 0x2),
    NAS_ERR_INNER_MALLOC_FAIL = (NAS_ERR_CODE_BASE + 0x3),
    NAS_ERR_LEN_OVERFLOW    =   (NAS_ERR_CODE_BASE + 0x4),
    NAS_ERR_LEN_ZERO        =   (NAS_ERR_CODE_BASE + 0x5),
    NAS_ERR_UNKONW_MSG      =   (NAS_ERR_CODE_BASE + 0x6),

    // 错误码定义，ESM模块错误---------0x200000100
    NAS_ESM_ERR_BASE        =   (NAS_ERR_CODE_BASE + 0x100),
    NAS_ERR_INVALID_INDEX   =   (NAS_ESM_ERR_BASE + 0x1),
    NAS_ERR_INVALID_ENUM    =   (NAS_ESM_ERR_BASE + 0x2),
    NAS_ERR_ILL_CID         =   (NAS_ESM_ERR_BASE + 0x3),
    NAS_ERR_ILL_EBI         =   (NAS_ESM_ERR_BASE + 0x4),
    NAS_ERR_ILL_PTI         =   (NAS_ESM_ERR_BASE + 0x5),
    NAS_ERR_QUREY_EBI_FAIL  =   (NAS_ESM_ERR_BASE + 0x6),
    NAS_ERR_APN_SYNTACTICAL_ERROR   =   (NAS_ESM_ERR_BASE + 0x7),

    // 错误码定义，EMM模块错误---------0x200000200
    NAS_EMM_ERR_BASE        =   (NAS_ERR_CODE_BASE + 0x200),
    NAS_EMM_ERR_SECU_UNPROT_FAIL = (NAS_EMM_ERR_BASE + 0x1),
    NAS_EMM_ERR_SECU_UNPROT_SMC  = (NAS_EMM_ERR_BASE + 0x2),

    // 错误码定义，USIM模块---------0x200000300
    NAS_USIM_ERR_BASE       =   (NAS_ERR_CODE_BASE + 0x300),
    NAS_ERR_USIM_INVALID    =   (NAS_USIM_ERR_BASE + 0x1),
    NAS_ERR_USIM_AUTH_FAIL  =   (NAS_USIM_ERR_BASE + 0x2),
    NAS_ERR_USIM_FILEID_FAIL        =   (NAS_USIM_ERR_BASE + 0x3),
    NAS_ERR_USIM_READ_HARD_IMSI_ERR,
    NAS_ERR_USIM_READ_SOFT_IMSI_ERR,

    NAS_FAIL                =   (NAS_ERR_CODE_BASE + 0xFFFF)
};

/*****************************************************************************
  4 全局变量声明
*****************************************************************************/

/*****************************************************************************
  5 消息头定义
*****************************************************************************/

/*****************************************************************************
  6 消息定义
*****************************************************************************/

/*****************************************************************************
  7 STRUCT定义
*****************************************************************************/

/*****************************************************************************
  8 UNION定义
*****************************************************************************/

/*****************************************************************************
  9 OTHERS定义
*****************************************************************************/

/*****************************************************************************
  10 函数声明
*****************************************************************************/

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif

