/*
 * Copyright (c) @CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: NV - key_id.
 */

#ifndef __KEY_ID_H__
#define __KEY_ID_H__

#define REGION_KEY_NUMS 0x1000 /* 每个区域容纳key_id的个数 */

/* Please use the format of NV_ID_XXX */

/* system factory key_id [0x0001,0x1000) */
#define NV_ID_MANUFACTURER_IDENTIFIER        0x0002 /* manufacturer identifier. */
#define NV_ID_MANUFACTURER_MODEL_IDENTIFIER  0x0003 /* manufacturer model identifier. */
#define NV_ID_UART_AT_CONFIG                 0x000A /* Define the pins used for AT UART. */
#define NV_ID_AT_CMD_UART_CONFIG             0x0600 /* Key ATCMD_UART_CONFIG description. */
/* user factory key_id [0x1000,0x2000) */

/* system normal key_id [0x2000,0x3000) */
#define NV_ID_LPC_DS_BASE_ATTR             0x2003 /* LPC ds basic config */
#define NV_ID_AT_NV_CTRL_URC_CONFIG        0x2004 /* NV restore at urc control flag */
#define NV_ID_DIAG_CON_UART_ATTR           0x2005
#define NV_ID_SECURE_CONN                  0x2006 /* secure conn */
#define NV_ID_RATE_MODE                    0x2007
#define NV_ID_DIAG_RECONN_INFO             0x2008

/* system stable key_id [0x3000,0x4000) */
#define NV_ID_SYSERR_UNREBOOT              0x3001 /* systerm erro set unreboot. */
#define NV_ID_USB_INIT_CONFIG              0x3002 /* usb config */
/* user stable key_id [0x4000,0x5000) */
#define NV_ID_USER_SERIAL_NUMBER_KEY       0x4001 /* ue_serial_number. */
#define NV_ID_USER_PACKED_IMEI_KEY         0x4002 /* ue_packed_imei0. */
#define NV_ID_USER_PACKED_SVN_KEY          0x4003 /* ue_serial_packed_svn. */
#define NV_ID_USER_PACKED_IMEI1_KEY        0x4005 /* ue_packed_imei1. */
#define NV_ID_RTC_CALI_INTERVAL_KEY        0x4006 /* rtc cali interval time */
#define NV_ID_TX_POWER_VALIDITY_KEY        0x4007 /* tx power ue stats timestamp validity time */
#define NV_ID_PAGE_OPT_ENABLE_KEY          0x4009 /* whether enable page optimisation */
#define NV_ID_ENHANCE_COVER_OPT_KEY        0x400A /* enhance coverage optimisation value */
#define NV_ID_BANKAD_OFF_MIN_TIME_KEY      0x400B /* min time(ms) before enable bankA\D again */
#define NV_ID_LOG_LEVEL_KEY                0x4100 /* log level. */
#define NV_ID_BANKD_LEVEL_KEY              0x4200 /* bankd level. */

