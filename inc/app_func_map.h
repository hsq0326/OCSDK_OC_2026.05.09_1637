#ifndef __APP_FUNC_MAP_H__
#define __APP_FUNC_MAP_H__
#include <stdint.h>
#include <stdbool.h>
#include "um_mqtt.h"
#include "um_http.h"
#include "um_upgrade.h"
#include "um_uart.h"
#include "um_gpio.h"
#include "um_ssl.h"
#include "um_rtc.h"
#include "um_pwm.h"
#ifdef CFG_FILE_API_ENABLE
#include "um_file.h"
#endif
#include "um_sim.h"
#include "um_sms.h"
#include "um_i2c.h"
#include "um_spi.h"
#ifdef CFG_UM_RI_ENABLE
#include "um_ri.h"
#endif
#ifdef CFG_WIFI_SCAN_ENABLE
#include "um_wifiscan.h"
#endif
#include "um_usb.h"
#ifdef CFG_UM_LBS_ENABLE
#include "um_lbs.h"
#endif
#include "um_ntp.h"
#include "um_wdt.h"
// #include "um_socket.h"
#include "um_cell.h"
#include "um_ping.h"
#include "um_sys.h"
#ifdef CFG_UM_VIRTUAL_CMD_ENABLE
#include "um_virtual_cmd.h"
#endif
#include "um_audio.h"
#include "um_adc.h"
#include "um_ril.h"

#ifdef SUPPORT_TTS
#include "um_tts.h"
#endif
typedef void (*um_log_printf_ptr)(uint8_t log_level, const char *fmt, ...);
typedef void (*um_log_level_set_ptr)(um_log_level_e log_level);
typedef int  (*um_log_level_get_ptr)(void);

typedef void (*um_uart_printf_ptr)(const char *fmt, ...);
typedef void (*um_usb_printf_ptr)(const char *fmt, ...);
typedef int32_t (*um_sys_get_imei_ptr)(char *imei, uint16_t len);
typedef int32_t (*um_sys_get_sn_ptr)(char *sn, uint16_t len);
typedef int32_t (*um_sys_get_cgmm_ptr)(char *cgmm, uint16_t len);
typedef int32_t (*um_sys_get_cgmi_ptr)(char *cgmi, uint16_t len);
typedef int32_t (*um_sys_get_sdk_ver_ptr)(char *ver_buff, uint16_t len);
typedef int32_t (*um_sys_reboot_ptr)(void);
typedef int32_t (*um_get_rfconfig_ptr)(const char** version_string);
typedef void (*um_assert_ptr)(bool cond);
typedef uint32_t (*um_sys_get_timer_count_ptr)(void);
typedef void (*um_sys_set_timesync_callbcak_ptr)(timesync_cb cb);
#ifdef CFG_JHL_OC_ENABLE
typedef int32_t (*um_sys_get_hardware_ver_ptr)(char *ver_buff, uint16_t len);
typedef int32_t (*um_sys_get_boot_ver_ptr)(char *ver_buff, uint16_t len);
typedef int32_t (*um_sys_get_kernel_ver_ptr)(char *ver_buff, uint16_t len);
typedef int32_t (*um_sys_get_system_ver_ptr)(char *ver_buff, uint16_t len);
typedef int32_t (*um_sys_get_dev_ver_ptr)(char *ver_buff, uint16_t len);
typedef int32_t (*um_sys_get_app_ver_ptr)(char *ver_buff, uint16_t len);
typedef int32_t (*um_sys_get_param_ver_ptr)(char *ver_buff, uint16_t len);
#endif

// MQTT
typedef int (*um_mqtt_open_ptr)(mqtt_report_fn fn, void* user_data, int ssl_enable);
typedef int (*um_mqtt_connect_ptr)(int handle, mqtt_option_t* opt);
typedef int (*um_mqtt_publish_ptr)(int handle, const char* topic, const char* payload, int payload_len, char publish_flags);
typedef int (*um_mqtt_subscribe_ptr)(int handle, const char* topic[], const char qos[], int count);
typedef int (*um_mqtt_unsubscribe_ptr)(int handle, const char* topic[], int  count);
typedef int (*um_mqtt_disconnect_ptr)(int handle);
typedef int (*um_mqtt_close_ptr)(int handle);
typedef int (*um_mqtt_get_state_ptr)(int handle, int *state);

// HTTP
typedef um_httpclient_ret_code_e (*um_httpclient_create_ptr)(um_httpclient_event_callback_func callback, http_id_t *client_id);
typedef um_httpclient_ret_code_e (*um_httpclient_connect_ptr)(http_id_t client_id, const char *url);
typedef um_httpclient_ret_code_e (*um_httpclient_delete_ptr)(http_id_t client_id);
typedef um_httpclient_ret_code_e (*um_httpclient_terminate_ptr)(http_id_t client_id);
typedef um_httpclient_ret_code_e (*um_httpclient_config_set_ptr)(http_id_t client_id, const um_httpclient_cfg_t *cfg);
typedef um_httpclient_ret_code_e (*um_httpclient_custom_header_set_ptr)(http_id_t client_id, uint8_t *header, uint16_t header_len);
typedef um_httpclient_ret_code_e (*um_httpclient_custom_header_free_ptr)(http_id_t client_id);
typedef char* (*um_httpclient_custom_header_get_ptr)(http_id_t client_id, int32_t *h_len);
typedef um_httpclient_ret_code_e (*um_httpclient_specific_header_set_ptr)(http_id_t client_id, uint8_t *header, uint16_t header_len, bool input_finished);
typedef char* (*um_httpclient_specific_header_get_ptr)(http_id_t client_id, int32_t *s_len);
typedef um_httpclient_ret_code_e (*um_httpclient_specific_header_free_ptr)(http_id_t client_id);
typedef uint8_t* (*um_httpclient_uri_encode_ptr)(const uint8_t *src, const uint32_t len);
typedef um_httpclient_ret_code_e (*um_httpclient_request_start_ptr)(http_id_t client_id, um_httpclient_request_type_e method, const uint8_t *path);
typedef um_httpclient_ret_code_e (*um_httpclient_request_content_send_ptr)(http_id_t client_id, const uint8_t *content, uint32_t content_len, bool input_finished);
typedef char* (*um_httpclient_request_content_get_ptr)(http_id_t client_id);
typedef um_httpclient_ret_code_e (*um_httpclient_request_content_free_ptr)(http_id_t client_id);
typedef int32_t (*um_httpclient_get_response_code_ptr)(http_id_t client_id);
typedef uint32_t (*um_httpclient_parse_header_ptr)(const uint8_t *header, uint32_t header_len, const uint8_t *key, uint8_t **value);
typedef um_http_status_e (*um_httpclient_get_status_ptr)(http_id_t client_id);
typedef um_httpclient_ret_code_e (*um_httpclient_url_parse_ptr)(const char *input, char **host_out, char **path_out,  int *port_out, bool *is_ssl_out, bool *is_ipv6_out);
typedef um_httpclient_ret_code_e (*um_httpclient_conn_timeout_set_ptr)(http_id_t client_id, int32_t timeout);
typedef um_httpclient_ret_code_e (*um_httpclient_rsp_timeout_set_ptr)(http_id_t client_id, int32_t timeout);
typedef um_httpclient_ret_code_e (*um_httpclient_ssl_set_ptr)(http_id_t client_id, bool ssl_enable, int32_t ssl_id);
typedef um_httpclient_ret_code_e (*um_httpclient_cid_set_ptr)(http_id_t client_id, uint8_t cid);

