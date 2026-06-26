/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: xxx
 * Author:
 * Create:
 */
#ifndef SOC_UE_KEYS_H
#define SOC_UE_KEYS_H

#include "nv_soc_ue_etypes.h"
#include "soc_radio_types.h"
#include "soc_ue_etypes.h"
#include "errcode.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

/**
 * Log Key Set operation error
 *
 * @param key          Key to log
 * @param error_code   Error code to log
 */
void soc_log_get_kv_error(uint16_t key, errcode_t error_code);

/**
 * Log key Get operation error.
 *
 * @param key          Key to log
 * @param error_code   Error code to log
 */
void soc_log_set_kv_error(uint16_t key, errcode_t error_code);

/**
 * set the indication whether it is for radio equipment test.
 */
void nb_iot_ue_set_radio_equipment_test_indication(bool indication);

/**
 * Indicate whether it is for radio equipment test.
 */
bool nb_iot_ue_is_radio_equipment_test_indication(void);

/*************************************
 * NV_ID_UE_SUPPORTED_BANDS Definitions
 ************************************/
/**
 * Get configured RF bands for the UE.
 *
 * @param[out] bands    Buffer to return the configured bands.
 */
void nb_iot_ue_get_configured_bands(eutra_band_list *bands);

/**
 * Set configured RF bands for the UE.
 *
 * @param bands    Configured bands to be set.
 *
 * @return  result of set.
 */
soc_ret nb_iot_ue_set_configured_bands(const eutra_band_list *bands);

/*************************************
 * NV_ID_UE_HP_BANDS Definitions
 ************************************/
/**
 * Get high priority bands for the UE.
 *
 * @param[out] hp_bands    Buffer to return the high priority bands.
 */
void soc_ue_get_hp_bands(eutra_hp_bands *hp_bands);

/**
 * Set high priority bands for the UE.
 *
 * @param hp_bands    high priority bands to be set.
 *
 * @return  result of set.
 */
soc_ret soc_ue_set_hp_bands(eutra_hp_bands *hp_bands);

/*************************************
 * NV_ID_UE_HP_BAND_ONLY Definitions
 ************************************/
/**
 * @brief Set NV_ID_UE_HP_BAND_ONLY key
 *
 * @param enabled  Value to set
 *
 * @return SOC_RET_OK or an error code
 */
soc_ret soc_set_ue_hp_band_only(bool enabled);

/**
 * @brief Get from NV storage a flag (NV_ID_UE_HP_BAND_ONLY key)
 *        indicating whether only search high priority bands.
 *        If key absent return default value.  If Read fails for any other reason, log an error.
 *
 * @return  true if only search high priority bands
 */
bool soc_get_ue_hp_band_only(void);

/*************************************
 * NV_ID_UE_EARFCN_LOCKING_STATUS and NV_ID_UE_EARFCN_LOCKING_STATUS_STORED_IN_NV Definitions
 ************************************/
void soc_get_ue_earfcn_locking_status(soc_earfcn_locking_status *earfcn_locking_status);
soc_ret soc_set_ue_earfcn_locking_status(const soc_earfcn_locking_status *earfcn_locking_status);
bool soc_get_ue_earfcn_locking_status_stored_in_nv(void);
soc_ret soc_set_ue_earfcn_locking_status_stored_in_nv(bool enabled);

/*************************************
 * NV_ID_UE_PRESET_EARFCNS Definitions
 ************************************/
/**
 * Get preset internal (for radio equipment test) prioritised EARFCNs for the UE.
 *
 * @param[out] earfcns    Buffer to return the preset EARFCNs.
 */
void soc_ue_get_preset_earfcns_internal(soc_ue_preset_earfcn_list_internal *earfcns);

/**
 * Get preset prioritised EARFCNs for the UE.
 *
 * @param[out] earfcns    Buffer to return the preset EARFCNs.
 */
void soc_ue_get_preset_earfcns(soc_ue_preset_earfcn_list *earfcns);

/**
 * Get whether optimisation for cell search overseas is enabled.
 */
bool soc_ue_get_overseas_search_opt_enabled(void);

/**
 * @brief Get prohibit_plmn_report_timer length used in overseas searching procedure.
 *
 * @return Seconds value.
 */
uint16_t soc_get_ue_prohibit_plmn_report_timer_length(void);

/*************************************
 * NV_ID_UE_SIB_ATTEMPT_COUNTER Definitions
 ************************************/
#ifdef ST_TEST
#define UE_MAX_NUM_MIB_SIB_READ_ATTEMPTS        1
#define UE_MAX_NUM_MIB_SIB_READ_ATTEMPTS_NCELL  1
#else
#define UE_MAX_NUM_MIB_SIB_READ_ATTEMPTS        5
#define UE_MAX_NUM_MIB_SIB_READ_ATTEMPTS_NCELL  5
#endif