/* user normal key_id [0x5000,0x6000) */
#define NV_ID_IMS_SIP_CONFIG              0x5001 /* For IMS sip parameter config */
#define NV_ID_IMS_VOIP_CONFIG             0x5002 /* For IMS voip parameter config */
#define NV_ID_IMS_CODE_CONFIG             0x5003 /* For IMS code parameter config */
#define NV_ID_IMS_SS_CONF_CONFIG          0x5004 /* For IMS ss conf parameter config */
#define NV_ID_IMS_SECURITY_CONFIG         0x5005 /* For IMS security parameter config */
#define NV_ID_IMS_MEDIA_PARM_CONFIG       0x5006 /* For IMS media parameter config */
#define NV_ID_IMS_PARM_UE_CAPABILITY      0x5007 /* For IMS ue capability parameter config */
#define NV_ID_IMS_SIP_TIMER               0x5008 /* For IMS sip timer parameter config */
#define NV_ID_IMS_EMC_CAT_URN_CONFIG      0x5009 /* For IMS emc cat urn parameter config */
#define NV_ID_IMS_STRING_SWITCH           0x500A /* For IMS nick name parameter config */
#define NV_ID_IMSA_SW_CFG                 0x500B
#define NV_ID_IMS_CONFIG                  0x500C
#define NV_ID_IMS_UE_CAPABILITY           0x500D
#define NV_ID_IMSA_PCSCF_DISCOVERY_POLICY 0x500E
#define NV_ID_IMS_SIP_PORT                0x500F
#define NV_ID_IMS_COMM_PARA_CONFIG        0x5010
#define NV_ID_IMS_CCWA_CTRL_MODE          0x5011
/* usim key_id [0x6000,0x6FFF) */
#define NV_ID_USIM_PINCODE                0x6000 /* for usim auto_verify pin */
#define NV_ID_USIM_SIM_LOCK_CONFIG        0x6001 /* for usim sim lock */
#define NV_ID_HWLOCK_CONFIG               0x6002 /* for usim hwlock */
#define NV_ID_SMS_SERVICE_PARA            0x6003 /* For sms AT+CNMI update receive path */
#define NV_ID_SMS_EFSMSS_PARA             0x6004 /* For sms tp mr */
#define NV_ID_SMS_CMGW_PARA               0x6005 /* For sms cmgw */
#define NV_ID_SMS_CONTENT                 0x6006 /* For sms cmgr */
#define NV_ID_USIM_SEL_SLOT_ID            0x6007 /* For usimsel */
#define NV_ID_USIM_HOT_PLUG_SUPPORT       0x6008 /* For usimhotpulg */
#define NV_ID_SUSPEND_UICC_SUPPORTED      0x6009
#define NV_ID_USIM_RETRY_TIMES            0x6010
#define NV_ID_USIM_DELAY_UPDATE_FILE      0x6011

/* lpp key_id [0x6100,0x6200) */
#define NV_ID_LPP_NV_CONFIG               0x6100

/* protocol key_id [0x7000,0x8000) */
/* ue key_id [0x7000,0x7100) */
#define NV_ID_UE_SUPPORTED_BANDS                                 0x7000
#define NV_ID_UE_AUTOSTART_CONFIG                                0x7001
#define NV_ID_UE_IPV6_GET_PREFIX_TIME                            0x7002
#define NV_ID_UE_SYNC_TIME_PERIOD                                0x7003
#define NV_ID_UE_T3324_T3412_EXT_VALUE_REPORT_ENABLED            0x7004
#define NV_ID_UE_REG_MONITOR_TIMER_LEN                           0x7005
#define NV_ID_UE_L2_BUFFER_DISCARD_LIMIT                         0x7006
#define NV_ID_UE_PLMN_SEARCH_CONFIG                              0x7007
#define NV_ID_UE_PS_DATA_OFF_SUPPORTED                           0x7008
#define NV_ID_UE_SIB_ATTEMPT_COUNTER                             0x7009
#define NV_ID_UE_NCELL_SIB_ATTEMPT_COUNTER                       0x700a
#define NV_ID_UE_HEAD_COMPRESS_SUPPORTED                         0x700b
#define NV_ID_UE_SEMI_PERSISTENT_SCHEDULING_SUPPORTED            0x700c
#define NV_ID_UE_PRESET_EARFCNS_INTERNAL                         0x700e
#define NV_ID_UE_PRESET_EARFCNS                                  0x700f
#define NV_ID_UE_DATA_INACTIVITY_TIMEOUT                         0x7010
#define NV_ID_UE_CTZR_MODE                                       0x7011
#define NV_ID_UE_CTZU_MODE                                       0x7012
#define NV_ID_UE_UPDATE_TPUT_ENABLED                             0x7013
#define NV_ID_UE_RESELECTION_ENABLED                             0x7014
#define NV_ID_UE_CONNECTED_MEAS_ENABLED                          0x7015
#define NV_ID_UE_DISABLE_PDCP_DISCARD                            0x7016
#define NV_ID_UE_OVERSEAS_SEARCH_OPT                             0x7017
#define NV_ID_UE_PRESET_EARFCNS_OVERSEAS_UNUSED                  0x7018
#define NV_ID_UE_PRESET_EARFCNS_OVERSEAS_SEARCH_NUM_UNUSED       0x7019
#define NV_ID_UE_SUBBANDS_UNUSED                                 0x701A
#define NV_ID_UE_EARFCN_SEARCH_NUM_OF_EACH_BAND_UNUSED           0x701B
#define NV_ID_UE_PDCP_DISCARD_PERIOD                             0x701C
#define NV_ID_UE_INTERFERENCE_DETECTION_NBRSSI_THRESH            0x701D
#define NV_ID_UE_RLC_ACK_OPT_CONFIG                              0x701E
#define NV_ID_UE_HP_BANDS                                        0x701F
#define NV_ID_UE_HP_BAND_ONLY                                    0x7020
#define NV_ID_UE_USER_BLACKCELLS                                 0x7021
#define NV_ID_UE_PROHIBIT_PLMN_REPORT_TIMER_LENGTH               0x7022
#define NV_ID_UE_EARFCN_LOCKING_STATUS_STORED_IN_NV              0x7023
#define NV_ID_UE_EARFCN_LOCKING_STATUS                           0x7024
#define NV_ID_UE_PLMN_SEARCH_CONFIG_OVERRIDE                     0x7025
/* nas key_id [0x7100,0x7200) */
#define NV_ID_NAS_USIM_IMSI                                      0x7100
#define NV_ID_NAS_USIM_EPS_LOCI                                  0x7101
#define NV_ID_NAS_USIM_EPS_NSC                                   0x7102
#define NV_ID_NAS_USIM_FPLMN                                     0x7103
#define NV_ID_NAS_EPLMN_LIST_INFO                                0x7104
#define NV_ID_NAS_DCN_ID_LIST_INFO                               0x7105
#define NV_ID_NAS_SIM_CONFIG                                     0x7106
#define NV_ID_NAS_SIM_PRESENCE_ENABLE                            0x7107
#define NV_ID_NAS_SIM_POWER_SAVING_ENABLE                        0x7108
#define NV_ID_NAS_NAS_CONFIG                                     0x7109
#define NV_ID_NAS_CONTEXT_CONFIG                                 0x710A
#define NV_ID_NAS_UE_CAPABILITY_CONFIG                           0x710B
#define NV_ID_NAS_PCO_IE_TYPE                                    0x710C
#define NV_ID_NAS_SUPPORT_SMS                                    0x710D
#define NV_ID_NAS_NAS_HPPLMN_SEARCH_ENABLED                      0x710E

