/*
 * Copyright (c) CompanyNameMagicTag 2023-2025. All rights reserved.
 * Description: rrc nv structures show in DBK
 */
#ifndef NV_RRC_ETYPES_H
#define NV_RRC_ETYPES_H

#include "stdint.h"

/* NV_ID_RRC_CONN_EST_FAIL_TEMP_QOFFSET_PARAMS(0x7202) definitions. */
#define RRC_CONN_EST_FAIL_OFFSET_DEFAULT_VALUE           255
#define RRC_CONN_EST_FAIL_COUNT_DEFAULT_VALUE            2
#define RRC_CONN_EST_FAIL_OFFSET_VALIDITY_DEFAULT_VALUE  30

/* NV_ID_RRC_PCELL/NCELL_ESIB_FAILURE_BARRING_TIME(0x7207 0x7208) definitions(time unit: second). */
#define ESIB_FAILURE_BARRING_DEFAULT_TIME                5
#define ESIB_FAILURE_BARRING_MAX_TIME                    300
#define ESIB_FAILURE_BARRING_MIN_TIME_NCELL              1

/* NV_ID_RRC_Q_RX_LEV_MIN_OFFSET(0x720B) default value. */
#define Q_RX_LEV_MIN_OFFSET_DEFAULT                      0
#define Q_RX_LEV_MIN_OFFSET_MIN                          (-127)

typedef struct {
    /* These are the parameters to use when the cell is not configured with txFailParams-r12. */
    uint8_t   conn_est_fail_offset;           /*!< in dBm */
    uint8_t   conn_est_fail_count;
    uint16_t  conn_est_fail_offset_validity;  /*!< in seconds */
} rrc_conn_est_fail_temp_qoffset_params;

/* NV_ID_RRC_RESELECTION_RSRQ_HYST(0x7205) definitions. */
#define RRC_RESELECTION_RSRQ_HYST_DISABLED               (-128)

/* NV_ID_RRC_CONN_REJ_REATTEMPT(0x720C) definitions. */
#define RRC_CONN_REJ_REATTEMPTS_DEFAULT                  5
#define RRC_CONN_REJ_REATTEMPTS_MAX                      10

/* NV_ID_RRC_HIGH_SCORE_EARFCNS_SEARCH_NUM(0x720D) definitions. */
#define RRC_PRESET_EARFCNS_SEARCH_NUM_DEFAULT_VALUE      6

/* NV_ID_RRC_SINR_BASED_RESEL_PARAMS(0x720F) definitions. */
#define RRC_SINR_RESEL_PARAM_RSRP_FALLBACK_THRESH        (-120)
#define RRC_SINR_RESEL_PARAM_SINR_FALLBACK_THRESH        (-4)
#define RRC_SINR_RESEL_PARAM_MEAS_START_THRESH           3
#define RRC_SINR_RESEL_PARAM_SINR_HYST                   3
#define RRC_SINR_RESEL_PARAM_T_RESEL                     3
#define RRC_SINR_RESEL_PARAM_STABLE_SINR_NO_RESEL        15
#define RRC_SINR_RESEL_PARAM_RSRP_TRADEOFF_ALLOWED       15

typedef struct {
    int16_t  rsrp_fallback_thresh;
    int8_t   sinr_fallback_thresh;  /*!< If PCell RSRP < #rsrp_fallback_thresh and PCell SINR >= #sinr_fallback_thresh
                                         reselection criteria fall back to legacy rules prioritising RSRP, in dBm/dB. */
    int8_t   meas_start_thresh;     /*!< SINR Threshold bellow which neighbouring cell measurements should be
                                         started, in dB. */
    uint8_t  sinr_hyst;             /*!< Hysteresis by which NCell SINR should be greater than that of PCell's
                                         before reselection is allowed, in dB. */
    uint8_t  t_resel;               /*!< Period of time during which SINR-based reselection criteria should be
                                         fulfilled before reselection is triggered, in seconds. */
    int8_t   stable_sinr_no_resel;  /*!< SINR threshold above which PCell is considered "stable" thus SINR-based
                                         reselection should not be triggered, in dB. */
    int8_t   rsrp_tradeoff_allowed; /*!< Allowed RSRP tradeoff "X" when triggering SINR-based reselection in the
                                         sense that PCell RSRP - target Cell RSRP should be less than "X", in dBm. */
    uint32_t reserved;
} rrc_nv_sinr_based_resel_params;

/* NV_ID_RRC_NCELL_MEAS_HYST(0x7210) definitions. */
typedef struct {
    uint8_t  intra_ncell_hyst_db;
    uint8_t  inter_ncell_hyst_db;
    uint16_t reserve;
} rrc_ncell_meas_hyst;

#endif