uint8_t soc_get_ue_keys_sib_attempt_counter(void);
uint8_t soc_get_ue_keys_ncell_sib_attempt_counter(void);

/**
 * @brief Get user blackcells from NV storage.
 *        If no key found or in error default returned (default: all entry is INVALID).
 * @param nv_blackcells   User blackcells list read from NV. It is an output value.
 * @return SOC_RET_OK or an error code.
 */
soc_ret soc_get_nv_user_blackcells(soc_ue_user_blackcells *nv_blackcells);

/**
 * @brief Set NV_ID_UE_USER_BLACKCELLS key, add black cells info to NV storage.
 *
 * @param blackcells   Blackcells to add.
 * @param len          The length of the blackcells list.
 * @return SOC_RET_OK or an error code.
 */
soc_ret soc_set_ue_keys_user_blackcells_add_cell(soc_ue_user_blackcell_item *blackcells, uint8_t len);

/**
 * @brief Set NV_ID_UE_USER_BLACKCELLS key, delete cells info in NV storage.
 *
 * @param blackcells   Stored blackcells info list.
 * @param len          The length of the blackcells list.
 * @return SOC_RET_OK or an error code.
 */
soc_ret soc_set_ue_keys_user_blackcells_delete_cell(soc_ue_user_blackcell_item *blackcells, uint8_t len);

/**
 * @brief Set NV_ID_UE_USER_BLACKCELLS key, delete all cell info in NV storage.
 *
 * @return SOC_RET_OK or an error code.
 */
soc_ret soc_set_ue_keys_user_blackcells_delete_all_cell(void);

/**
 * @brief Set NV_ID_UE_SIB_ATTEMPT_COUNTER key
 *
 * @param value   Value to set
 * @return SOC_RET_OK or an error code
 */
soc_ret soc_set_ue_keys_sib_attempt_counter(uint8_t value);

/**
 * @brief Set NV_ID_UE_NCELL_SIB_ATTEMPT_COUNTER key
 *
 * @param value   Value to set
 * @return SOC_RET_OK or an error code
 */
soc_ret soc_set_ue_keys_ncell_sib_attempt_counter(uint8_t value);

/**
 * @brief Set NV_ID_UE_RESELECTION_ENABLED key
 *
 * @param enabled  Value to set
 *
 * @return SOC_RET_OK or an error code
 */
soc_ret soc_set_ue_reselection_enabled(bool enabled);

/**
 * @brief Get from NV storage a flag (NV_ID_UE_RESELECTION_ENABLED key)
 *        indicating whether cell reselection is enabled.
 *        If key absent return default value.  If Read fails for any other reason, log an error.
 *
 * @return  true if cell reselection is enabled otherwise false
 */
bool soc_get_ue_reselection_enabled(void);

/**
 * @brief Set NV_ID_UE_CONNECTED_MEAS_ENABLED key
 *
 * @param enabled  Value to set
 *
 * @return SOC_RET_OK or an error code
 */
soc_ret soc_set_ue_connected_meas_enabled(bool enabled);

/**
 * @brief Get from NV storage a flag (NV_ID_UE_CONNECTED_MEAS_ENABLED key)
 *        indicating whether connected measurement (and thus handovers led to) is enabled.
 *        If key absent return default value.  If Read fails for any other reason, log an error.
 *
 * @return  true if connected measurement is enabled otherwise false
 */
bool soc_get_ue_connected_meas_enabled(void);

/**
 * @brief Set NV_ID_UE_DISABLE_PDCP_DISCARD key
 *
 * @param disable_discard  Value to set
 *
 * @return SOC_RET_OK or an error code
 */
soc_ret soc_set_ue_disable_pdcp_discard(uint16_t disable_discard);

/**
 * @brief Get from NV storage a flag (NV_ID_UE_DISABLE_PDCP_DISCARD key)
 *        indicating whether pdcp discard is disabled.
 *        If key absent return default value.  If Read fails for any other reason, log an error.
 *
 * @return  true if pdcp discard is disabled otherwise false
 */
uint16_t soc_get_ue_disable_pdcp_discard(void);

/**
 * @brief Set NV_ID_UE_PDCP_DISCARD_PERIOD key
 *
 * @param pdcp_discard_period  Value to set
 *
 * @return SOC_RET_OK or an error code
 */
soc_ret soc_set_ue_pdcp_discard_period(uint16_t pdcp_discard_period);

/**
 * @brief Get customized pdcp discard period from NV storage (NV_ID_UE_PDCP_DISCARD_PERIOD key)
 *        If key absent or read fails for any other reason return 0.
 *
 * @return  Customized pdcp discard period in ms
 */
uint16_t soc_get_ue_pdcp_discard_period(void);

