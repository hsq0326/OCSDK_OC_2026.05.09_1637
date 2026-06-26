/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: soc ue nv structures show in DBK
 */
#ifndef NV_SOC_UE_ETYPES_H
#define NV_SOC_UE_ETYPES_H

#include "stdbool.h"
#include "stdint.h"

#define NUM_SUPPORTED_BANDS_MAX                    18
#define NUM_HP_BANDS_MAX                           12
#define NUM_HP_BAND_LISTS_MAX                      10
#define NUM_SUPPORTED_PRESET_EARFCNS_MAX_INTERNAL  120
#define NUM_SUPPORTED_PRESET_EARFCNS_MAX           40
#define PLMN_ID_LEN                                3
#define MAX_PDCP_DISCARD_PERIOD_IN_MS              10000
#define MIN_PDCP_DISCARD_PERIOD_IN_MS              50

/* Structure to encapsulate the NV_ID_UE_SUPPORTED_BANDS(0x7000) primitive. */
typedef struct {
    uint8_t  len;                            /*!< Number of supported bands */
    uint8_t  list[NUM_SUPPORTED_BANDS_MAX];  /*!< List of 1 to NUM_SUPPORTED_BANDS_MAX band IDs */
} eutra_band_list;

/* Structure to encapsulate the NV_ID_UE_HP_BANDS(0x701F) primitive. */
typedef struct {
    uint8_t  plmn_id[PLMN_ID_LEN];           /*!< Plmn id  of high priority bands */
    uint8_t  len;                            /*!< Number of high priority bands */
    uint8_t  list[NUM_HP_BANDS_MAX];         /*!< List of 1 to NUM_HP_BANDS_MAX band IDs */
} eutra_hp_band_list;

typedef struct {
    uint8_t len;                                              /*!< Number of high priority band list */
    uint8_t reserve[3];                                       /*!< Reserve 3 bytes for alignment */
    eutra_hp_band_list  hp_band_lists[NUM_HP_BAND_LISTS_MAX]; /*!< List of 1 to NUM_HP_BAND_LISTS_MAX band lists */
} eutra_hp_bands;

/* Structure to encapsulate the NV_ID_UE_PRESET_EARFCNS_INTERNAL(0x700e) primitive. */
typedef struct {
    uint32_t  len;
    uint32_t  list[NUM_SUPPORTED_PRESET_EARFCNS_MAX_INTERNAL];
} soc_ue_preset_earfcn_list_internal;

/* Structure to encapsulate the NV_ID_UE_PRESET_EARFCNS(0x700f) primitive. */
typedef struct {
    uint32_t  len;
    uint32_t  list[NUM_SUPPORTED_PRESET_EARFCNS_MAX];
} soc_ue_preset_earfcn_list;

/* Structure to encapsulate the NV_ID_UE_AUTOSTART_CONFIG(0x7001) primitive. */
typedef struct {
    uint8_t          autostart_mode;
    uint8_t          default_plmn[PLMN_ID_LEN];       /*!< if autostart_enabled=true then defines manual PLMN,
                                                 or FF FF FF to use automatic mode */
} nb_iot_ue_nvconfig_autostart_config_t;

/* Structure to encapsulate the NV_ID_UE_PLMN_SEARCH_CONFIG(0x7007) primitive. */
typedef struct {
    /* NAS specific parameters */
    uint16_t         first_full_search_interval;    /*!< Time before first fast complete cell search after
                                                         entering OOS (minutes) */
    uint16_t         full_search_interval_mult;     /*!< Interval multiplier between complete cell searches */
    uint16_t         max_full_search_interval;      /*!< Maximum interval between complete searches in OOS
                                                         (minutes) */
    uint16_t         first_stored_search_interval;  /*!< Time before first stored cell search after entering
                                                         OOS (minutes) */
    uint16_t         stored_search_interval_mult;   /*!< Interval multiplier between stored searches */
    uint16_t         max_stored_search_interval;    /*!< Maximum interval between stored cell searches in OOS
                                                         (minutes) */
    uint16_t         reserved;                      /*!< For four-byte alignment */
    /* RRC specific search parameters */
    uint16_t         band_scan_puncture_rate;       /*!< Number of EARFCNs to search during BAND scan before KNOWN
                                                         carrier is searched again. Value '0' disables puncturing */
    int32_t          earfcn_search_threshold;       /*!< Threshold below which EARFCNs are not searched during
                                                         full BAND scan */
} nb_iot_ue_nvconfig_plmn_search_config_t;

/* Structure to encapsulate the NV_ID_UE_PLMN_SEARCH_CONFIG_OVERRIDE(0x7025) primitive. */
typedef struct {
    uint16_t         first_full_search_interval;    /*!< Time before first fast complete cell search after
                                                         entering OOS (seconds) */
    uint16_t         max_full_search_interval;      /*!< Maximum interval between complete searches in OOS (seconds) */
} nb_iot_ue_nvconfig_plmn_search_config_override_t;

/* NV_ID_UE_RLC_ACK_OPT_CONFIG(0x701E) definitions. */
typedef struct {
    bool      rlc_ack_opt;
    uint8_t   rsv1;
    uint8_t   rsv2;
    uint8_t   rsv3;
    uint32_t  t_reordering_ms;
    uint32_t  t_status_prohibit_ms;
} rlc_ack_opt_config_t;

/* NV_ID_UE_INTERFERENCE_DETECTION_NBRSSI_THRESH(0x701D) definitions. */
#define DEFAULT_INTERFERENCE_DETECTION_NBRSSI_THRESH  (-40)

/* NV_ID_UE_USER_BLACKCELLS(0x7021) definitions. */
#define SOC_UE_USER_BLACKCELLS_MAX_NUM       20

typedef struct {
    uint8_t                    mode;                /*!< Stored mode: 0 => invalid; 1 => earfcn+pci; 2 => CGI */
    uint8_t                    plmn[PLMN_ID_LEN];   /*!< PLMN stored in three-byte format */
    uint32_t                   earfcn_cellid;       /*!< mode 1 => earfcn; mode 2 => cellidentity */
    uint16_t                   pci_tac;             /*!< mode 1 => pci; mode 2 => tac */
    uint16_t                   reserved;
} soc_ue_user_blackcell_item;

typedef struct {
    soc_ue_user_blackcell_item item[SOC_UE_USER_BLACKCELLS_MAX_NUM];
} soc_ue_user_blackcells;

#endif