#define NV_ID_NAS_POWER_OFF_GUARD_TIMER                          0x7110
#define NV_ID_NAS_ALWAYS_ON_ANYCELL                              0x7111
#define NV_ID_NAS_TIMER_REMAINDERS                               0x7112
#define NV_ID_NAS_TIMER_REMAINDER_STORED_IN_KV_ENABLED           0x7113
#define NV_ID_NAS_EDRX_PTW_CONFIG                                0x7114
#define NV_ID_NAS_PSM_EDRX_DEFAULT_VALUE                         0x7115

#define NV_ID_NAS_APN_RATE_CONTROL_SUPPORT                       0x7117
#define NV_ID_NAS_PDP_CONTEXT_DYNAMIC_PARAM_REQUEST_ITEM_CONFIG  0x7118
#define NV_ID_NAS_NAS_PRIORI_APN_DEPRECATED                      0x7119
#define NV_ID_NAS_RPM_ENABLED                                    0x711A
#define NV_ID_NAS_RPM_PARAMS                                     0x711B
#define NV_ID_NAS_RPM_COUNTS                                     0x711C
#define NV_ID_NAS_RPM_N1_COUNT                                   0x711D
#define NV_ID_NAS_BACKOFF_PLMN                                   0x711E
#define NV_ID_NAS_S1_DRX_PARAMETER                               0x711F
#define NV_ID_NAS_IMSI_CATCHER_PROTECT                           0x7120
#define NV_ID_NAS_SUPPORT_ROAMING                                0x7121
#define NV_ID_NAS_SUPPORT_SIM_INSERT_AUTO_CON                    0x7122
#define NV_ID_NAS_DRX_PARAMETER                                  0x7123
#define NV_ID_NAS_UPDATE_REG_UNKNOWN_STAT_TIMER_LEN              0x7124
#define NV_ID_NAS_ATTACH_OPTIMIZE                                0x7125
#define NV_ID_NAS_UPLMN_CHANGE_WRITE_TO_SIM_ENABLED              0x7126
#define NV_ID_NAS_BACKOFF_TIMER                                  0x7127
#define NV_ID_NAS_TAU_OPTIMIZE                                   0x7128
#define NV_ID_NAS_HPPLMN_SEARCH_OVERRIDE                         0x7129
#define NV_ID_NAS_USER_HIGH_PRIO_PLMNS                           0x712A
#define NV_ID_NAS_USER_CONFIG_APN_SIZE_MIDDLE_0                  0x712B
#define NV_ID_NAS_USER_CONFIG_APN_SIZE_MIDDLE_1                  0x712C
#define NV_ID_NAS_USER_CONFIG_APN_SIZE_MIDDLE_2                  0x712D
#define NV_ID_NAS_USER_CONFIG_APN_SIZE_MIDDLE_3                  0x712E
#define NV_ID_NAS_USER_CONFIG_APN_SIZE_MIDDLE_4                  0x712F
#define NV_ID_NAS_USER_CONFIG_APN_SIZE_MIDDLE_5                  0x7130
#define NV_ID_NAS_USER_CONFIG_APN_SIZE_MIDDLE_6                  0x7131
#define NV_ID_NAS_USER_CONFIG_APN_SIZE_MIDDLE_7                  0x7132
#define NV_ID_NAS_USER_CONFIG_APN_SIZE_MIDDLE_8                  0x7133
#define NV_ID_NAS_USER_CONFIG_APN_SIZE_MIDDLE_9                  0x7134
#define NV_ID_NAS_USER_CONFIG_APN_SIZE_MIDDLE_10                 0x7135
#define NV_ID_NAS_USER_CONFIG_APN_SIZE_LARGE_11                  0x7136
#define NV_ID_NAS_USER_CONFIG_APN_SIZE_LARGE_12                  0x7137
#define NV_ID_NAS_USER_CONFIG_APN_SIZE_LARGE_13                  0x7138
#define NV_ID_NAS_USER_CONFIG_APN_SIZE_LARGE_14                  0x7139
#define NV_ID_NAS_PRIORI_APN                                     0x713A
#define NV_ID_NAS_AUTO_APN_CONFIG                                0x713B
#define NV_ID_NAS_KEEP_ATTACH                                    0x713D
/* rrc key_id [0x7200,0x7300) */
#define NV_ID_RRC_LAST_EARFCN_USED                   0x7200
#define NV_ID_RRC_PLMN_EARFCN_MAPPING_DEPRECATED     0x7201
#define NV_ID_RRC_CONN_EST_FAIL_TEMP_QOFFSET_PARAMS  0x7202
#define NV_ID_RRC_MOBILITY_STATE_PARAMS              0x7203
#define NV_ID_RRC_RESELECTION_PRIORITY_IGNORING      0x7204
#define NV_ID_RRC_RESELECTION_RSRQ_HYST              0x7205
#define NV_ID_RRC_AC_BARRING_CHECK_BYPASSING         0x7206
#define NV_ID_RRC_PCELL_ESIB_FAILURE_BARRING_TIME    0x7207
#define NV_ID_RRC_NCELL_ESIB_FAILURE_BARRING_TIME    0x7208
#define NV_ID_RRC_PLMN_EARFCN_MAPPING_DEPRECATED_1   0x7209
#define NV_ID_RRC_Q_RX_LEV_MIN_OFFSET_UNUSED         0x720A
#define NV_ID_RRC_Q_RX_LEV_MIN_OFFSET                0x720B
#define NV_ID_RRC_CONN_REJ_REATTEMPT                 0x720C
#define NV_ID_RRC_HIGH_SCORE_EARFCNS_SEARCH_NUM      0x720D
#define NV_ID_RRC_SINR_BASED_RESEL_ENABLED           0x720E
#define NV_ID_RRC_SINR_BASED_RESEL_PARAMS            0x720F
#define NV_ID_RRC_NCELL_MEAS_HYST                    0x7210
#define NV_ID_RRC_EARFCN_SEARCH_THRESHOLD_PAPR       0x7211
#define NV_ID_RRC_PLMN_EARFCN_MAPPING_IDX0_ITEM      0x7212
#define NV_ID_RRC_PLMN_EARFCN_MAPPING_IDX1_ITEM      0x7213
#define NV_ID_RRC_PLMN_EARFCN_MAPPING_IDX2_ITEM      0x7214
#define NV_ID_RRC_PLMN_EARFCN_MAPPING_IDX3_ITEM      0x7215
#define NV_ID_RRC_PLMN_EARFCN_MAPPING_IDX4_ITEM      0x7216
#define NV_ID_RRC_PLMN_EARFCN_MAPPING_IDX5_ITEM      0x7217
#define NV_ID_RRC_PLMN_EARFCN_MAPPING_IDX6_ITEM      0x7218
#define NV_ID_RRC_PLMN_EARFCN_MAPPING_IDX7_ITEM      0x7219
#define NV_ID_RRC_PLMN_EARFCN_MAPPING_IDX8_ITEM      0x721A
#define NV_ID_RRC_PLMN_EARFCN_MAPPING_IDX9_ITEM      0x721B
#define NV_ID_RRC_TOTAL_PLMN_EARFCN_MAPPING          0x721C
#define NV_ID_RRC_CONN_FAIL_OPT_ENABLED              0x721D
#define NV_ID_RRC_NUM_FREQ_TO_SEARCH_IN_5M_CLIPS     0x721E
/* TAF key_id [0x7400,0x7500) */
#define NV_ID_TAF_NV_CONFIG                          0x7400
#define NV_ID_TAF_NDIS_DHCP_FLOWCTL_PANIC_COUNT      0x7401
#define NV_ID_TAF_TCP_WS_CONFIG                      0x7402
#define NV_ID_LWIP_CLEAR_SOCKET_CONFIG               0x7403
#define NV_ID_UE_APP_DATA_RETX_NUM                   0x7404
/* SMS key_id [0x8000,0x8200) */
#define NV_ID_SMS_STORAGE_MEM_BASE      0x8000 /* NV id start id for MEM1 */
#define NV_ID_SMS_STORAGE_MEM_END       0x8100 /* NV id end id   for MEM2 */
#define NV_ID_SMS_NV_CONFIG             0x8101
#define NV_ID_SMS_STORAGE_CTRL_PARA     0x8102