// UPGRADE
typedef int32_t (*um_upgrade_file_open_ptr)(um_upgrade_operation_done_cb_t cb);
typedef int32_t (*um_upgrade_file_write_ptr)(const uint8_t *data, uint16_t len, um_upgrade_operation_done_cb_t cb);
typedef int32_t (*um_upgrade_start_ptr)(void);
#if defined(CFG_FTP_FOTA_ENABLE) || defined(CFG_HTTP_FOTA_ENABLE)
typedef int32_t (*um_fota_upgrade_ptr)(char* url);
#endif

// UART
typedef int32_t (*um_uart_open_ptr)(um_uart_dev_e dev, um_uart_cfg_t *cfg);
typedef int32_t (*um_uart_register_event_ptr)(um_uart_dev_e dev, um_uart_event_cb_t cb);
typedef int32_t (*um_uart_close_ptr)(um_uart_dev_e dev);
typedef int32_t (*um_uart_write_ptr)(um_uart_dev_e dev, const void *data, int32_t len, int32_t timeout);
typedef int32_t (*um_uart_read_ptr)(um_uart_dev_e dev, void* data, int32_t len, int32_t timeout);
typedef int32_t (*um_uart_get_cfg_ptr)(um_uart_dev_e dev, um_uart_cfg_t *cfg);
typedef int32_t (*um_uart_get_rxrb_data_len_ptr)(um_uart_dev_e dev);
typedef int32_t (*um_uart_clean_ptr)(um_uart_dev_e dev);
typedef int32_t (*um_uart_is_sending_ptr)(um_uart_dev_e dev);
typedef int32_t (*um_set_log_uart_baud_ptr)(uint32_t baud);

// GPIO
typedef int32_t (*um_gpio_init_ptr)(um_gpio_num_e num, const um_gpio_cfg_t *cfg);
typedef int32_t (*um_gpio_set_level_ptr)(um_gpio_num_e num, um_gpio_level_e level);
typedef int32_t (*um_gpio_get_level_ptr)(um_gpio_num_e num, um_gpio_level_e *level);
typedef int32_t (*um_gpio_set_pull_ptr)(um_gpio_num_e num, um_gpio_pull_e type);
typedef int32_t (*um_gpio_get_pull_ptr)(um_gpio_num_e num, um_gpio_pull_e *type);
typedef int32_t (*um_gpio_set_direction_ptr)(um_gpio_num_e num, um_gpio_direction_e dir);
typedef int32_t (*um_gpio_get_direction_ptr)(um_gpio_num_e num, um_gpio_direction_e *dir);
typedef int32_t (*um_gpio_register_isr_ptr)(um_gpio_num_e num, um_gpio_interrupt_e intr_mode, gpio_event_t event);
typedef int32_t (*um_gpio_enable_isr_ptr)(um_gpio_num_e num);
typedef int32_t (*um_gpio_disable_isr_ptr)(um_gpio_num_e num);
typedef int32_t (*um_gpio_clear_isr_ptr)(um_gpio_num_e num);
typedef int32_t (*um_gpio_unregister_isr_func_ptr)(um_gpio_num_e num);
typedef int32_t (*um_gpio_ioctl_ptr)(um_gpio_num_e num, int32_t cmd, void *arg);
typedef int32_t (*um_gpio_ie_set_ptr)(um_gpio_num_e num, um_gpio_ie_t ie);

#ifdef CFG_FILE_API_ENABLE
// FILE
typedef int32_t (*um_fs_open_ptr)(const char *file_name ,int32_t flag);
typedef int32_t (*um_fs_read_ptr)(int32_t fd,  void* buf, uint32_t size);
typedef int32_t (*um_fs_write_ptr)(int32_t fd, const void * buf, uint32_t size);
typedef int32_t (*um_fs_close_ptr)(int32_t fd);
typedef int32_t (*um_fs_seek_ptr)(int32_t fd, int32_t offset, int32_t whence);
typedef int32_t (*um_fs_delete_ptr)(const char* file_name);
typedef int32_t (*um_fs_rename_ptr)(const char* src, const char* dest);
typedef int32_t (*um_fs_filesize_ptr)(const char * file_name);
typedef int32_t (*um_fs_exist_ptr)(const char* file_name);
typedef int32_t (*um_fs_traverse_dir_ptr)(const char *base_path, fs_event_callback_t callback, void* user_data);
typedef int32_t (*um_fs_traverse_dir_only_stats_ptr)(const char *base_path, int *file_count, long long *total_size);
typedef int32_t (*um_fs_traverse_dir_with_filename_ptr)(const char *base_path, fs_event_callback_t callback, void *user_data);
typedef int32_t (*um_fs_truncate_ptr)(const char* filename, uint32_t target_size, int32_t src_fd, int mode);
typedef int32_t (*um_fs_move_ptr)(const char *old_path, const char *new_path);
typedef uint64_t (*um_fs_spaceinfo_ptr)(uint64_t* freesize);
typedef uint64_t (*um_fs_get_system_size_ptr)(void);
typedef int32_t (*um_fs_open_asynch_ptr)(const char *file_name, int32_t flag, app_lfs_completed_callback callback);
typedef int32_t (*um_fs_write_asynch_ptr)(int32_t fd, const void * buf, uint32_t size, app_lfs_completed_callback callback);
typedef void (*um_configure_set_net_disc_ptr)(bool net_disc);
#endif
// SIM (extended)
typedef int32_t (*um_sim_get_imsi_ptr)(char* imsi, uint16_t imsi_len);
typedef int32_t (*um_sim_get_iccid_ptr)(char* iccid, uint16_t iccid_len);
typedef int32_t (*um_sim_set_change_cb_ptr)(sim_status_callback cb);
typedef int32_t (*um_sim_get_status_ptr)(sim_status_e *status);