/**
 * @brief Set NV_ID_UE_HEAD_COMPRESS_SUPPORTED key
 *
 * @param supported  Value to set
 *
 * @return SOC_RET_OK or an error code
 */
soc_ret soc_set_ue_head_compress_supported(uint16_t supported);

/**
 * @brief Get from NV storage a flag (NV_ID_UE_HEAD_COMPRESS_SUPPORTED key)
 *        indicating whether head compress is supported.
 *        If key absent return default value.  If Read fails for any other reason, log an error.
 *
 * @return  true if head compress supported otherwise false
 */
uint16_t soc_get_ue_head_compress_supported(void);

/**
 * @brief Set NV_ID_UE_SEMI_PERSISTENT_SCHEDULING_SUPPORTED key
 *
 * @param supported  Value to set
 *
 * @return SOC_RET_OK or an error code
 */
soc_ret soc_set_ue_semi_persistent_scheduling_supported(uint16_t supported);

/**
 * @brief Get from NV storage a flag (NV_ID_UE_SEMI_PERSISTENT_SCHEDULING_SUPPORTED key)
 *        indicating whether semi-persistent scheduling is supported.
 *        If key absent return default value.  If Read fails for any other reason, log an error.
 *
 * @return  true if sps supported otherwise false
 */
uint16_t soc_get_ue_semi_persistent_scheduling_supported(void);

#define MAX_RLC_T_REORDERING                       1600
#define MAC_RLC_T_STATUS_PROHIBIT                  2400

/**
 * @brief Get customized t_reordering_ms and t_status_prohibit_ms from NV storage(NV_ID_UE_RLC_ACK_OPT_CONFIG key)
 */
void soc_get_ue_rlc_timer_opt(rlc_ack_opt_config_t *rlc_opt_config);

/*************************************
 * NV_ID_UE_AUTOSTART_CONFIG Definitions
 ************************************/
#define AUTOCONNECT_CLOSE               0
#define AUTOCONNECT_APP                 1
#define AUTOCONNECT_NDIS                2
extern void nb_iot_get_ue_autostart(nb_iot_ue_nvconfig_autostart_config_t *auto_start);
uint16_t nb_iot_get_ue_autostart_mode(void);

/*
 * NV_ID_UE_REG_MONITOR_TIMER_LEN defines
 */
#define UE_REG_MONITOR_TIMER_LEN_DEFAULT_H    24
#define UE_REG_MONITOR_TIMER_LEN_MAX_H        320
#define UE_REG_MONITOR_TIMER_LEN_DISABLED_H   0

/*************************************
 * UE_KEYS_NVCONFIG_PLMN_SEARCH_CONFIG Definitions
 ************************************/
/* first_full_search_interval (minutes) */
#define UE_PLMN_FIRST_FULL_SEARCH_INTERVAL  1
/* full_search_interval_mult (0-99 = increases by 0.0 to 9.9 in steps of 0.1) */
#define UE_PLMN_FULL_SEARCH_INTERVAL_MULT   10  /* increases by x1, i.e. doubles, each time */
/* max_full_search_interval (minutes) */
#define UE_PLMN_MAX_FULL_SEARCH_INTERVAL    1440

#ifdef UE_TYPE_NB_IOT
/* num_full_fast_searches */
#define UE_PLMN_NUM_FULL_FAST_SEARCHES      2
#endif

/* stored_search_intervals - set to 0 */
#define UE_PLMN_FIRST_STORED_SEARCH_INTERVAL 0
#define UE_PLMN_STORED_SEARCH_INTERVAL_MULT  0
#define UE_PLMN_MAX_STORED_SEARCH_INTERVAL   0

/* Re-search the known carriers every n carriers during BAND scan. */
#define UE_PLMN_BAND_SCAN_PUNCTURING_RATE    5

/* Control scope of full band searches. */
#define UE_PLMN_EARFCN_SEARCH_THRESHOLD      0       /* Perform a COMPLETE band scan, regardless of reported score */

/**
 * Set UE auto-connect config to NV storage.
 * if no success logging error message
 *
 * @param   Auto start enabled or not
 * @return  result of set
 */
soc_ret nb_iot_set_ue_autostart(uint16_t enabled);

/* Set sync time period from NV storage.
 *
 * @param sync time period value
 * @return result of set
 */
soc_ret nb_iot_set_ue_sync_time_period(uint16_t synch_time_period);

/**
 * Get sync time period from NV storage.
 * If no key found or in error default returned.
 *
 * @return sync time period value
 */
uint16_t nb_iot_get_ue_sync_time_period(void);


#define UE_IPV6_GET_PREFIX_TIME_DEFAULT_VALUE 65535
/**
 * Set IPV6 get prefix time to NV storage.
 * if no success logging error message
 *
 * @param   Pointer to key storage
 * @return  result of set
 */
soc_ret nb_iot_set_ue_ipv6_get_prefix_time(uint16_t ipv6_get_prefix_time);