#define NV_ID_CABLE_LOSS_STORAGE_MEM_BASE 0x9000
#define NV_ID_CABLE_LOSS_STORAGE_MEM_END  0x9200

#define NV_ID_RESTORE_ENABLE              0xA000 /* NV restore factory region flag */
#define NV_ID_KV_TEST                     0xA001 /* NV test id */


/* customer key_id [0xB000,0xFFFF) */
/*############um add####################################*/
#define NV_ID_IMEI_BAK                   0xB000
#define NV_ID_SN_BAK                     0xB001
#define CM_LWM2M_FOTA_TIMEOUT_CONFIG     0xB010
#define CM_LWM2M_CTWING_FOTA_TIME        0xB011
#define NV_ID_DNSADDR_CFG                0xB012
#define NV_ID_DNSCACHEDMODE_CFG          0xB013
#define NV_ID_DNSCACHEDPERIOD_CFG        0xB014
#define NV_ID_DNSTIMEOUT_CFG             0xB015
#define NV_ID_DNSPRIORITY_CFG            0xB016
#define NV_ID_DNSRETRIES_CFG             0xB017
#define NV_ID_MHWVER_CFG                 0xB018

#define NV_ID_MDIALCFG                   0xB01A
#define CMCC_DM_AUTOREG_CFG              0xB01B
#define NV_ID_SIM_INSERT_LEVEL           0xB01C
#define QI_POS_QNETDEVCTL_CFG            0xB01D
#define NV_ID_SIM_REPORTING              0xB01E
#define UM_URC_PORT_CFG                  0xB01F
#define NV_ID_SSL_ID_CERT                0xB020
#define NV_ID_RI_CFG                     0xB021
#define NV_DEFAULT_CONTEXT_CONFIG        0xB022
#define WIFI_SCAN_INFO_SIZE              0xB023
#define NV_ID_NETLIGHT_CFG               0xB024
#define NV_ID_TUOKUOHB_CFG               0xB025
#define NV_ID_GTVRICTR_CFG               0xB026
#define NV_ID_TIME_CFG                   0xB027
#define NV_ID_UM_GNSS_FAC                0XB028
#define NV_ID_UM_GNSS_CFG                0XB029
#define NV_ID_NET_CONFIG                 0xB02A
#define NV_ID_LWM2M_REG_SWT              0xB02B
#define NV_ID_LWM2M_CTWING_SERVER        0xB02C
#define NV_ID_LWM2M_LIFETIME             0xB02D
#define NV_ID_LWM2M_CMONENET_CFG         0xB02E
#define NV_ID_NSONMI_MODE                0xB02F
#define NV_ID_FOTA_TYPE                  0xB030
#define NV_ID_OOS_DELAY_RPT              0xB031
#define NV_ID_DEBUG_EXPORT_SW            0xB032
#define NV_ID_UM_LBS_CFG                 0xB033
#define NV_ID_STATUS_LIGHT_CONFIG        0xB034
#define NV_ID_MIDEA_LICENSE_INFO         0xB035
#define NV_ID_MIDEA_FAC                  0xB036
#define NV_ID_MIDEA_LBS_CFG              0xB037
#define NV_ID_MDIEA_LBS_NUM              0xB038
#define NV_ID_APNLIST                    0xB039
#define NV_ID_HIST_APN_CFG               0xB03A
#define NV_ID_REG_TIMEOUT_S              0xB03B
#define NV_ID_TK_WAKEUP_CFG              0xB03C
#define NV_ID_WAKEUP_CFG                 0xB03D
#define NV_ID_HDWL_MODE                  0xB03E
#define NV_ID_FL_CFG                     0xB03F
#define NV_ID_UMPLMN_CFG                 0xB040