// SMS
#ifdef CFG_UM_SMS_ENABLE
typedef char* (*um_sms_bytes_to_hex_string_ptr)(const uint8_t *byte_array, int byte_len);
typedef void (*um_sms_register_notify_ptr)(sms_notify notify);
typedef int32_t (*um_sms_get_sca_num_ptr)(char *sca_num);
typedef int32_t (*um_sms_set_sca_num_ptr)(char *sca_num);
typedef int32_t (*um_sms_encode_ptr)(char* num, char* msg, uint8_t* pdu, int32_t pdu_len);
typedef int32_t (*um_sms_direct_send_ptr)(uint8_t* pdu, int32_t pdu_len);
typedef int32_t (*um_sms_set_support_sms_ptr)(uint16_t support_sms);
typedef uint16_t (*um_sms_get_support_sms_ptr)(void);
#endif
// PWM
typedef int (*um_pwm_set_cfg_ptr)(um_pwm_num_e channel, um_pwm_cfg_t pwm_cfg);
typedef int (*um_pwm_get_cfg_ptr)(um_pwm_num_e channel, um_pwm_cfg_t* pwm_cfg);
typedef int (*um_pwm_init_ptr)(um_pwm_num_e channel);
typedef int (*um_pwm_start_ptr)(um_pwm_num_e channel, uint32_t cycles);
typedef int (*um_pwm_stop_ptr)(um_pwm_num_e channel);
typedef int (*um_pwm_deinit_ptr)(um_pwm_num_e channel);
#ifdef CFG_SSL_ENABLE
// SSL
typedef void (*tls_config_init_register_ptr)(tls_config_init_func func);
typedef void (*tls_config_get_func_register_ptr)(tls_config_get_func_t func);
typedef errcode_t (*bind_cert_names_to_id_ptr)(const ssl_id_cert_t *cert);
typedef int (*get_cert_struct_by_ssl_id_ptr)(uint8_t ssl_id, ssl_id_cert_t *out_cert);
typedef int (*um_get_cert_by_id_ptr)(int id, char** ca, char** client, char** key);
typedef void (*um_ssl_config_register_ptr)(void);
typedef void (*clean_tls_config_ptr)(UM_TLS_CONFIG_S* config);
typedef UM_TLS_CONFIG_S* (*um_ssl_get_config_by_id_ptr)(uint8_t id);
#endif
// RTC
typedef int32_t (*um_rtc_set_current_time_ptr)(uint64_t second);
typedef uint64_t (*um_rtc_get_current_time_ptr)(void);
typedef int32_t (*um_rtc_set_timezone_ptr)(int32_t timezone);
typedef int32_t (*um_rtc_get_timezone_ptr)(void);
typedef int32_t (*um_rtc_timer_create_ptr)(um_rtc_handle *handle, uint8_t time_type, uint32_t time_out, um_rtc_alarm_cb callback, uint8_t flag);
typedef int32_t (*um_rtc_timer_reset_ptr)(um_rtc_handle handle, uint8_t time_type, uint32_t time_out, um_rtc_alarm_cb cb);
typedef int32_t (*um_rtc_timer_stop_ptr)(um_rtc_handle handle);
typedef int32_t (*um_rtc_timer_delete_ptr)(um_rtc_handle handle);
typedef uint64_t (*um_rtc_get_time_ptr)(void);
typedef uint64_t (*um_rtc_get_time_us_ptr)(void);
typedef uint64_t (*um_rtc_get_time_ms_ptr)(void);
typedef uint32_t (*um_rtc_get_time_s_ptr)(void);
typedef uint64_t (*um_rtc_convert_time_to_ticks_ptr)(uint64_t time_period_in_us);
typedef uint64_t (*um_rtc_ms_convert_to_rtc_ptr)(uint32_t rtc_ms);

// NV
typedef int32_t (*um_nv_read_ptr)(uint16_t key, uint16_t kvalue_max_length, uint16_t *kvalue_length, uint8_t *kvalue);
typedef int32_t (*um_nv_write_ptr)(uint16_t key, const uint8_t *kvalue, uint16_t kvalue_length);
typedef int32_t (*um_nv_delete_key_ptr)(uint16_t key);

// I2C
typedef int32_t (*um_i2c_open_ptr)(um_i2c_dev_e dev, const um_i2c_cfg_t *cfg);
typedef int32_t (*um_i2c_close_ptr)(um_i2c_dev_e dev);
typedef int32_t (*um_i2c_write_ptr)(um_i2c_dev_e dev, uint16_t slave_addr, const void *data, uint32_t len);
typedef int32_t (*um_i2c_read_ptr)(um_i2c_dev_e dev, uint16_t slave_addr, void *data, uint32_t len);
typedef int32_t (*um_i2c_write_read_ptr)(um_i2c_dev_e dev, uint16_t slave_addr, const void *write_data, uint32_t write_len, void *read_data, uint32_t read_len);

// ADC
typedef int32_t (*um_adc_init_ptr)(void);
typedef int32_t (*um_adc_deinit_ptr)(void);
typedef int32_t (*um_adc_read_ptr)(um_adc_dev_e dev, uint32_t *voltage);
typedef int32_t (*um_adc_vbat_read_ptr)(uint32_t *voltage);

// AUDIO
typedef int (*um_pwm_audio_init_ptr)(void);
typedef int (*um_pwm_audio_deinit_ptr)(void);
typedef int (*um_pwm_audio_pcm_play_ptr)(uint8_t* data, uint32_t len);
typedef int (*um_pwm_audio_stop_ptr)(void);
// SPI
typedef int32_t (*um_spi_open_ptr)(um_spi_dev_e dev, const um_spi_cfg_t *cfg);
typedef int32_t (*um_spi_close_ptr)(um_spi_dev_e dev);
typedef int32_t (*um_spi_write_ptr)(um_spi_dev_e dev, const void *data, uint32_t len);
typedef int32_t (*um_spi_read_ptr)(um_spi_dev_e dev, void *data, uint32_t len);
typedef int32_t (*um_spi_write_then_read_ptr)(um_spi_dev_e dev, const void *w_data, uint32_t w_len, void *r_data, uint32_t r_len);
typedef int32_t (*um_spi_get_info_ptr)(um_spi_dev_e dev, um_spi_cfg_t *info);

