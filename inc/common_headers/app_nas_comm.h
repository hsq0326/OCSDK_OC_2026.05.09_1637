/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */

#ifndef HI2131_L3_NAS_APP_NAS_COMM_H
#define HI2131_L3_NAS_APP_NAS_COMM_H

/*****************************************************************************
  1 Include Headfile
*****************************************************************************/

#include "nas_messages.h"
#include "stack_message.h"

/*****************************************************************************
  2 Macro
*****************************************************************************/

#define NAS_MM_MAX_TA_NUM                      16           /* TA 列表最大个数 */
#define NAS_MM_MAX_UEID_BUF_SIZE               10           /* UNIT: BYTE  */
#define UE_NET_CAPABILITY_LEN                  7
#define NAS_EMM_INVALID_T3324_T3412_EXT_VALUE  0xFFFF
#define NAS_MM_MAX_TMSI_LEN                    (4)
/*****************************************************************************
  3 Massage Declare
*****************************************************************************/


/*****************************************************************************
  4 Enum
**************************************************************************/

typedef enum {
    NAS_EU1_UPDATED              = 0,
    NAS_EU2_NOT_UPDATED          = 1,
    NAS_EU3_ROAMING_NOT_ALLOWED  = 2
} eps_update_status;

/*****************************************************************************
  5 STRUCT
*****************************************************************************/


/*****************************************************************************
 结构名    : mm_ta_stru
 结构说明  : TA信息数据结构
*****************************************************************************/
typedef struct {
    osal_plmn_id                 plmn_id;
    tracking_area_code           tac;
} mm_ta_stru;

/*==============================================================================
结构名称    : mm_guti_head_stru
结构说明    : 24.301 9.9.3.10  EPS mobile identity
              两个成员的结构如下:
              ----------------------------------------------------------
              (BIT8)|(BIT7)|(BIT6)|(BIT5)|(BIT4)|(BIT3)|(BIT2)|(BIT1)
              ----------------------------------------------------------
                  Length of EPS mobile identity contents, UNIT is byte
              ----------------------------------------------------------
                  1     1      1      1  | OorE |  Type of identity
              ----------------------------------------------------------
==============================================================================*/
typedef struct {
    uint8_t                           lenth;
    uint8_t                           oe_toi;
    uint8_t                           auc_rsv[2];
} mm_guti_head_stru;

/*****************************************************************************
结构名称    :mm_mme_groupid_stru
使用说明    :NAS_MM_MME_GROUPID_STRU的相关参数
协议描述的 各DIGIT与字节/位的关系如下:
    ----------------------------------------------------------------------------------
    (BIT8)|(BIT7)|(BIT6)|(BIT5)|(BIT4)|(BIT3)|(BIT2)|(BIT1)
    ----------------------------------------------------------------------------------
                               GroupId
    ----------------------------------------------------------------------------------
                              GroupIdCnt
    ----------------------------------------------------------------------------------
*****************************************************************************/
typedef struct {
    uint8_t                           group_id;
    uint8_t                           group_id_cnt;
} mm_mme_groupid_stru;

typedef struct {
    uint8_t                           lac;
    uint8_t                           lac_cnt;
} mm_lai_stru;
/*****************************************************************************
结构名称    :mm_mme_code_stru
使用说明    :NAS_MM_MME_CODE_STRU的相关参数
*****************************************************************************/
typedef struct {
    uint8_t                           mme_code;
} mm_mme_code_stru;

/*****************************************************************************
结构名称    :emm_mtmsi_stru
使用说明    :NAS_MM_MTMSI_STRU的相关参数
协议描述的 各DIGIT与字节/位的关系如下:
    ----------------------------------------------------------------------------------
    (BIT8)|(BIT7)|(BIT6)|(BIT5)|(BIT4)|(BIT3)|(BIT2)|(BIT1)
    ----------------------------------------------------------------------------------
                               MTmsi
    ----------------------------------------------------------------------------------
    ......
    ----------------------------------------------------------------------------------
                             MTmsiCnt3
    ----------------------------------------------------------------------------------
*****************************************************************************/
typedef struct {
    uint8_t                           mtmsi;
    uint8_t                           mtmsi_cnt1;
    uint8_t                           mtmsi_cnt2;
    uint8_t                           mtmsi_cnt3;
} emm_mtmsi_stru;

/*****************************************************************************
结构名称    :emm_guti_stru
使用说明    :NAS_MM_GUTI_STRU的相关参数
*****************************************************************************/
typedef struct {
    mm_guti_head_stru          guti_head;
    osal_plmn_id               plmn_id;
    mm_mme_groupid_stru        mme_group_id;
    mm_mme_code_stru           mme_code;
    emm_mtmsi_stru             mtmsi;
} emm_guti_stru;

/*****************************************************************************
结构名称    :emm_lai_stru
使用说明    :Location area identification IE may be included to assign a new location area
            identification to a UE during a combined attach
*****************************************************************************/
typedef struct {
    osal_plmn_id               plmn_id;
    mm_lai_stru                mm_lai;
} emm_lai_stru;

/*****************************************************************************
结构名称    :emm_ms_id_stru
使用说明    :MS identity IE may be included to assign or unassign a new TMSI to a UE during a combined attach.
*****************************************************************************/
typedef struct {
    uint8_t                  lenth;
    uint8_t                  odd_even;
    uint8_t                  type_of_id;
    uint8_t                  tmsi[NAS_MM_MAX_TMSI_LEN];
} emm_ms_id_stru;

/*****************************************************************************
结构名称    :emm_ue_net_capability_t
使用说明    :24.301-950 9.9.3.34
    --------------------------------------------------------------
    (BIT8)|(BIT7)|(BIT6)|(BIT5)|(BIT4)|(BIT3)|(BIT2)|(BIT1)
    --------------------------------------------------------------
        Length of UE network capability contents, UNIT is byte      octet 0
    --------------------------------------------------------------
        EEA0 |EEA 1|EEA2 |EEA3 |EEA4 |EEA5 |EEA6 |EEA7              octet 1
    --------------------------------------------------------------
        EIA0 |EIA1 |EIA2 |EIA3 |EIA4 |EIA5 |EIA6 |EIA7              octet 2
    --------------------------------------------------------------
        UEA0 |UEA1 |UEA2 |UEA3 |UEA4 |UEA5 |UEA6 |UEA7              octet 3
    --------------------------------------------------------------
        UCS2 |UIA1 |UIA2 |UIA3 |UIA4 |UIA5 |UIA6 |UIA7              octet 4
    --------------------------------------------------------------
        0    |0    |0    |0    |LPP  |LCS  |1xSR |NF                octet 5
        spare|spare|spare|spar |     |     |VCC  |
    --------------------------------------------------------------
         spare                                                      octet6-13
    --------------------------------------------------------------
*****************************************************************************/
typedef struct {
    uint8_t                           ue_net_cap[UE_NET_CAPABILITY_LEN];
} emm_ue_net_capability_t;

typedef struct {
    bool                user_plane_enabled;      /*!< true - support of S1-U mode enabled */
    bool                user_plane_opt_enabled;  /*!< true - support of user plane CIoT optimisations enabled */
    bool                user_plane_preferred;    /*!< if user_plane_enabled=true then indicates user plane
                                                         preferred over control plane */
    bool                multi_drb_enabled;
} uplane_config_t;

/* NB-IoT Security Config */
typedef struct {
    /* Encryption Algo */
    bool    eea0_is_supported;
    bool    eea1_is_supported;
    bool    eea2_is_supported;
    bool    eea3_is_supported;

    /* Integrity Algo */
    bool    eia0_is_supported;
    bool    eia1_is_supported;
    bool    eia2_is_supported;
    bool    eia3_is_supported;
} ue_secu_capability_t;

typedef struct {
    bool     psm_enabled;        /*!< true - support PSM */
    uint8_t       t3324_value;        /*!< GPRS timer 2, ref 24.008 (also known as PSM delay timer) */
    uint8_t       t3412_ext_value;    /*!< GPRS timer 3, ref 24.008 (also known as TAU periodic timer) */
} ue_psm_config_t;

typedef struct {
    bool     psm_enabled;           /*!< true - network config T3324 */
    bool     t3412_ext_configured;  /*!< true - network config T412ext */
    uint8_t       t3324_value;           /*!< raw value as received in T3324 IE */
    uint8_t       t3412_ext_value;       /*!< raw value as received in T3412ext IE */
} nw_psm_config_t;

typedef struct {
    bool     ue_cp_edt_enabled;
    bool     ue_up_edt_enabled;
    bool     nw_cp_edt_supported;
    bool     nw_up_edt_supported;
} edt_config_t;

typedef struct {
    bool     ue_supported;
    bool     plmn_supported;
} reg_without_pdn_config_t;

typedef nas_kv_edrx_ptw_config_t ue_edrx_config_t;

/* These bools come directly from EPS network feature support information element from Attach/TAU accept message.
 * Do NOT add other network features/capabilities here! */
typedef struct {
    bool    ims_vops;
    bool    emc_bs;
    bool    cplane_ciot_opt;
    bool    emm_reg_without_pdn;
    bool    extended_service_req_ps;
    bool    enhanced_coverage_restricted;
    bool    epco_support;
    bool    hcomp_cplane_ciot_opt;
    bool    s1u_data;
    bool    uplane_ciot_opt;
} eps_nw_features_t;

/*****************************************************************************
  6 UNION
*****************************************************************************/


/*****************************************************************************
  7 Extern Global Variable
*****************************************************************************/


/*****************************************************************************
  8 Fuction Extern
*****************************************************************************/


/*****************************************************************************
  9 OTHERS
*****************************************************************************/

#endif /* end of app_nas_comm.h */