#define NV_ID_PCCFG_BOOTUP               0xB042
#define NV_ID_PCCFG_HWMODULE             0xB043
#define NV_ID_PCCFG_SWPREFIX             0xB044
#define NV_ID_PCCFG_ATSPACE              0xB045

#define NV_ID_LWM2M_CTWING_CFG           0xB050
#define NV_ID_LWM2M_ONENET_CFG           0xB051
#define NV_ID_LWM2M_UPGRADE_INFO         0xB052
#define NV_ID_LWM2M_UPGRADE_URL          0xB053
#define NV_ID_LWM2M_FOTA_WATCHER         0xB054
#define NV_ID_LWM2M_FOTA_REBOOT_FLAG     0xB055

#define NV_ID_CUTOT_CONFIG               0xB056

#define NV_ID_CT_AUTH_CFG                0xB057
#define NV_ID_AUTO_REGISTER_CFG          0xB058

#define NV_ID_OC_CUSTOM_ID_0             0xB060
#define NV_ID_OC_CUSTOM_ID_1             0xB061
#define NV_ID_OC_CUSTOM_ID_2             0xB062
#define NV_ID_OC_CUSTOM_ID_3             0xB063
#define NV_ID_OC_CUSTOM_ID_4             0xB064

#define NV_ID_CTWING_FOTA_INFO           0xB065
#define NV_ID_CTWING_FOTA_FLAG           0xB066
#define NV_ID_UM_TTS_CIPHERTEXT_INFO     0xB070
#define NV_ID_OCAPP_COVER_CFG            0xB071

#define UM_LWM2M_ONENET_CONFIG           0xB100
#define UM_LWM2M_PSK                     0xB101
#define UM_LWM2M_OC_CONFIG               0xB102
#define FW_RECORD                        0xB103
#define UPGRADE_STATE                    0xB104
#define UPGRADE_RES                      0xB105
#define UPGRADE_URL                      0xB106
#define REBOOT_FLAG                      0xB107
#define UPGRADE_PLATFORM_TYPE            0xB108
#define FOTA_WATCHER                     0xB109
#define FOTA_FLASH_ERASE_FLAG            0xB10A
#define CM_LWM2M_CONFIG                  0xB10B
//#define NV_ID_NETLIGHT_LED               0xB10C
#define NV_ID_STATE_LED                  0xB10E
#define NV_ID_SLEEP_MODE                 0xB10F
/*############um end####################################*/
#endif /* __KEY_ID_H__ */