// SPI_FLASH
#ifdef CFG_UM_EXTERNAL_SPI_FLASH_ENABLE
typedef int32_t (*um_get_external_spiflash_chipinfo_ptr)(uint8_t *manu_id, uint8_t *device_id);
typedef int32_t (*um_external_spiflash_read_ptr)(uint32_t addr, uint8_t *data, uint32_t len);
typedef int32_t (*um_external_spiflash_write_ptr)(uint32_t addr, uint8_t *data, uint32_t len);
typedef int32_t (*um_external_spiflash_erase_ptr)(uint32_t addr, uint32_t len);
#endif

// WDT
typedef int32_t (*um_wdt_enable_ptr)(void);
typedef int32_t (*um_wdt_disable_ptr)(void);
typedef um_wdt_e (*um_wdt_status_ptr)(void);

// USB
typedef void (*um_usb_register_status_cb_ptr)(um_usb_status_cb status_cb);
typedef int32_t (*um_usb_get_status_ptr)(void);
#ifdef CFG_UM_OC_ENABLE
typedef int32_t (*um_usb_init_usbcom_ptr)(void);
typedef int32_t (*um_usb_deinit_usbcom_ptr)(void);
typedef uint32_t (*um_usb_get_usbcom_init_status_ptr)(void);
typedef void (*um_usb_set_usbcom_rx_callback_ptr)(um_usbcom_rx_callback callback);
typedef um_usbcom_rx_callback (*um_usb_get_usbcom_rx_callback_ptr)(void);
typedef int32_t (*um_usb_send_data_2usbcom_ptr)(uint8_t *data, uint32_t length);
typedef int32_t (*um_get_usb_config_ptr)(um_usb_mode_cfg_t *cfg);
typedef int32_t (*um_set_usb_config_ptr)(um_usb_mode_cfg_t *cfg);
#endif

// LOW_POWER
typedef void (*sleep_mode_init_ptr)(void);
typedef int (*um_set_low_power_mode_ptr)(uint8_t mode, uint8_t save_flag);
typedef int (*um_get_low_power_mode_ptr)(uint8_t* mode);
typedef void (*set_sleep_delay_time_ptr)(uint32_t sleep_delay_time);
typedef uint32_t (*get_sleep_delay_time_ptr)(void);
typedef uint32_t (*um_pm_veto_get_id_cnt_ptr)(uint8_t id);
typedef uint32_t (*um_pm_veto_get_all_id_status_ptr)(void);
typedef void (*wakeup_out_level_set_ptr)(uint8_t level);
typedef int (*um_get_low_wakeup_enable_ptr)(bool *is_enable);
typedef int (*um_set_wakeup_enable_ptr)(bool is_enable);
#ifdef CFG_QI_POS_ENABLE
typedef void (*qsclk_set_mode_ptr)(uint8_t mode);
#endif
#ifdef CFG_UM_RI_ENABLE
// RI
typedef void (*set_ri_param_ptr)(RI_PARAM_E type, uint16_t value);
typedef uint16_t (*get_ri_param_ptr)(RI_PARAM_E type);
typedef void (*init_ri_func_ptr)(void);
typedef int (*get_ri_cfg_from_nv_ptr)(void);
typedef void (*um_get_RI_other_ptr)(uint16_t* other_typeri, uint16_t* other_pulse_duration, uint16_t* other_pulse_count);
typedef void (*um_get_RI_ring_ptr)(uint16_t* ring_typeri, uint16_t* ring_pulse_duration, uint16_t* ring_pulse_count);
typedef void (*urc_send_message_to_ri_ptr)(void);
typedef void (*ring_urc_send_message_to_ri_ptr)(void);
typedef RI_CFG_S* (*get_ri_cfg_all_param_ptr)(void);
typedef uint8_t (*um_get_RI_signal_type_ptr)(void);
typedef uint8_t (*um_get_RI_delay_time_ptr)(void);
#endif
#ifdef CFG_WIFI_SCAN_ENABLE
// WIFISCAN
typedef int32_t (*um_wifiscan_cfg_ptr)(um_wifi_scan_cfg_type_e type, void *value);
typedef int32_t (*um_wifiscan_start_ptr)(um_wifiscan_callback_t cb, void *user_param);
typedef int32_t (*um_wifiscan_stop_ptr)(void);
typedef int32_t (*um_wifiscan_query_ptr)(um_wifi_scan_info_t **param);
typedef int32_t (*um_wifiscan_task_init_ptr)(void);
#endif
#ifdef CFG_UM_VIRTUAL_CMD_ENABLE
// VIRTUAL_CMD
typedef int32_t (*um_virtual_at_cmd_ptr)(uint8_t *cmd, uint32_t cmd_len, int32_t timeout_ms, uint8_t *ok_fmt, uint8_t ok_flag, uint8_t *err_fmt, uint8_t *rsp, uint32_t *rsp_len);
typedef int32_t (*um_virtual_at_open_ptr)(um_cmd_res_callback callback);
typedef int32_t (*um_virtual_at_close_ptr)(void);
typedef int32_t (*um_virtual_at_send_ptr)(uint8_t *cmd, uint32_t cmd_len);
#endif

#ifdef SUPPORT_TTS
// TTS
typedef int (*um_tts_init_ptr)(um_tts_data_callback callback);
typedef int (*um_tts_play_ptr)(char *text, uint32_t textlen, int language, \
                    int code_type, int role, int digit_mode, \
                    int voice_speed, int voice_pitch, um_tts_status_callback tts_cb);
typedef int (*um_tts_stop_ptr)(void);
typedef int (*um_tts_deinit_ptr)(void);
typedef int (*um_set_tts_volume_ptr)(int volume);
typedef int (*um_get_tts_volume_ptr)(void);
typedef int (*um_get_tts_play_status_ptr)(void);
#endif
// CELL
typedef int (*um_get_server_cell_info_ptr)(um_radio_cell_info_t *info);
typedef int (*um_get_neighbour_cell_info_ptr)(um_radio_cell_info_t sc_info, um_radio_cell_info_t *nc_info, uint8_t max_nc_num, uint8_t *search_num);
typedef int (*um_cell_info_unit_converter_ptr)(um_radio_cell_info_t before, um_radio_cell_info_t *after);
typedef int (*um_positive_int_cell_info_unit_converter_ptr)(um_radio_cell_info_t before, um_radio_cell_info_t *after);