/**
 * Get IPV6 get prefix time values from NV storage.
 * If no key found or in error default returned.
 * On error Log message emitted.
 *
 * @param   Pointer to key storage
 * @return  Nothing
 */
uint16_t nb_iot_get_ue_ipv6_get_prefix_time(void);

/**
 * @brief Get from NV storage a flag indicating whether the UE will report t3324 or t3412_ext
 *        changed
 *
 * @return true if reporting is enabled otherwise false
 */
uint16_t nb_iot_get_t3324_t3412_ext_value_report_enabled(void);

/**
* @brief Write into NV storage a flag indicating whether the UE will report t3324 or t3412_ext
*          changed
*
* @param   Value to write into NV Key
* @return SOC_RET_OK if operation successful, otherwise the cause of the failure.
*/
soc_ret nb_iot_set_t3324_t3412_ext_value_report_enabled(uint16_t value);

/**
 * @brief Get maximum allowed network registration time in hours
 *
 * @return registration monitor timer length (24-320h). 0 indicates timer disabled.
 */
uint16_t nb_iot_get_reg_monitor_timer_len(void);
void nb_iot_get_ue_plmn_search_config(nb_iot_ue_nvconfig_plmn_search_config_t *search_config);
#define UE_CONFIG_PLMN_SEARCH_OVERRIDE_MAX_LEN    60
void nb_iot_get_ue_plmn_search_config_override(nb_iot_ue_nvconfig_plmn_search_config_override_t *search_config);

/*************************************
 * NV_ID_UE_DATA_INACTIVITY_TIMEOUT Definitions
 ************************************/
/* Maximum of legal ASN.1 value to ensure networks don't get confused. */
#define UE_CONFIG_DEFAULT_DATA_INACTIVITY_TIMER_VALUE  180
uint8_t soc_get_ue_data_inactivity_timeout(void);

/**
 * Get the NBRSSI threshold in dBm above which a suspicious interference is detected.
 */
int16_t soc_get_ue_interference_detection_nbrssi_thresh(void);

bool nb_iot_ue_is_r15_or_higher(void);
bool nb_iot_ue_is_r14_or_higher(void);

soc_ret at_set_ctzr_mode_to_nv(uint8_t ctzr_mode);
soc_ret at_get_ctzr_mode_from_nv(uint8_t *ctzr_mode);
soc_ret at_set_ctzu_mode_to_nv(uint8_t ctzu_mode);
soc_ret at_get_ctzu_mode_from_nv(uint8_t *ctzu_mode);

typedef enum {
    DRX_PARAMETER_NONE = 0, /* DRX value not specified and use cell specific DRX value */
    DRX_PARAMETER_32   = 32,
    DRX_PARAMETER_64   = 64,
    DRX_PARAMETER_128  = 128,
    DRX_PARAMETER_256  = 256,
    DRX_PARAMETER_512  = 512,
    DRX_PARAMETER_1024 = 1024,
} user_drx_parameter;

#ifdef UE_TYPE_NB_IOT
typedef enum {
    S1_DRX_PARAMETER_NONE = 0, /* DRX value not specified and use cell specific DRX value */
    S1_DRX_PARAMETER_32   = 32,
    S1_DRX_PARAMETER_64   = 64,
    S1_DRX_PARAMETER_128  = 128,
    S1_DRX_PARAMETER_256  = 256,
    S1_DRX_PARAMETER_512  = 512,
    S1_DRX_PARAMETER_1024 = 1024
} nbiot_nb_s1_drx_parameter;

bool nb_iot_ue_is_r16_or_higher(void);
nb_iot_nb_category_t nb_iot_get_ue_nb_category(void);
bool nb_iot_ue_config_is_rai_supported(void);
uint16_t nb_iot_get_head_compress_config(void);
uint16_t nb_iot_read_nb_s1_drx_parameter(void)
void nb_iot_ue_config_get_edt_config(bool *cp_edt_enabled, bool *up_edt_enabled);
void nb_iot_get_uplane_config(nb_iot_ue_nvconfig_uplane_config_t *uplane_config);
soc_ret nb_iot_set_uplane_opt(const nb_iot_ue_nvconfig_uplane_config_t *uplane_config);
void nb_iot_get_l2_pdu_count_and_bytes_without_poll(
    nb_iot_l2_pdu_count_and_bytes_without_poll_t *l2_pdu_count_and_bytes_without_poll);
void nb_iot_get_l2_buffer_discard_limit(uint16_t *l2_buffer_discard_limit);
#else
void soc_get_l2_buffer_discard_limit(uint32_t *l2_buffer_discard_limit);
#endif

soc_ret nb_iot_get_cable_loss_data(uint8_t *data, uint16_t length);
soc_ret nb_iot_set_cable_loss_data(const uint8_t *data, uint16_t length);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif