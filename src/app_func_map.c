#include "app_func_map.h"
#include "um_log.h"
#include "um_http.h"
#include "um_sys.h"
#include "um_nv.h"
#ifdef CFG_UM_EXTERNAL_SPI_FLASH_ENABLE
#include "um_spi_flash.h"
#endif
#include "um_low_power.h"
#include "um_tts.h"
#include "um_dns.h"


const app_func_map global_app_func_map = {
    //LOG
    um_log_printf,
    um_log_level_set,
    um_log_level_get,

    um_uart_printf,
    um_usb_printf,
    um_sys_get_imei,
    um_sys_get_sn,
    um_sys_get_cgmm,
    um_sys_get_cgmi,
    um_sys_get_sdk_ver,
    um_sys_reboot,
    um_get_rfconfig,
    um_assert,
    um_sys_get_timer_count,
    um_sys_set_timesync_callbcak,
#ifdef CFG_JHL_OC_ENABLE
    um_sys_get_hardware_ver,
    um_sys_get_boot_ver,
    um_sys_get_kernel_ver,
    um_sys_get_system_ver,
    um_sys_get_dev_ver,
    um_sys_get_app_ver,
    um_sys_get_param_ver,
#endif

    // MQTT
    um_mqtt_open,
    um_mqtt_connect,
    um_mqtt_publish,
    um_mqtt_subscribe,
    um_mqtt_unsubscribe,
    um_mqtt_disconnect,
    um_mqtt_close,
    um_mqtt_get_state,

    // HTTP
    um_httpclient_create,
    um_httpclient_connect,
    um_httpclient_delete,
    um_httpclient_terminate,
    um_httpclient_config_set,
    um_httpclient_custom_header_set,
    um_httpclient_custom_header_free,
    um_httpclient_custom_header_get,
    um_httpclient_specific_header_set,
    um_httpclient_specific_header_get,
    um_httpclient_specific_header_free,
    um_httpclient_uri_encode,
    um_httpclient_request_start,
    um_httpclient_request_content_send,
    um_httpclient_request_content_get,
    um_httpclient_request_content_free,
    um_httpclient_get_response_code,
    um_httpclient_parse_header,
    um_httpclient_get_status,
    um_httpclient_url_parse,
    um_httpclient_conn_timeout_set,
    um_httpclient_rsp_timeout_set,
    um_httpclient_ssl_set,
    um_httpclient_cid_set,
    // UPGRADE
    um_upgrade_file_open,
    um_upgrade_file_write,
    um_upgrade_start,
#if defined(CFG_FTP_FOTA_ENABLE) || defined(CFG_HTTP_FOTA_ENABLE)
    um_fota_upgrade,
#endif

    // UART
    um_uart_open,
    um_uart_register_event,
    um_uart_close,
    um_uart_write,
    um_uart_read,
    um_uart_get_cfg,
    um_uart_get_rxrb_data_len,
    um_uart_clean,
    um_uart_is_sending,
    um_set_log_uart_baud,

    // GPIO
    um_gpio_init,
    um_gpio_set_level,
    um_gpio_get_level,
    um_gpio_set_pull,
    um_gpio_get_pull,
    um_gpio_set_direction,
    um_gpio_get_direction,
    um_gpio_register_isr,
    um_gpio_enable_isr,
    um_gpio_disable_isr,
    um_gpio_clear_isr,
    um_gpio_unregister_isr_func,
    um_gpio_ioctl,
    um_gpio_ie_set,

#ifdef CFG_FILE_API_ENABLE
// FILE
    um_fs_open,
    um_fs_read,
    um_fs_write,
    um_fs_close,
    um_fs_seek,
    um_fs_delete,
    um_fs_rename,
    um_fs_filesize,
    um_fs_exist,
    um_fs_traverse_dir,
    um_fs_traverse_dir_only_stats,
    um_fs_traverse_dir_with_filename,
    um_fs_truncate,
    um_fs_move,
    um_fs_spaceinfo,
    um_fs_get_system_size,
    um_fs_open_asynch,
    um_fs_write_asynch,
    um_configure_set_net_disc,
#endif
    // SIM (extended)
    um_sim_get_imsi,
    um_sim_get_iccid,
    um_sim_set_change_cb,
    um_sim_get_status,
#ifdef CFG_UM_SMS_ENABLE
    // SMS
    um_sms_bytes_to_hex_string,
    um_sms_register_notify,
    um_sms_get_sca_num,
    um_sms_set_sca_num,
    um_sms_encode,
    um_sms_direct_send,
    um_sms_set_support_sms,
    um_sms_get_support_sms,
#endif
    // PWM
    um_pwm_set_cfg,
    um_pwm_get_cfg,
    um_pwm_init,
    um_pwm_start,
    um_pwm_stop,
    um_pwm_deinit,
#ifdef CFG_SSL_ENABLE
    // SSL
    tls_config_init_register,
    tls_config_get_func_register,
    bind_cert_names_to_id,
    get_cert_struct_by_ssl_id,
    um_get_cert_by_id,
    um_ssl_config_register,
    clean_tls_config,
    um_ssl_get_config_by_id,
#endif
    // RTC
    um_rtc_set_current_time,
    um_rtc_get_current_time,
    um_rtc_set_timezone,
    um_rtc_get_timezone,
    um_rtc_timer_create,
    um_rtc_timer_reset,
    um_rtc_timer_stop,
    um_rtc_timer_delete,
    um_rtc_get_time,
    um_rtc_get_time_us,
    um_rtc_get_time_ms,
    um_rtc_get_time_s,
    um_rtc_convert_time_to_ticks,
    um_rtc_ms_convert_to_rtc,

    // NV
    um_nv_read,
    um_nv_write,
    um_nv_delete_key,

    // I2C
    um_i2c_open,
    um_i2c_close,
    um_i2c_write,
    um_i2c_read,
    um_i2c_write_read,

    // ADC
    um_adc_init,
    um_adc_deinit,
    um_adc_read,
    um_adc_vbat_read,

    // AUDIO
    um_pwm_audio_init,
    um_pwm_audio_deinit,
    um_pwm_audio_pcm_play,
    um_pwm_audio_stop,
    // SPI
    um_spi_open,
    um_spi_close,
    um_spi_write,
    um_spi_read,
    um_spi_write_then_read,
    um_spi_get_info,

    // SPI_FLASH
#ifdef CFG_UM_EXTERNAL_SPI_FLASH_ENABLE
    um_get_external_spiflash_chipinfo,
    um_external_spiflash_read,
    um_external_spiflash_write,
    um_external_spiflash_erase,
#endif

    // WDT
    um_wdt_enable,
    um_wdt_disable,
    um_wdt_status,

    // USB
    um_usb_register_status_cb,
    um_usb_get_status,
#ifdef CFG_UM_OC_ENABLE
    um_usb_init_usbcom,
    um_usb_deinit_usbcom,
    um_usb_get_usbcom_init_status,
    um_usb_set_usbcom_rx_callback,
    um_usb_get_usbcom_rx_callback,
    um_usb_send_data_2usbcom,
    um_get_usb_config,
    um_set_usb_config,
#endif

    // LOW_POWER
    sleep_mode_init,
    um_set_low_power_mode,
    um_get_low_power_mode,
    set_sleep_delay_time,
    get_sleep_delay_time,
    um_pm_veto_get_id_cnt,
    um_pm_veto_get_all_id_status,
    wakeup_out_level_set,
    um_get_low_wakeup_enable,
    um_set_wakeup_enable,
#ifdef CFG_QI_POS_ENABLE
    qsclk_set_mode,
#endif

#ifdef CFG_UM_RI_ENABLE
    // RI
    set_ri_param,
    get_ri_param,
    init_ri_func,
    get_ri_cfg_from_nv,
    um_get_RI_other,
    um_get_RI_ring,
    urc_send_message_to_ri,
    ring_urc_send_message_to_ri,
    get_ri_cfg_all_param,
    um_get_RI_signal_type,
    um_get_RI_delay_time,
#endif
#ifdef CFG_WIFI_SCAN_ENABLE
    // WIFISCAN
    um_wifiscan_cfg,
    um_wifiscan_start,
    um_wifiscan_stop,
    um_wifiscan_query,
    um_wifiscan_task_init,
#endif
#ifdef CFG_UM_VIRTUAL_CMD_ENABLE
    // VIRTUAL_CMD
    um_virtual_at_cmd,
    um_virtual_at_open,
    um_virtual_at_close,
    um_virtual_at_send,
#endif
#ifdef SUPPORT_TTS
    // TTS
    um_tts_init,
    um_tts_play,
    um_tts_stop,
    um_tts_deinit,
    um_set_tts_volume,
    um_get_tts_volume,
    um_get_tts_play_status,
#endif
    // CELL
    um_get_server_cell_info,
    um_get_neighbour_cell_info,
    um_cell_info_unit_converter,
    um_positive_int_cell_info_unit_converter,

    // DNS
    um_ip_dns_request_block,
    um_ip_dns_request,

    // PING
    um_do_ping,
#ifdef CFG_UM_LBS_ENABLE
    // LBS
    um_lbs_init,
    um_lbs_location,
    um_lbs_deinit,
    um_lbs_get_attr,
    um_lbs_ctwing_locate,
    um_lbs_ctwing_get,
#endif
    // NTP
    get_ntp_config,
    um_ntp_set_config,
    um_ntp_set_reg_event_callback,
    um_ntp,

    // RIL
    um_ril_get_cops,
    um_ril_get_csq,
    um_ril_get_radio_info,
    um_ril_get_cell_info,
    um_ril_set_cfun,
    um_ril_get_cfun,
    um_ril_get_cereg_state,
    um_ril_register_cereg_state_cb,
    um_ril_register_pdp_context_report_cb,
    um_ril_get_cscon,
    um_ril_delete_pdp_context,
    um_ril_set_pdp_context,
    um_ril_get_pdp_context,
    um_ril_register_config_default_pdp_callback,
    um_ril_set_pdp_context_auth_param,
    um_ril_get_pdp_context_auth_param,
    um_ril_auto_dial_imp,
    um_ril_activate_pdp,
    um_ril_deactivate_pdp,
    um_ril_get_pdp_state,
    um_ril_get_cpin,
    um_net_check_status,
    um_get_power_saving_mode,
    um_set_power_saving_mode,
    um_set_psm_mode,
    um_get_psm_mode,
    um_ril_get_ip_addr,
    um_set_psm_status_reporting_callback,
    um_ril_indicate_release_conn,
    um_ril_set_fast_sleep_info,
    um_ril_get_fast_sleep_info,
    um_ril_get_ue_autostart_mode,
    um_ril_set_ue_autostart_mode,
    um_ril_check_rf_calibration,
};