// DNS
typedef int (*um_ip_dns_request_block_ptr)(int cid, char* host, char* ip_addr_ptr, uint8_t timeout);
typedef int (*um_ip_dns_request_ptr)(int cid, char* host, uint8_t timeout, uint8_t retries, dns_result_callback callback, uint8_t dns_addr_type);

// PING
typedef int32_t (*um_do_ping_ptr)(const char *host, uint8_t count, um_ping_callback callback);
#ifdef CFG_UM_LBS_ENABLE
// LBS
typedef int32_t (*um_lbs_init_ptr)(um_lbs_location_platform_e platform, void *attr);
typedef int32_t (*um_lbs_location_ptr)(um_lbs_callback cb, void *cb_arg);
typedef void (*um_lbs_deinit_ptr)(void);
typedef int32_t (*um_lbs_get_attr_ptr)(int platform, void *attr);
typedef int32_t (*um_lbs_ctwing_locate_ptr)(char *app_key, char *app_secret, char *ac_num, um_lbs_callback cb);
typedef um_lbs_ctwing_last_locate_t* (*um_lbs_ctwing_get_ptr)(void);
#endif
// NTP
typedef UM_NTP_CONFIG_S (*get_ntp_config_ptr)(void);
typedef int (*um_ntp_set_config_ptr)(UM_NTP_CONFIG_S value);
typedef int (*um_ntp_set_reg_event_callback_ptr)(um_ntp_event_callback cb);
typedef int (*um_ntp_ptr)(void);

// RIL
typedef int32_t (*um_ril_get_cops_ptr)(um_cops_info_t *cops);
typedef int32_t (*um_ril_get_csq_ptr)(char *rssi, char *ber);
typedef int32_t (*um_ril_get_radio_info_ptr)(um_radio_info_t *radio_info);
typedef int32_t (*um_ril_get_cell_info_ptr)(um_cell_info_t cell_info[], uint16_t *cell_info_num);
typedef int32_t (*um_ril_set_cfun_ptr)(uint16_t fun);
typedef int32_t (*um_ril_get_cfun_ptr)(void);
typedef int32_t (*um_ril_get_cereg_state_ptr)(um_cereg_state_t *cereg);
typedef void    (*um_ril_register_cereg_state_cb_ptr)(um_ril_cereg_state_cb state_cb);
typedef void    (*um_ril_register_pdp_context_report_cb_ptr)(um_ril_pdp_context_report_cb cb);
typedef int32_t (*um_ril_get_cscon_ptr)(void);
typedef int32_t (*um_ril_delete_pdp_context_ptr)(uint16_t cid);
typedef int32_t (*um_ril_set_pdp_context_ptr)(uint16_t cid, um_ril_esm_pdn_cntx_t *context);
typedef int32_t (*um_ril_get_pdp_context_ptr)(uint16_t cid, um_ril_soc_pdp_context_t *context);
typedef void    (*um_ril_register_config_default_pdp_callback_ptr)(um_ril_config_default_pdp_cb cb);
typedef int32_t (*um_ril_set_pdp_context_auth_param_ptr)(uint16_t cid, um_ril_soc_cgauth_param *param);
typedef int32_t (*um_ril_get_pdp_context_auth_param_ptr)(uint16_t cid, um_ril_soc_cgauth_param *param);
typedef void    (*um_ril_auto_dial_imp_ptr)(void);
typedef int32_t (*um_ril_activate_pdp_ptr)(uint16_t cid);
typedef int32_t (*um_ril_deactivate_pdp_ptr)(uint16_t cid);
typedef int32_t (*um_ril_get_pdp_state_ptr)(uint16_t cid);
typedef int32_t (*um_ril_get_cpin_ptr)(void);
typedef int     (*um_net_check_status_ptr)(unsigned int timeout_ms);
typedef int32_t (*um_get_power_saving_mode_ptr)(um_psm_cfg_t *psm);
typedef int32_t (*um_set_power_saving_mode_ptr)(um_psm_cfg_t psm);
typedef int32_t (*um_set_psm_mode_ptr)(uint16_t enter_psm_mode);
typedef int32_t (*um_get_psm_mode_ptr)(uint16_t *psm_mode);
typedef int32_t (*um_ril_get_ip_addr_ptr)(uint16_t cid, um_ril_ip_t *ip_addr, uint8_t ip_addr_type);
typedef void    (*um_set_psm_status_reporting_callback_ptr)(um_psm_status_reporting_callback callback);
typedef int32_t (*um_ril_indicate_release_conn_ptr)(void);
typedef void    (*um_ril_set_fast_sleep_info_ptr)(uint8_t switch_status, uint32_t time_ms);
typedef int32_t (*um_ril_get_fast_sleep_info_ptr)(uint8_t *switch_status, uint32_t *time_ms);
typedef uint16_t(*um_ril_get_ue_autostart_mode_ptr)(void);
typedef int32_t (*um_ril_set_ue_autostart_mode_ptr)(uint16_t enabled);
typedef int32_t (*um_ril_check_rf_calibration_ptr)(uint8_t *is_calibration);


