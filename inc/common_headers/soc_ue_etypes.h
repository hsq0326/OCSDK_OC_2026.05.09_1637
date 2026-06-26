/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2023-2023. All rights reserved.
 * Description:
 * Author:
 * Create:
 */
#ifndef SOC_UE_ETYPES_H
#define SOC_UE_ETYPES_H
#include "soc_types.h"
#include "soc_utils.h"
#include "eutra_time.h"
#include "lte_timer.h"
#ifdef UE_TYPE_NB_IOT
#define RLC_BUFFER_LIMIT_LOW_TO_DISCARD    18000
#define RLC_BUFFER_LIMIT_HIGH_TO_DISCARD   40000
#define RLC_BUFFER_LIMIT_DEFAULT_TO_DISCARD 22000
#else
#define RLC_BUFFER_LIMIT_LOW_TO_DISCARD    50000
#define RLC_BUFFER_LIMIT_HIGH_TO_DISCARD   80000
#define RLC_BUFFER_LIMIT_DEFAULT_TO_DISCARD 60000
#define RLC_BUFFER_LIMIT_LOW_TO_DISCARD_LOW    22000
#define RLC_BUFFER_LIMIT_HIGH_TO_DISCARD_LOW   34500
#define RLC_BUFFER_LIMIT_DEFAULT_TO_DISCARD_LOW 25600
#endif

/*************************************
 * UE_KEYID_CONFIGURED_CATEGORY Definitions
 ************************************/
typedef enum  {
    NB_IOT_CAT_NB1 = 1,
    NB_IOT_CAT_NB2 = 2
} nb_iot_nb_category_t;

/*************************************
 * UE_KEYID_L2_PDU_COUNT_AND_BYTES_WITHOUT_POLL Definitions
 ************************************/
/*
 * RLC UL PDU count and bytes without poll are monitored. If any of these limits are reached
 * RLC would set the poll bit in the UL PDU. This is to facilitate achieving UL TPUT data rates.
 * By exposing them as CAT1 keys they can now be tuned as per system configuration and requirements.
 */
typedef struct {
    uint8_t pdu_count;    /**< UL PDU count without poll. */
    uint16_t pdu_bytes;   /**< UL PDU bytes without poll. */
} nb_iot_l2_pdu_count_and_bytes_without_poll_t;

#ifndef BUILD_WITH_ARMV9
#ifdef UE_TYPE_NB_IOT
/* As per 36.306 V13.7.0 Table 4.1C-3, RLC buffering limit for both UL/DL is 4000 bytes. */
#define RLC_BUFFERING_LIMIT_CAT_NB1 4000
/* As per 36.306 V14.4.0 Table 4.1C-3, RLC buffering limit for both UL/DL is 8000 bytes.
 * To increasing peak rate, we increase buffer limit to 16K */
#define RLC_BUFFERING_LIMIT_CAT_NB2 16000
/* RLC UL PDU bytes with out poll for NB1 and NB2. */
#define RLC_UL_POLL_BYTES_WITH_OUT_POLL_NB1 RLC_BUFFERING_LIMIT_CAT_NB1
#define RLC_UL_POLL_BYTES_WITH_OUT_POLL_NB2 RLC_BUFFERING_LIMIT_CAT_NB2
/* RLC UL PDU count with out poll. */
#define RLC_UL_PDU_NUM_TRIGGER_POLL_NB 60
#define RLC_UL_PDU_NUM_TRIGGER_POLL RLC_UL_PDU_NUM_TRIGGER_POLL_NB

#else

/* As per 36.306 V14.12.0 Table 4.1-3, LTE Cat1 RLC buffering limit for both UL/DL is 150000 bytes. */
#define RLC_BUFFERING_LIMIT_LTE_CAT1 150000
/* RLC UL PDU bytes with out poll for LTE Cat1. */
#define RLC_UL_POLL_BYTES_WITH_OUT_POLL_LTE_CAT1 RLC_BUFFERING_LIMIT_LTE_CAT1
/* RLC UL PDU count with out poll for LTE Cat1. */
#define RLC_UL_PDU_NUM_TRIGGER_POLL_LTE 60
#define RLC_UL_PDU_NUM_TRIGGER_POLL RLC_UL_PDU_NUM_TRIGGER_POLL_LTE
#endif

#else
/* As per 36.306 V13.7.0 Table 4.1C-3, RLC buffering limit for both UL/DL is 4000 bytes. */
#define RLC_BUFFERING_LIMIT_CAT_NB1 4000
/* As per 36.306 V14.4.0 Table 4.1C-3, RLC buffering limit for both UL/DL is 8000 bytes.
 * To increasing peak rate, we increase buffer limit to 16K */
#define RLC_BUFFERING_LIMIT_CAT_NB2 16000
/* RLC UL PDU bytes with out poll for NB1 and NB2. */
#define RLC_UL_POLL_BYTES_WITH_OUT_POLL_NB1 RLC_BUFFERING_LIMIT_CAT_NB1
#define RLC_UL_POLL_BYTES_WITH_OUT_POLL_NB2 RLC_BUFFERING_LIMIT_CAT_NB2
/* RLC UL PDU count with out poll. */
#define RLC_UL_PDU_NUM_TRIGGER_POLL_NB 60
#define RLC_UL_PDU_NUM_TRIGGER_POLL RLC_UL_PDU_NUM_TRIGGER_POLL_NB

/* As per 36.306 V14.12.0 Table 4.1-3, LTE Cat1 RLC buffering limit for both UL/DL is 150000 bytes. */
#define RLC_BUFFERING_LIMIT_LTE_CAT1 150000
/* RLC UL PDU bytes with out poll for LTE Cat1. */
#define RLC_UL_POLL_BYTES_WITH_OUT_POLL_LTE_CAT1 RLC_BUFFERING_LIMIT_LTE_CAT1
/* RLC UL PDU count with out poll for LTE Cat1. */
#define RLC_UL_PDU_NUM_TRIGGER_POLL_LTE 60
#define RLC_UL_PDU_NUM_TRIGGER_POLL RLC_UL_PDU_NUM_TRIGGER_POLL_LTE
#endif

typedef struct {
    bool                user_plane_enabled;      /*!< true - support of S1-U mode enabled */
    bool                user_plane_opt_enabled;  /*!< true - support of user plane CIoT optimisations enabled */
    bool                multiple_drb_enabled;    /*!< true - support of multiple DRB enabled */
    bool                user_plane_preferred;    /*!< if user_plane_enabled=true then indicates user plane
                                                         preferred over control plane */
} nb_iot_ue_nvconfig_uplane_config_t;
#endif