typedef struct {
    um_log_printf_ptr um_log_printf;
    um_log_level_set_ptr um_log_level_set;
    um_log_level_get_ptr um_log_level_get;

    um_uart_printf_ptr um_uart_printf;
    um_usb_printf_ptr um_usb_printf;
    um_sys_get_imei_ptr um_sys_get_imei;
    um_sys_get_sn_ptr um_sys_get_sn;
    um_sys_get_cgmm_ptr um_sys_get_cgmm;
    um_sys_get_cgmi_ptr um_sys_get_cgmi;
    um_sys_get_sdk_ver_ptr um_sys_get_sdk_ver;
    um_sys_reboot_ptr um_sys_reboot;
    um_get_rfconfig_ptr um_get_rfconfig;
    um_assert_ptr um_assert;
    um_sys_get_timer_count_ptr um_sys_get_timer_count;
    um_sys_set_timesync_callbcak_ptr um_sys_set_timesync_callbcak;
#ifdef CFG_JHL_OC_ENABLE
    um_sys_get_hardware_ver_ptr um_sys_get_hardware_ver;
    um_sys_get_boot_ver_ptr um_sys_get_boot_ver;
    um_sys_get_kernel_ver_ptr um_sys_get_kernel_ver;
    um_sys_get_system_ver_ptr um_sys_get_system_ver;
    um_sys_get_dev_ver_ptr um_sys_get_dev_ver;
    um_sys_get_app_ver_ptr um_sys_get_app_ver;
    um_sys_get_param_ver_ptr um_sys_get_param_ver;
#endif
    // MQTT
    um_mqtt_open_ptr um_mqtt_open;
    um_mqtt_connect_ptr um_mqtt_connect;
    um_mqtt_publish_ptr um_mqtt_publish;
    um_mqtt_subscribe_ptr um_mqtt_subscribe;
    um_mqtt_unsubscribe_ptr um_mqtt_unsubscribe;
    um_mqtt_disconnect_ptr um_mqtt_disconnect;
    um_mqtt_close_ptr um_mqtt_close;
    um_mqtt_get_state_ptr um_mqtt_get_state;

    // HTTP
    um_httpclient_create_ptr um_httpclient_create;
    um_httpclient_connect_ptr um_httpclient_connect;
    um_httpclient_delete_ptr um_httpclient_delete;
    um_httpclient_terminate_ptr um_httpclient_terminate;
    um_httpclient_config_set_ptr um_httpclient_config_set;
    um_httpclient_custom_header_set_ptr um_httpclient_custom_header_set;
    um_httpclient_custom_header_free_ptr um_httpclient_custom_header_free;
    um_httpclient_custom_header_get_ptr um_httpclient_custom_header_get;
    um_httpclient_specific_header_set_ptr um_httpclient_specific_header_set;
    um_httpclient_specific_header_get_ptr um_httpclient_specific_header_get;
    um_httpclient_specific_header_free_ptr um_httpclient_specific_header_free;
    um_httpclient_uri_encode_ptr um_httpclient_uri_encode;
    um_httpclient_request_start_ptr um_httpclient_request_start;
    um_httpclient_request_content_send_ptr um_httpclient_request_content_send;
    um_httpclient_request_content_get_ptr um_httpclient_request_content_get;
    um_httpclient_request_content_free_ptr um_httpclient_request_content_free;
    um_httpclient_get_response_code_ptr um_httpclient_get_response_code;
    um_httpclient_parse_header_ptr um_httpclient_parse_header;
    um_httpclient_get_status_ptr um_httpclient_get_status;
    um_httpclient_url_parse_ptr um_httpclient_url_parse;
    um_httpclient_conn_timeout_set_ptr um_httpclient_conn_timeout_set;
    um_httpclient_rsp_timeout_set_ptr um_httpclient_rsp_timeout_set;
    um_httpclient_ssl_set_ptr um_httpclient_ssl_set;
    um_httpclient_cid_set_ptr um_httpclient_cid_set;
    // UPGRADE
    um_upgrade_file_open_ptr um_upgrade_file_open;
    um_upgrade_file_write_ptr um_upgrade_file_write;
    um_upgrade_start_ptr um_upgrade_start;
#if defined(CFG_FTP_FOTA_ENABLE) || defined(CFG_HTTP_FOTA_ENABLE)
    um_fota_upgrade_ptr um_fota_upgrade;
#endif

    // UART
    um_uart_open_ptr um_uart_open;
    um_uart_register_event_ptr um_uart_register_event;
    um_uart_close_ptr um_uart_close;
    um_uart_write_ptr um_uart_write;
    um_uart_read_ptr um_uart_read;
    um_uart_get_cfg_ptr um_uart_get_cfg;
    um_uart_get_rxrb_data_len_ptr um_uart_get_rxrb_data_len;
    um_uart_clean_ptr um_uart_clean;
    um_uart_is_sending_ptr um_uart_is_sending;
    um_set_log_uart_baud_ptr um_set_log_uart_baud;

    // GPIO
    um_gpio_init_ptr um_gpio_init;
    um_gpio_set_level_ptr um_gpio_set_level;
    um_gpio_get_level_ptr um_gpio_get_level;
    um_gpio_set_pull_ptr um_gpio_set_pull;
    um_gpio_get_pull_ptr um_gpio_get_pull;
    um_gpio_set_direction_ptr um_gpio_set_direction;
    um_gpio_get_direction_ptr um_gpio_get_direction;
    um_gpio_register_isr_ptr um_gpio_register_isr;
    um_gpio_enable_isr_ptr um_gpio_enable_isr;
    um_gpio_disable_isr_ptr um_gpio_disable_isr;
    um_gpio_clear_isr_ptr um_gpio_clear_isr;
    um_gpio_unregister_isr_func_ptr um_gpio_unregister_isr_func;
    um_gpio_ioctl_ptr um_gpio_ioctl;
    um_gpio_ie_set_ptr um_gpio_ie_set;
    // FILE
#ifdef CFG_FILE_API_ENABLE
    um_fs_open_ptr um_fs_open;
    um_fs_read_ptr um_fs_read;
    um_fs_write_ptr um_fs_write;
    um_fs_close_ptr um_fs_close;
    um_fs_seek_ptr um_fs_seek;
    um_fs_delete_ptr um_fs_delete;
    um_fs_rename_ptr um_fs_rename;
    um_fs_filesize_ptr um_fs_filesize;
    um_fs_exist_ptr um_fs_exist;
    um_fs_traverse_dir_ptr um_fs_traverse_dir;
    um_fs_traverse_dir_only_stats_ptr um_fs_traverse_dir_only_stats;
    um_fs_traverse_dir_with_filename_ptr um_fs_traverse_dir_with_filename;
    um_fs_truncate_ptr um_fs_truncate;
    um_fs_move_ptr um_fs_move;
    um_fs_spaceinfo_ptr um_fs_spaceinfo;
    um_fs_get_system_size_ptr um_fs_get_system_size;
    um_fs_open_asynch_ptr um_fs_open_asynch;
    um_fs_write_asynch_ptr um_fs_write_asynch;
    um_configure_set_net_disc_ptr um_configure_set_net_disc;
#endif
    // SIM (extended)
    um_sim_get_imsi_ptr um_sim_get_imsi;
    um_sim_get_iccid_ptr um_sim_get_iccid;
    um_sim_set_change_cb_ptr um_sim_set_change_cb;
    um_sim_get_status_ptr um_sim_get_status;
#ifdef CFG_UM_SMS_ENABLE
    // SMS
    um_sms_bytes_to_hex_string_ptr um_sms_bytes_to_hex_string;
    um_sms_register_notify_ptr um_sms_register_notify;
    um_sms_get_sca_num_ptr um_sms_get_sca_num;
    um_sms_set_sca_num_ptr um_sms_set_sca_num;
    um_sms_encode_ptr um_sms_encode;
    um_sms_direct_send_ptr um_sms_direct_send;
    um_sms_set_support_sms_ptr um_sms_set_support_sms;
    um_sms_get_support_sms_ptr um_sms_get_support_sms;
#endif
    // PWM
    um_pwm_set_cfg_ptr um_pwm_set_cfg;
    um_pwm_get_cfg_ptr um_pwm_get_cfg;
    um_pwm_init_ptr um_pwm_init;
    um_pwm_start_ptr um_pwm_start;
    um_pwm_stop_ptr um_pwm_stop;
    um_pwm_deinit_ptr um_pwm_deinit;
#ifdef CFG_SSL_ENABLE
    // SSL
    tls_config_init_register_ptr tls_config_init_register;
    tls_config_get_func_register_ptr tls_config_get_func_register;
    bind_cert_names_to_id_ptr bind_cert_names_to_id;
    get_cert_struct_by_ssl_id_ptr get_cert_struct_by_ssl_id;
    um_get_cert_by_id_ptr um_get_cert_by_id;
    um_ssl_config_register_ptr um_ssl_config_register;
    clean_tls_config_ptr clean_tls_config;
    um_ssl_get_config_by_id_ptr um_ssl_get_config_by_id;
#endif
    // RTC
    um_rtc_set_current_time_ptr um_rtc_set_current_time;
    um_rtc_get_current_time_ptr um_rtc_get_current_time;
    um_rtc_set_timezone_ptr um_rtc_set_timezone;
    um_rtc_get_timezone_ptr um_rtc_get_timezone;
    um_rtc_timer_create_ptr um_rtc_timer_create;
    um_rtc_timer_reset_ptr um_rtc_timer_reset;
    um_rtc_timer_stop_ptr um_rtc_timer_stop;
    um_rtc_timer_delete_ptr um_rtc_timer_delete;
    um_rtc_get_time_ptr um_rtc_get_time;
    um_rtc_get_time_us_ptr um_rtc_get_time_us;
    um_rtc_get_time_ms_ptr um_rtc_get_time_ms;
    um_rtc_get_time_s_ptr um_rtc_get_time_s;
    um_rtc_convert_time_to_ticks_ptr um_rtc_convert_time_to_ticks;
    um_rtc_ms_convert_to_rtc_ptr um_rtc_ms_convert_to_rtc;

    // NV
    um_nv_read_ptr um_nv_read;
    um_nv_write_ptr um_nv_write;
    um_nv_delete_key_ptr um_nv_delete_key;

    // I2C
    um_i2c_open_ptr um_i2c_open;
    um_i2c_close_ptr um_i2c_close;
    um_i2c_write_ptr um_i2c_write;
    um_i2c_read_ptr um_i2c_read;
    um_i2c_write_read_ptr um_i2c_write_read;

    // ADC
    um_adc_init_ptr um_adc_init;
    um_adc_deinit_ptr um_adc_deinit;
    um_adc_read_ptr um_adc_read;
    um_adc_vbat_read_ptr um_adc_vbat_read;

    // AUDIO
    um_pwm_audio_init_ptr um_pwm_audio_init;
    um_pwm_audio_deinit_ptr um_pwm_audio_deinit;
    um_pwm_audio_pcm_play_ptr um_pwm_audio_pcm_play;
    um_pwm_audio_stop_ptr um_pwm_audio_stop;
    // SPI
    um_spi_open_ptr um_spi_open;
    um_spi_close_ptr um_spi_close;
    um_spi_write_ptr um_spi_write;
    um_spi_read_ptr um_spi_read;
    um_spi_write_then_read_ptr um_spi_write_then_read;
    um_spi_get_info_ptr um_spi_get_info;

    // SPI_FLASH
#ifdef CFG_UM_EXTERNAL_SPI_FLASH_ENABLE
    um_get_external_spiflash_chipinfo_ptr um_get_external_spiflash_chipinfo;
    um_external_spiflash_read_ptr um_external_spiflash_read;
    um_external_spiflash_write_ptr um_external_spiflash_write;
    um_external_spiflash_erase_ptr um_external_spiflash_erase;
#endif

    // WDT
    um_wdt_enable_ptr um_wdt_enable;
    um_wdt_disable_ptr um_wdt_disable;
    um_wdt_status_ptr um_wdt_status;

    // USB
    um_usb_register_status_cb_ptr um_usb_register_status_cb;
    um_usb_get_status_ptr um_usb_get_status;
#ifdef CFG_UM_OC_ENABLE
    um_usb_init_usbcom_ptr um_usb_init_usbcom;
    um_usb_deinit_usbcom_ptr um_usb_deinit_usbcom;
    um_usb_get_usbcom_init_status_ptr um_usb_get_usbcom_init_status;
    um_usb_set_usbcom_rx_callback_ptr um_usb_set_usbcom_rx_callback;
    um_usb_get_usbcom_rx_callback_ptr um_usb_get_usbcom_rx_callback;
    um_usb_send_data_2usbcom_ptr um_usb_send_data_2usbcom;
    um_get_usb_config_ptr um_get_usb_config;
    um_set_usb_config_ptr um_set_usb_config;
#endif

    // LOW_POWER
    sleep_mode_init_ptr sleep_mode_init;
    um_set_low_power_mode_ptr um_set_low_power_mode;
    um_get_low_power_mode_ptr um_get_low_power_mode;
    set_sleep_delay_time_ptr set_sleep_delay_time;
    get_sleep_delay_time_ptr get_sleep_delay_time;
    um_pm_veto_get_id_cnt_ptr um_pm_veto_get_id_cnt;
    um_pm_veto_get_all_id_status_ptr um_pm_veto_get_all_id_status;
    wakeup_out_level_set_ptr wakeup_out_level_set;
    um_get_low_wakeup_enable_ptr um_get_low_wakeup_enable;
    um_set_wakeup_enable_ptr um_set_wakeup_enable;
#ifdef CFG_QI_POS_ENABLE
    qsclk_set_mode_ptr qsclk_set_mode;
#endif

#ifdef CFG_UM_RI_ENABLE
    // RI
    set_ri_param_ptr set_ri_param;
    get_ri_param_ptr get_ri_param;
    init_ri_func_ptr init_ri_func;
    get_ri_cfg_from_nv_ptr get_ri_cfg_from_nv;
    um_get_RI_other_ptr um_get_RI_other;
    um_get_RI_ring_ptr um_get_RI_ring;
    urc_send_message_to_ri_ptr urc_send_message_to_ri;
    ring_urc_send_message_to_ri_ptr ring_urc_send_message_to_ri;
    get_ri_cfg_all_param_ptr get_ri_cfg_all_param;
    um_get_RI_signal_type_ptr um_get_RI_signal_type;
    um_get_RI_delay_time_ptr um_get_RI_delay_time;
#endif
#ifdef CFG_WIFI_SCAN_ENABLE
    // WIFISCAN
    um_wifiscan_cfg_ptr um_wifiscan_cfg;
    um_wifiscan_start_ptr um_wifiscan_start;
    um_wifiscan_stop_ptr um_wifiscan_stop;
    um_wifiscan_query_ptr um_wifiscan_query;
    um_wifiscan_task_init_ptr um_wifiscan_task_init;
#endif
#ifdef CFG_UM_VIRTUAL_CMD_ENABLE
    // VIRTUAL_CMD
    um_virtual_at_cmd_ptr um_virtual_at_cmd;
    um_virtual_at_open_ptr um_virtual_at_open;
    um_virtual_at_close_ptr um_virtual_at_close;
    um_virtual_at_send_ptr um_virtual_at_send;
#endif
#ifdef SUPPORT_TTS
    // TTS
    um_tts_init_ptr um_tts_init;
    um_tts_play_ptr um_tts_play;
    um_tts_stop_ptr um_tts_stop;
    um_tts_deinit_ptr um_tts_deinit;
    um_set_tts_volume_ptr um_set_tts_volume;
    um_get_tts_volume_ptr um_get_tts_volume;
    um_get_tts_play_status_ptr um_get_tts_play_status;
#endif
    // CELL
    um_get_server_cell_info_ptr um_get_server_cell_info;
    um_get_neighbour_cell_info_ptr um_get_neighbour_cell_info;
    um_cell_info_unit_converter_ptr um_cell_info_unit_converter;
    um_positive_int_cell_info_unit_converter_ptr um_positive_int_cell_info_unit_converter;

    // DNS
    um_ip_dns_request_block_ptr um_ip_dns_request_block;
    um_ip_dns_request_ptr um_ip_dns_request;

    // PING
    um_do_ping_ptr um_do_ping;
#ifdef CFG_UM_LBS_ENABLE
    // LBS
    um_lbs_init_ptr um_lbs_init;
    um_lbs_location_ptr um_lbs_location;
    um_lbs_deinit_ptr um_lbs_deinit;
    um_lbs_get_attr_ptr um_lbs_get_attr;
    um_lbs_ctwing_locate_ptr um_lbs_ctwing_locate;
    um_lbs_ctwing_get_ptr um_lbs_ctwing_get;
#endif
    // NTP
    get_ntp_config_ptr get_ntp_config;
    um_ntp_set_config_ptr um_ntp_set_config;
    um_ntp_set_reg_event_callback_ptr um_ntp_set_reg_event_callback;
    um_ntp_ptr um_ntp;

    // RIL
    um_ril_get_cops_ptr um_ril_get_cops;
    um_ril_get_csq_ptr um_ril_get_csq;
    um_ril_get_radio_info_ptr um_ril_get_radio_info;
    um_ril_get_cell_info_ptr um_ril_get_cell_info;
    um_ril_set_cfun_ptr um_ril_set_cfun;
    um_ril_get_cfun_ptr um_ril_get_cfun;
    um_ril_get_cereg_state_ptr um_ril_get_cereg_state;
    um_ril_register_cereg_state_cb_ptr um_ril_register_cereg_state_cb;
    um_ril_register_pdp_context_report_cb_ptr um_ril_register_pdp_context_report_cb;
    um_ril_get_cscon_ptr um_ril_get_cscon;
    um_ril_delete_pdp_context_ptr um_ril_delete_pdp_context;
    um_ril_set_pdp_context_ptr um_ril_set_pdp_context;
    um_ril_get_pdp_context_ptr um_ril_get_pdp_context;
    um_ril_register_config_default_pdp_callback_ptr um_ril_register_config_default_pdp_callback;
    um_ril_set_pdp_context_auth_param_ptr um_ril_set_pdp_context_auth_param;
    um_ril_get_pdp_context_auth_param_ptr um_ril_get_pdp_context_auth_param;
    um_ril_auto_dial_imp_ptr um_ril_auto_dial_imp;
    um_ril_activate_pdp_ptr um_ril_activate_pdp;
    um_ril_deactivate_pdp_ptr um_ril_deactivate_pdp;
    um_ril_get_pdp_state_ptr um_ril_get_pdp_state;
    um_ril_get_cpin_ptr um_ril_get_cpin;
    um_net_check_status_ptr um_net_check_status;
    um_get_power_saving_mode_ptr um_get_power_saving_mode;
    um_set_power_saving_mode_ptr um_set_power_saving_mode;
    um_set_psm_mode_ptr um_set_psm_mode;
    um_get_psm_mode_ptr um_get_psm_mode;
    um_ril_get_ip_addr_ptr um_ril_get_ip_addr;
    um_set_psm_status_reporting_callback_ptr um_set_psm_status_reporting_callback;
    um_ril_indicate_release_conn_ptr um_ril_indicate_release_conn;
    um_ril_set_fast_sleep_info_ptr um_ril_set_fast_sleep_info;
    um_ril_get_fast_sleep_info_ptr um_ril_get_fast_sleep_info;
    um_ril_get_ue_autostart_mode_ptr um_ril_get_ue_autostart_mode;
    um_ril_set_ue_autostart_mode_ptr um_ril_set_ue_autostart_mode;
    um_ril_check_rf_calibration_ptr um_ril_check_rf_calibration;


}app_func_map;

extern const app_func_map global_app_func_map;
#endif
