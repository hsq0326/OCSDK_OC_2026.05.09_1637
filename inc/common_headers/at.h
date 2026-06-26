/**
 * Copyright (c) @CompanyNameMagicTag 2022-2022. All rights reserved. 
 *
 * Description: Provides at common service api header for customer 
 * Author: @CompanyNameTag 
 * History: 
 * 2022-09-02, Create file. 
 */

#ifndef AT_H
#define AT_H

#include <stdint.h>
#include <stdbool.h>
#include "at_config.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif /* __cplusplus */
#endif /* __cplusplus */

/**
 * @defgroup middleware_utils_at_custom Custom
 * @ingroup  middleware_utils_at
 * @{
 */

/* modified by unionman start */
#if defined(CFG_QI_POS_ENABLE)
#include "at_cmd_hayes.h"

/* ATV0 Response code. */
static inline const char* um_at_response_connect_code(void) {
    return (!um_atv_mode_get()) ? "1\r" : "\r\nCONNECT\r\n";
}

static inline const char* um_at_response_busy_code(void) {
    return (!um_atv_mode_get()) ? "7\r" : "\r\nBUSY\r\n";
}

static inline const char* um_at_response_aborting(void) {
    return (!um_atv_mode_get()) ? "4\r" : "\r\n+CME ERROR: 52\r\n";
}

static inline const char* um_at_response_error_code(void) {
    return (!um_atv_mode_get()) ? "4\r" : "\r\nERROR\r\n";
}

static inline const char* um_at_response_error_without_rn_code(void) {
    return (!um_atv_mode_get()) ? "4\r" : "ERROR";
}

/* qi_pos: always with \r*/
static inline const char* um_at_response_ok_code(void) {
    return (!um_atv_mode_get()) ? "0\r" : "\r\nOK\r\n";
}

static inline const char* um_at_response_ok_without_rn_code(void) {
    return (!um_atv_mode_get()) ? "0\r" : "OK";
}

#define AT_RESPONSE_CONNECTED           um_at_response_connect_code()
#define AT_RESPONSE_OK                  um_at_response_ok_code()
#define AT_RESPONSE_OK_WITHOUT_RN       um_at_response_ok_without_rn_code()
#define AT_RESPONSE_OK_CODE             "0\r"
#define AT_RESPONSE_ERROR               um_at_response_error_code()
#define AT_RESPONSE_ERROR_WITHOUT_RN    um_at_response_error_without_rn_code()
#define AT_RESPONSE_ERROR_CODE          "4\r"
#define AT_RESPONSE_BUSY                um_at_response_busy_code()
#define AT_RESPONSE_ABORTING            um_at_response_aborting()
#else
#define AT_RESPONSE_CONNECTED "\r\nCONNECT\r\n"
#define AT_RESPONSE_OK "\r\nOK\r\n"
#define AT_RESPONSE_OK_WITHOUT_RN "OK"
/*############um add####################################*/
#define AT_RESPONSE_OK_CODE "0\r\n"
/*############um end####################################*/
#define AT_RESPONSE_ERROR "\r\nERROR\r\n"
#define AT_RESPONSE_ERROR_WITHOUT_RN "ERROR"
#define AT_RESPONSE_BUSY "\r\nBUSY\r\n"
#define AT_RESPONSE_ABORTING "\r\n+CME ERROR: 52\r\n"
#endif  // modified by unionman end.

/* AT FLAG indicates the AT command feature. */
#define AT_FLAG_NONE                    0x0
#define AT_FLAG_ABORTABLE               0x10
#define AT_FLAG_LOG_RESTRICTED          0x20
#define AT_FLAG_NOT_BLOCK_URC           0x200
#define AT_FLAG_EQUAL_SIGN_OMITT        0x400

/**
 * @if Eng
 * @brief  Definition of AT error code.
 * @else
 * @brief  定义AT错误码。
 * @endif
 */
typedef enum {
    AT_RET_OK = 0,
    AT_RET_SYNTAX_ERROR,
    AT_RET_MALLOC_ERROR,
    AT_RET_MEM_API_ERROR,
    AT_RET_CHANNEL_PARA_ERROR,
    AT_RET_CHANNEL_NOT_INIT,
    AT_RET_CHANNEL_DATA_NULL,
    AT_RET_CMD_PARA_ERROR,
    AT_RET_CMD_FORMAT_ERROR,
    AT_RET_CMD_NO_MATCH,
    AT_RET_CMD_TYPE_ERROR,
    AT_RET_CMD_IN_PROGRESS_BLOCK,
    AT_RET_CMD_ATTR_NOT_ALLOW,
    AT_RET_PROC_CMD_FUNC_MISSING,
    AT_RET_PROC_READ_FUNC_MISSING,
    AT_RET_PROC_TEST_FUNC_MISSING,
    AT_RET_PROC_SET_FUNC_MISSING,
    AT_RET_PROC_WAIT_INTERACTIVITY,
    AT_RET_PROC_ABORT_CURRENT_COMMAND,
    AT_RET_PARSE_PARA_ERROR,
    AT_RET_PARSE_PARA_MISSING_ERROR,
    AT_RET_PROGRESS_BLOCK,
    AT_RET_TIMER_ERROR,
    AT_RET_ABORT_DELAY,
    AT_RET_PARAM_ERROR,
    /* The following error codes are added to adapt to the CME. */
    AT_RET_ERRNO_UNKNOWN,
    AT_RET_DISABLED_OPERATION,
    AT_RET_PROGRESS_ERROR,
    AT_RET_SIM_NOT_INSERTED,
    AT_RET_SIM_PIN_REQUIRED,
    AT_RET_SIM_PUK_REQUIRED,
    AT_RET_INCORRECT_PASSWORD,
    AT_RET_CMD_NOT_SUPPORTED,
    AT_RET_NO_NETWORK_SERVICE,
    AT_RET_IN_PROGRESS,
    AT_RET_ABORT_BY_USER,
    AT_RET_FLOW_CONTROL,
    AT_RET_UNSUPPORTED_QCI_VAULE,
    AT_RET_CID_ACTIVE,
    AT_RET_RADIO_TEST_STATE_ERROR,
    AT_RET_CID_INVALID,
    AT_RET_CID_NOT_ACTIVE,
    AT_RET_SECURITY_ERROR,
    AT_RET_DEACTIVE_LAST_ACTIVE_CID,
    AT_RET_CID_NOT_DEFINED,
    AT_RET_UART_PARITY_ERROR,
    AT_RET_UART_FRAME_ERROR,
    AT_RET_NOT_POWER_ON,
    AT_RET_DATA_SEQUENCE_REPEAT_ERROR,
    AT_RET_CMD_ABORT_ERROR,
    AT_RET_COMMAND_INTERRUPTED,
    AT_RET_CONFIGURATION_CONFLICTS,
    AT_RET_FOTA_UPDATING,
    AT_RET_INVALID_SOCKET,
    AT_RET_SIM_PIN_BLOCKED,
    AT_RET_SIM_PUK_BLOCKED,
    AT_RET_NOT_MIPI_MODULE,
    AT_RET_FILE_NOT_FOUND,
    AT_RET_CONDITIONS_OF_USE_NOT_SATISFIED,
    AT_RET_UART_BUFFER_ERROR,
    AT_RET_BACK_OFF,
    AT_RET_LWSIM_ERR_DEBUG_ENABLED,
    AT_RET_LWSIM_ERR_DATA_NOT_AVAILABLE,
    AT_RET_LWSIM_ERR_NO_PROFILE_LOADED,
    AT_RET_LWSIM_ERR_INVALID_KPUB_CI,
    AT_RET_LWSIM_ERR_INVALID_KPUB_DP,
    AT_RET_LWSIM_ERR_INVALID_E_KPUB_DP,
    AT_RET_LWSIM_ERR_MAC_FAILURE,
    AT_RET_LWSIM_ERR_EAGLE_LOCKED,
    AT_RET_LWSIM_ERR_PROFILE_ERROR,
    AT_RET_LWSIM_ERR_ATTEMPTS_EXCEEDED,
    AT_RET_CMD_NO_COMMAND_TO_ABORT,
    AT_RET_ERR_NOT_IDLE_MODE,
    AT_RET_SIM_LOCKED,
    AT_RET_NOT_IN_MIN_STATE,
    AT_RET_PDP_TYPE_MISMATCH,
    AT_RET_NO_FREE_SOCKET,
    AT_RET_PORT_NUM_CONFLICT,
    AT_RET_SLIDING_WINDOW_FULL,
    AT_RET_CID_CONFLICT,
    AT_RET_UART_FLOW_XOFF,
    AT_RET_RESTORE_NOT_PREPARED,
    AT_RET_PS_DATA_OFF,
    AT_RET_SMS_UNASSIGNED_UNALLOCATED_NUMBER,
    AT_RET_SMS_OPERATOR_DETERMINED_BARRING,
    AT_RET_SMS_CALL_BARRED,
    AT_RET_SMS_SHORT_MESSAGE_TRANSFER_REJECTED,
    AT_RET_SMS_RESERVED,
    AT_RET_SMS_DESTINATION_OUT_OF_SERVICE,
    AT_RET_SMS_UNIDENTIFIED_SUBSCRIBER,
    AT_RET_SMS_FACILITY_REJECTED,
    AT_RET_SMS_UNKNOWN_SUBSCRIBER,
    AT_RET_SMS_NETWORK_OUT_OF_ORDER,
    AT_RET_SMS_TEMPORARY_FAILURE,
    AT_RET_SMS_CONGESTION,
    AT_RET_SMS_RESOURCES_UNAVAILABLE,
    AT_RET_SMS_REQUESTED_FACILITY_NOT_SUBSCRIBED,
    AT_RET_SMS_REQUESTED_FACILITY_NOT_IMPLEMENTED,
    AT_RET_SMS_INVALID_SHORT_MESSAGE_TRANSFER_REFERENCE_VALUE,
    AT_RET_SMS_SEMANTICALLY_INCORRECT_MESSAGE,
    AT_RET_SMS_INVALID_MANDATORY_INFORMATION,
    AT_RET_SMS_MESSAGE_TYPE_NON_EXISTENT_OR_NOT_IMPLEMENTED,
    AT_RET_SMS_MESSAGE_NOT_COMPATIBLE_WITH_PROTOCOL_STATE,
    AT_RET_SMS_IE_NON_EXISTENT_OR_NOT_IMPLEMENTED,
    AT_RET_SMS_PROTOCOL_ERROR,
    AT_RET_SMS_INTERWORKING,
    AT_RET_SMS_TELEMATIC_INTERWORKING_NOT_SUPPORTED,
    AT_RET_SMS_TYPE0_NOT_SUPPORTED,
    AT_RET_SMS_CANNOT_REPLACE_SHORT_MESSAGE,
    AT_RET_SMS_UNSPECIFIED_TP_PID_ERROR,
    AT_RET_SMS_DATA_CODING_SCHEME_ALPHABET_NOT_SUPPORTED,
    AT_RET_SMS_MESSAGE_CLASS_NOT_SUPPORTED,
    AT_RET_SMS_UNSPECIFIED_TPDCS_ERROR,
    AT_RET_SMS_COMMAND_CANNOT_BE_ACTIONED,
    AT_RET_SMS_COMMAND_UNSUPPORTED,
    AT_RET_SMS_UNSPECIFIED_TPCOMMAND_ERROR,
    AT_RET_SMS_TPDU_NOT_SUPPORTED,
    AT_RET_SMS_SC_BUSY,
    AT_RET_SMS_NO_SC_SUBSCRIPTION,
    AT_RET_SMS_SC_SYSTEM_FAILURE,
    AT_RET_SMS_INVALID_SME_ADDRESS,
    AT_RET_SMS_DESTINATION_SME_BARRED,
    AT_RET_SMS_SM_REJECTEDDUPLICATE_SM,
    AT_RET_SMS_TPVPF_NOT_SUPPORTED,
    AT_RET_SMS_TPVP_NOT_SUPPORTED,
    AT_RET_SMS_SIM_SMS_STORAGE_FULL,
    AT_RET_SMS_NO_SMS_STORAGE_CAPABILITY_IN_SIM,
    AT_RET_SMS_ERROR_IN_MS,
    AT_RET_SMS_MEMORY_CAPACITY_EXCEEDED,
    AT_RET_SMS_SIM_APPLICATION_TOOLKIT_BUSY,
    AT_RET_SMS_SIM_DATA_DOWNLOAD_ERROR,
    AT_RET_SMS_UNSPECIFIED_ERROR_CAUSE,
    AT_RET_SMS_ME_FAILURE,
    AT_RET_SMS_OPERATION_NOT_ALLOWED,
    AT_RET_SMS_OPERATION_NOT_SUPPORTED,
    AT_RET_SMS_INVALID_PDU_MODE_PARAMETER,
    AT_RET_SMS_INVALID_TEXT_MODE_PARAMETER,
    AT_RET_SMS_U_SIM_NOT_INSERTED,
    AT_RET_SMS_U_SIM_PIN_REQUIRED,
    AT_RET_SMS_PH_U_SIM_PIN_REQUIRED,
    AT_RET_SMS_U_SIM_FAILURE,
    AT_RET_SMS_U_SIM_BUSY,
    AT_RET_SMS_U_SIM_WRONG,
    AT_RET_SMS_U_SIM_PUK_REQUIRED,
    AT_RET_SMS_U_SIM_PIN2_REQUIRED,
    AT_RET_SMS_U_SIM_PUK2_REQUIRED,
    AT_RET_SMS_MEMORY_ERROR,
    AT_RET_SMS_INVALID_MEMORY_INDEX,
    AT_RET_SMS_MEMORY_FULL,
    AT_RET_SMS_SMSC_ADDRESS_UNKNOWN,
    AT_RET_SMS_NO_NETWORK_SERVICE,
    AT_RET_SMS_NETWORK_TIMEOUT,
    AT_RET_SMS_NO_CNMA_ACKNOWLEDGEMENT_EXPECTED,
    AT_RET_SMS_UNKNOWN_ERROR,
    AT_RET_PPP_DIAL_CONNECT,
    AT_RET_SIM_CARD_SELECT_ERROR,
    AT_RET_SIM_CARD_SEL_NV_ERROR,
    AT_RET_TSENSOR_INIT_ERROR,
    AT_RET_TSENSOR_MEAS_TEMP_ERROR,
    AT_RET_INTERNAL_ERROR,
    AT_RET_NET_SUSPEND_ERROR,
    AT_RET_BANDWIDTH_WRITE_NV_ERROR,
    AT_RET_LFS_TRAVERSE_FAIL,
    AT_RET_FLASH_TASK_FULL_ERROR,
    AT_RET_SIM_FAILURE,
//add by unionman start
    AT_RET_NO_RESPOND,

    // China Mobile lwm2m error code
    AT_RET_CIS_UNKNOWN_ERROR,
    AT_RET_CIS_SYNTAX_ERROR,
    AT_RET_CIS_DEVICE_NOT_LOGGED_OR_LOGGED,
    AT_RET_CIS_OPERATION_NOT_ALLOWED,
    AT_RET_CIS_UPLINK_BUSY,
    AT_RET_CIS_RESOURCE_OPERATION_ERROR,

    AT_RET_FTP_UNKNOWN_ERROR,
    AT_RET_FTP_NOT_RUNNING,
    AT_RET_FTP_ALREADY_RUNNING,
    AT_RET_FTP_CONNECT_ERROR,
    AT_ERR_FTP_DISCONNECT_ERROR,

    // Directory operation errors
    AT_RET_FTP_CHANGE_DIR_ERROR,
    AT_RET_FTP_GET_CWD_ERROR,
    AT_RET_FTP_MKDIR_ERROR,
    AT_RET_FTP_LIST_ERROR,
    AT_RET_FTP_DELETE_ERROR,
    AT_RET_FTP_RENAME_ERROR,

    // File transfer errors
    AT_RET_FTP_RETR_FILE_ERROR,
    AT_RET_FTP_STOR_FILE_ERROR,
    AT_RET_FTP_APPE_FILE_ERROR,
    AT_RET_FTP_INVALID_PARAM,
//add by unionman end

    // file system error code
    AT_RET_FILE_SYSTEM_ERROR,
    AT_RET_FILE_NOT_EXIST,
    AT_RET_FILE_ALREADY_EXISTS,
    AT_RET_FILE_SIZE_EXCEEDED,
    AT_RET_FILE_OPEN_LIMIT,
    AT_RET_FILE_OPEN_FAILED,
    AT_RET_FILE_ALREADY_OPENED,
    AT_RET_FILE_WRITE_FAILED,
    AT_RET_FILE_READ_FAILED,
    AT_RET_FILE_READ_ONLY,
    AT_RET_FILE_INVALID_HANDLE,
    AT_RET_FILE_DELETE_FAILED,
    AT_RET_FILE_ENUMERATE_FAILED,
    AT_RET_FILE_DISK_FULL,
    AT_RET_FILE_OPERATION_TIMEOUT,
    //file system error end

    //SSL/TLS/DTLS ret code
    AT_RET_SSL_UNKNOWN_ERROR,
    AT_RET_SSL_INIT_RESOURCE_ERROR,
    AT_RET_SSL_SERVER_CERT_ERROR,
    AT_RET_SSL_NEGOTIATE_TIMEOUT,
    AT_RET_SSL_NEGOTIATE_FAILED,
    AT_RET_CERTSKEYS_UNKNOWN_ERROR,
    AT_RET_CERTSKEYS_INVALID,
    AT_RET_CERTSKEYS_NOT_EXIST,
    AT_RET_CERTSKEYS_ALREADY_EXIST,
    AT_RET_CERTSKEYS_WRITE_ERROR,
    AT_RET_CERTSKEYS_WRITING,
    AT_RET_CERTSKEYS_READ_ERROR,
    AT_RET_CERTSKEYS_DELETE_ERROR,
    AT_RET_CERTSKEYS_TOO_LARGE,
    AT_RET_CERTSKEYS_LOAD_FAILED,

    AT_RET_MQTT_UNKNOWN_ERROR,
    AT_RET_MQTT_INVALID_PARAM,
    AT_RET_MQTT_NOT_CONNECTED,
    AT_RET_MQTT_CONNECTING,
    AT_RET_MQTT_ALREADY_CONNECTED,
    AT_RET_MQTT_NETWORK_ERROR,
    AT_RET_MQTT_STORAGE_ERROR,
    AT_RET_MQTT_STATE_ERROR,
    AT_RET_MQTT_DNS_ERROR,

    //HTTP ret code
    AT_RET_HTTP_UNKNOW_ERROR,
    AT_RET_HTTP_NO_IDLE_CLIENTS_ERROR,
    AT_RET_HTTP_CLIENT_NOT_CREATE_ERROR,
    AT_RET_HTTP_BUSY_ERROR,
    AT_RET_HTTP_URL_PARSE_ERROR,
    AT_RET_HTTP_SSL_NOT_ENABLED_ERROR,
    AT_RET_HTTP_CONNECT_FAILED_ERROR,
    AT_RET_HTTP_DATA_SEND_FAILED_ERROR,
    AT_RET_HTTP_OPEN_FILE_FAILED_ERROR,

    //LBS ret code
    AT_RET_LBS_NETWORK_ABNORMAL_ERROR,
    AT_RET_LBS_APIKEY_CONFIGURATION_ERROR,
    AT_RET_LBS_UNKNOW_ERROR,
    AT_RET_LBS_PARAM_ERROR,
    AT_RET_LBS_BUSY_ERROR,
    AT_RET_LBS_TIMEOUT_ERROR,
    AT_RET_LBS_REQUEST_ERROR,
    AT_RET_LBS_RESULT_ERROR,
    AT_RET_LBS_IMEI_INVALID,

    AT_RET_POS_FILE_INVALID_INPUT,
    AT_RET_POS_FILE_LARGER_SIZE,
    AT_RET_POS_FILE_READ_ZERO_BYTE,
    AT_RET_POS_FILE_DRIVE_FULL,
    AT_RET_POS_FILE_NOT_FOUND,
    AT_RET_POS_FILE_INVALID_FILENAME,
    AT_RET_POS_FILE_FILE_ALREADY,
    AT_RET_POS_FILE_WRITE_FAIL,
    AT_RET_POS_FILE_OPEN_FAIL,
    AT_RET_POS_FILE_READ_FAIL,
    AT_RET_POS_FILE_OPEN_MAX,
    AT_RET_POS_FILE_READ_ONLY,
    AT_RET_POS_FILE_INVLALID_HANDLE,
    AT_RET_POS_FILE_LIST_FAIL,
    AT_RET_POS_FILE_DEL_FAIL,
    AT_RET_POS_FILE_GET_DISK_FAIL,
    AT_RET_POS_FILE_NO_FREE_SPACE,
    AT_RET_POS_FILE_TIMEOUT,
    AT_RET_POS_FILE_MORE_LARGE,
    AT_RET_POS_FILE_SYNTAX_ERROR,
    AT_RET_POS_FILE_ALREADY_OPENED,

    AT_RET_POS_HTTP_UNKONW_ERROR,
    AT_RET_POS_HTTP_TIMEOUT,
    AT_RET_POS_HTTP_BUSY,
    AT_RET_POS_HTTP_NO_GETORPOST_REQ,
    AT_RET_POS_HTTP_NET_BUSY,
    AT_RET_POS_HTTP_NET_OPEN_FAILED,
    AT_RET_POS_HTTP_NET_NO_CONFIG,
    AT_RET_POS_HTTP_NET_DEACTIVATED,
    AT_RET_POS_HTTP_NET_ERROR,
    AT_RET_POS_HTTP_URL_ERROR,
    AT_RET_POS_HTTP_EMPTY_URL,
    AT_RET_POS_HTTP_IP_ADDR_ERROR,
    AT_RET_POS_HTTP_DNS_ERROR,
    AT_RET_POS_HTTP_SOCKET_CREATE_ERROR,
    AT_RET_POS_HTTP_SOCKET_CONNECT_ERROR,
    AT_RET_POS_HTTP_SOCKET_READ_ERROR,
    AT_RET_POS_HTTP_SOCKET_WRITE_ERROR,
    AT_RET_POS_HTTP_SOCKET_CLOSE,
    AT_RET_POS_HTTP_DATA_ENCODE_ERROR,
    AT_RET_POS_HTTP_DATA_DECODE_ERROR,
    AT_RET_POS_HTTP_READ_TIMEOUT,
    AT_RET_POS_HTTP_RESPONSE_FAILED,
    AT_RET_POS_INPUT_TIMEOUT,
    AT_RET_POS_DATA_WAIT_TIMEOUT,
    AT_RET_POS_HTTP_WAIT_RESPONSE_TIMEOUT,
    AT_RET_POS_MALLOC_ERROR,
    AT_RET_POS_INVALID_PARAM
} at_ret_t;

typedef struct {
    uint16_t err;
    at_ret_t cause;
} at_ret_cme_err_map_t;

static const at_ret_cme_err_map_t g_at_cmee_errno_table[] = {
    /* General Errors */
    {3, AT_RET_DISABLED_OPERATION},     /* operation not allowed */
    {4, AT_RET_PROGRESS_ERROR},         /* operation not supported */
    {4, AT_RET_PROGRESS_BLOCK},         /* operation not supported */
    {4, AT_RET_PROC_ABORT_CURRENT_COMMAND}, /* operation not supported */
    {4, AT_RET_CHANNEL_NOT_INIT},         /* operation not supported */
    {4, AT_RET_TIMER_ERROR},         /* operation not supported */
    {4, AT_RET_ABORT_DELAY},         /* operation not supported */
    {10, AT_RET_SIM_NOT_INSERTED},      /* SIM not inserted. */
    {11, AT_RET_SIM_PIN_REQUIRED},      /* Need to enter PIN. */
    {12, AT_RET_SIM_PUK_REQUIRED},      /* SIM PUK required. */
    {13, AT_RET_SIM_FAILURE},           /* SIM failure. */
    {16, AT_RET_INCORRECT_PASSWORD},    /* incorrect password. */
    {22, AT_RET_CMD_NOT_SUPPORTED},     /* AT cmd not found in table, not supported */
    {22, AT_RET_CMD_NO_MATCH},           /* AT cmd not found in table, not supported */
    {23, AT_RET_MALLOC_ERROR},          /* memory failure */
    {23, AT_RET_MEM_API_ERROR},         /* memory failure */
    {30, AT_RET_NO_NETWORK_SERVICE},    /* no network servise */
    {50, AT_RET_CMD_TYPE_ERROR},         /* AT cmd type not supported */
    {50, AT_RET_PROC_CMD_FUNC_MISSING},  /* AT cmd not found exec func */
    {50, AT_RET_PROC_READ_FUNC_MISSING}, /* AT cmd not found read func */
    {50, AT_RET_PROC_TEST_FUNC_MISSING}, /* AT cmd not found test func */
    {50, AT_RET_PROC_SET_FUNC_MISSING},  /* AT cmd not found set func */
    {50, AT_RET_CMD_PARA_ERROR},        /* Incorrect parameters */
    {50, AT_RET_SYNTAX_ERROR},          /* Incorrect parameters */
    {50, AT_RET_CHANNEL_PARA_ERROR},    /* Incorrect parameters */
    {50, AT_RET_CMD_FORMAT_ERROR},      /* Incorrect parameters */
    {50, AT_RET_CMD_ATTR_NOT_ALLOW},    /* Incorrect parameters */
    {50, AT_RET_CHANNEL_DATA_NULL},     /* Incorrect parameters */
    {50, AT_RET_PARSE_PARA_ERROR},      /* Incorrect parameters */
    {50, AT_RET_PARAM_ERROR},           /* Incorrect parameters */
    {51, AT_RET_IN_PROGRESS},       /* command implemented but currently disabled */
    {52, AT_RET_ABORT_BY_USER},     /* command aborted by user */
    {100, AT_RET_ERRNO_UNKNOWN},     /* Unknowm error */
    //um add about lbs error
    {101, AT_RET_LBS_NETWORK_ABNORMAL_ERROR}, //network abnormal
    {102, AT_RET_LBS_APIKEY_CONFIGURATION_ERROR},//Apikey not configured
    {103, AT_RET_LBS_UNKNOW_ERROR},
    {104, AT_RET_LBS_PARAM_ERROR},
    {105, AT_RET_LBS_BUSY_ERROR},
    {106, AT_RET_LBS_TIMEOUT_ERROR},
    {107, AT_RET_LBS_REQUEST_ERROR},
    {108, AT_RET_LBS_RESULT_ERROR},
    {109, AT_RET_LBS_IMEI_INVALID},

    {159, AT_RET_FLOW_CONTROL},         /* Uplink Busy */
    {181, AT_RET_UNSUPPORTED_QCI_VAULE},     /* unsupported QCI value */
    {512, AT_RET_PARSE_PARA_MISSING_ERROR},       /* Required Parameter Not Configured */

    {514, AT_RET_INTERNAL_ERROR},       /* AT Cmd Internal Error. */
    {515, AT_RET_CID_ACTIVE},      /*  cid is active. */
    {516, AT_RET_RADIO_TEST_STATE_ERROR}, /* radio test state error */
    {517, AT_RET_CID_INVALID},           /* cid is invalid. */
    {518, AT_RET_CID_NOT_ACTIVE},        /* cid is not active. */

    {519, AT_RET_SECURITY_ERROR},    /* link security error. */

    {520, AT_RET_DEACTIVE_LAST_ACTIVE_CID},     /* deactive last active cid */
    {521, AT_RET_CID_NOT_DEFINED},              /* cid is not defined. */
    {522, AT_RET_UART_PARITY_ERROR},            /* at uart parity error. */
    {523, AT_RET_UART_FRAME_ERROR},             /* at uart frame error. */
    {524, AT_RET_NOT_POWER_ON},                 /* ue not power on */
    {525, AT_RET_DATA_SEQUENCE_REPEAT_ERROR},   /* sent data sequence repeat error */
    {526, AT_RET_CMD_ABORT_ERROR},              /* at command abort error */
    {527, AT_RET_COMMAND_INTERRUPTED},          /* command interrupted */
    {528, AT_RET_CONFIGURATION_CONFLICTS},      /* configuration conflicts */
    {529, AT_RET_FOTA_UPDATING},                /* FOTA is updating */
    {530, AT_RET_INVALID_SOCKET},               /* not the at allocated socket */
    {531, AT_RET_SIM_PIN_BLOCKED},              /* SIM PIN is blocked */
    {532, AT_RET_SIM_PUK_BLOCKED},              /* SIM PUK is blocked */
    {533, AT_RET_NOT_MIPI_MODULE},              /* Not mipi module */
    {534, AT_RET_FILE_NOT_FOUND},               /* file not found */
    {535, AT_RET_CONDITIONS_OF_USE_NOT_SATISFIED}, /* conditions of use not satisfied */
    {536, AT_RET_UART_BUFFER_ERROR},            /* at uart buffer error. */
    {537, AT_RET_BACK_OFF},                     /* Back off timer is running */
    {538, AT_RET_LWSIM_ERR_DEBUG_ENABLED}, /* debug still enabled, private keys may be accessible */
    {539, AT_RET_LWSIM_ERR_DATA_NOT_AVAILABLE}, /* requested LwSIM/Eagle Data not available */
    {540, AT_RET_LWSIM_ERR_NO_PROFILE_LOADED}, /* LwSIM/Eagle SIM profile not loaded */
    /* Eagle DP authentication failure due to KpubCI authentication failure */
    {541, AT_RET_LWSIM_ERR_INVALID_KPUB_CI},
    /* Eagle DP authentication failure due to KpubDP authentication failure */
    {542, AT_RET_LWSIM_ERR_INVALID_KPUB_DP},
    /* Eagle DP authentication failure due to eKpubDP authentication failure */
    {543, AT_RET_LWSIM_ERR_INVALID_E_KPUB_DP},
    {544, AT_RET_LWSIM_ERR_MAC_FAILURE},        /* Eagle profile invalid MAC */
    /* Eagle re-provisioning not supported and profile already loaded */
    {545, AT_RET_LWSIM_ERR_EAGLE_LOCKED},
    {546, AT_RET_LWSIM_ERR_PROFILE_ERROR},      /* Error parsing Eagle SIM profile data */
    /* Multiple failed attempts to load Eagle SIM profile data with DP authentication or MAC failures */
    {547, AT_RET_LWSIM_ERR_ATTEMPTS_EXCEEDED},
    {548, AT_RET_CMD_NO_COMMAND_TO_ABORT},      /* at command no command to abort */
    {549, AT_RET_ERR_NOT_IDLE_MODE},
    /* Fail related to Sim Lock */
    {550, AT_RET_SIM_LOCKED},                   /* Current imsi is blocked by sim lock */
    {551, AT_RET_NOT_IN_MIN_STATE},             /* ue not power off */
    {552, AT_RET_PDP_TYPE_MISMATCH},            /* pdp type mismatch */
    {553, AT_RET_NO_FREE_SOCKET},               /* all sockets are occupied. */
    {554, AT_RET_PORT_NUM_CONFLICT},            /* the port number is occupied */
    {555, AT_RET_SLIDING_WINDOW_FULL},          /* the sliding window is full */
    {556, AT_RET_CID_CONFLICT},                 /* the cid is occupied. */
    {557, AT_RET_UART_FLOW_XOFF},               /* the uart is flow xoff. */
    {558, AT_RET_RESTORE_NOT_PREPARED},         /* restore not prepared. */
    {559, AT_RET_PS_DATA_OFF},                  /* PS data has been switched off. */
    {560, AT_RET_SIM_CARD_SELECT_ERROR},        /* get/set sim select err. */
    {561, AT_RET_TSENSOR_INIT_ERROR},
    {562, AT_RET_TSENSOR_MEAS_TEMP_ERROR},
    {563, AT_RET_NET_SUSPEND_ERROR},
    {564, AT_RET_BANDWIDTH_WRITE_NV_ERROR},
    {565, AT_RET_LFS_TRAVERSE_FAIL},
    {566, AT_RET_FLASH_TASK_FULL_ERROR},
    {600, AT_RET_MQTT_UNKNOWN_ERROR},
    {601, AT_RET_MQTT_INVALID_PARAM},
    {602, AT_RET_MQTT_NOT_CONNECTED},
    {603, AT_RET_MQTT_CONNECTING},
    {604, AT_RET_MQTT_ALREADY_CONNECTED},
    {605, AT_RET_MQTT_NETWORK_ERROR},
    {606, AT_RET_MQTT_STORAGE_ERROR},
    {607, AT_RET_MQTT_STATE_ERROR},
    {608, AT_RET_MQTT_DNS_ERROR},
    //ml307b about http ret code start
    {650, AT_RET_HTTP_UNKNOW_ERROR},
    {651, AT_RET_HTTP_NO_IDLE_CLIENTS_ERROR},
    {652, AT_RET_HTTP_CLIENT_NOT_CREATE_ERROR},
    {653, AT_RET_HTTP_BUSY_ERROR},
    {654, AT_RET_HTTP_URL_PARSE_ERROR},
    {655, AT_RET_HTTP_SSL_NOT_ENABLED_ERROR},
    {656, AT_RET_HTTP_CONNECT_FAILED_ERROR},
    {657, AT_RET_HTTP_DATA_SEND_FAILED_ERROR},
    {658, AT_RET_HTTP_OPEN_FILE_FAILED_ERROR},
    //qhttp ret code
    {701, AT_RET_POS_HTTP_UNKONW_ERROR},
    {702, AT_RET_POS_HTTP_TIMEOUT},
    {703, AT_RET_POS_HTTP_BUSY},
    {705, AT_RET_POS_HTTP_NO_GETORPOST_REQ},
    {706, AT_RET_POS_HTTP_NET_BUSY},
    {707, AT_RET_POS_HTTP_NET_OPEN_FAILED},
    {708, AT_RET_POS_HTTP_NET_NO_CONFIG},
    {709, AT_RET_POS_HTTP_NET_DEACTIVATED},
    {710, AT_RET_POS_HTTP_NET_ERROR},
    {711, AT_RET_POS_HTTP_URL_ERROR},
    {712, AT_RET_POS_HTTP_EMPTY_URL},
    {713, AT_RET_POS_HTTP_IP_ADDR_ERROR},
    {714, AT_RET_POS_HTTP_DNS_ERROR},
    {715, AT_RET_POS_HTTP_SOCKET_CREATE_ERROR},
    {716, AT_RET_POS_HTTP_SOCKET_CONNECT_ERROR},
    {717, AT_RET_POS_HTTP_SOCKET_READ_ERROR},
    {718, AT_RET_POS_HTTP_SOCKET_WRITE_ERROR},
    {719, AT_RET_POS_HTTP_SOCKET_CLOSE},
    {720, AT_RET_POS_HTTP_DATA_ENCODE_ERROR},
    {721, AT_RET_POS_HTTP_DATA_DECODE_ERROR},
    {722, AT_RET_POS_HTTP_READ_TIMEOUT},
    {723, AT_RET_POS_HTTP_RESPONSE_FAILED},
    {726, AT_RET_POS_INPUT_TIMEOUT},
    {727, AT_RET_POS_DATA_WAIT_TIMEOUT},
    {728, AT_RET_POS_HTTP_WAIT_RESPONSE_TIMEOUT},
    {729, AT_RET_POS_MALLOC_ERROR},
    {730, AT_RET_POS_INVALID_PARAM},
    //ml307b about ssl ret code start
    {750, AT_RET_SSL_UNKNOWN_ERROR},          /* SSL/TLS/DTLS unknown error */
    {751, AT_RET_SSL_INIT_RESOURCE_ERROR},    /* SSL/TLS/DTLS initialization resource error */
    {752, AT_RET_SSL_SERVER_CERT_ERROR},      /* SSL/TLS/DTLS server certificate verification failed */
    {753, AT_RET_SSL_NEGOTIATE_TIMEOUT},      /* SSL/TLS/DTLS negotiation timeout */
    {754, AT_RET_SSL_NEGOTIATE_FAILED},       /* SSL/TLS/DTLS negotiation failed */
    {760, AT_RET_CERTSKEYS_UNKNOWN_ERROR},    /* CERTS/KEYS unknown error */
    {761, AT_RET_CERTSKEYS_INVALID},          /* CERTS/KEYS invalid (format/content error) */
    {762, AT_RET_CERTSKEYS_NOT_EXIST},        /* CERTS/KEYS do not exist */
    {763, AT_RET_CERTSKEYS_ALREADY_EXIST},    /* CERTS/KEYS already exist with the same name */
    {764, AT_RET_CERTSKEYS_WRITE_ERROR},      /* CERTS/KEYS write error */
    {765, AT_RET_CERTSKEYS_WRITING},          /* Other CERTS/KEYS are being written */
    {766, AT_RET_CERTSKEYS_READ_ERROR},       /* CERTS/KEYS read error */
    {767, AT_RET_CERTSKEYS_DELETE_ERROR},     /* CERTS/KEYS delete error */
    {768, AT_RET_CERTSKEYS_TOO_LARGE},        /* CERTS/KEYS are too large */
    {769, AT_RET_CERTSKEYS_LOAD_FAILED},       /* CERTS/KEYS load failed */
    //ml307b about ssl ret code end
    {800, AT_RET_FTP_UNKNOWN_ERROR},        /* FTP unknown error*/
    {801, AT_RET_FTP_NOT_RUNNING},          /* FTP service not running*/
    {802, AT_RET_FTP_ALREADY_RUNNING},      /* FTP service already running*/
    {803, AT_RET_FTP_CONNECT_ERROR},        /* Connection request error*/
    {804, AT_ERR_FTP_DISCONNECT_ERROR},     /* Disconnect request error*/
    {805, AT_RET_FTP_CHANGE_DIR_ERROR},     /* Change directory error*/
    {806, AT_RET_FTP_GET_CWD_ERROR},        /* Get current directory error*/
    {807, AT_RET_FTP_MKDIR_ERROR},          /* Create directory error*/
    {808, AT_RET_FTP_LIST_ERROR},           /* List error*/
    {809, AT_RET_FTP_DELETE_ERROR},         /* Delete error*/
    {810, AT_RET_FTP_RENAME_ERROR},         /* Rename error*/
    {811, AT_RET_FTP_RETR_FILE_ERROR},       /* Get file error*/
    {812, AT_RET_FTP_STOR_FILE_ERROR},      /* Overwrite error*/
    {813, AT_RET_FTP_APPE_FILE_ERROR},       /* Upload file error*/
    {50, AT_RET_FTP_INVALID_PARAM},       /* Upload file error*/

    {1050, AT_RET_FILE_SYSTEM_ERROR},        /*file system inside error*/
    {1051, AT_RET_FILE_NOT_EXIST},           /*file not found*/
    {1052, AT_RET_FILE_ALREADY_EXISTS},      /*file already exists*/
    {1053, AT_RET_FILE_SIZE_EXCEEDED},       /*file size too large*/
    {1054, AT_RET_FILE_OPEN_LIMIT},          /*file open limit */
    {1055, AT_RET_FILE_OPEN_FAILED},         /*file open fail */
    {1056, AT_RET_FILE_ALREADY_OPENED},      /*file already open*/
    {1057, AT_RET_FILE_WRITE_FAILED},        /*file write fail*/
    {1058, AT_RET_FILE_READ_FAILED},         /*file read fail*/
    {1059, AT_RET_FILE_READ_ONLY},           /*file only read*/
    {1060, AT_RET_FILE_INVALID_HANDLE},      /*file handle invaild*/
    {1061, AT_RET_FILE_DELETE_FAILED},       /*file delete error*/
    {1062, AT_RET_FILE_ENUMERATE_FAILED},    /*file enum error*/
    {1063, AT_RET_FILE_DISK_FULL},           /*file system no free space */
    {1064, AT_RET_FILE_OPERATION_TIMEOUT},   /*file system operation timeout */
    {400,AT_RET_POS_FILE_INVALID_INPUT},     /*Invalid input value*/
    {401,AT_RET_POS_FILE_LARGER_SIZE},       /*Larger than the size of the file*/
    {402,AT_RET_POS_FILE_READ_ZERO_BYTE},    /*Read zero byte*/
    {403,AT_RET_POS_FILE_DRIVE_FULL},        /*Drive full*/
    {405,AT_RET_POS_FILE_NOT_FOUND},         /*File not found*/
    {406,AT_RET_POS_FILE_INVALID_FILENAME},     /*Invalid file name*/
    {407,AT_RET_POS_FILE_FILE_ALREADY},     /*File already exists*/
    {409,AT_RET_POS_FILE_WRITE_FAIL},       /*Fail to write the file*/
    {410,AT_RET_POS_FILE_OPEN_FAIL},        /*Fail to open the file*/
    {411,AT_RET_POS_FILE_READ_FAIL},        /*Fail to read the file*/
    {413,AT_RET_POS_FILE_OPEN_MAX},         /*Reach the max. number of files allowed to be opened*/
    {414,AT_RET_POS_FILE_READ_ONLY},        /*The file read-only*/
    {416,AT_RET_POS_FILE_INVLALID_HANDLE},  /*Invalid file descriptor*/
    {417,AT_RET_POS_FILE_LIST_FAIL},        /*Fail to list the file*/
    {418,AT_RET_POS_FILE_DEL_FAIL},         /*Fail to delete the file*/
    {419,AT_RET_POS_FILE_GET_DISK_FAIL},    /*Fail to get disk info*/
    {420,AT_RET_POS_FILE_NO_FREE_SPACE},    /*No space*/
    {421,AT_RET_POS_FILE_TIMEOUT},          /*timeout*/
    {423,AT_RET_POS_FILE_MORE_LARGE},        /*size out*/
    {425,AT_RET_POS_FILE_SYNTAX_ERROR},     /*invalid error*/
    {426,AT_RET_POS_FILE_ALREADY_OPENED},   /*open out*/
};

static const at_ret_cme_err_map_t g_at_cms_errno_table[] = {
    /* SMS Errors */
    {1, AT_RET_SMS_UNASSIGNED_UNALLOCATED_NUMBER},
    {8, AT_RET_SMS_OPERATOR_DETERMINED_BARRING},
    {10, AT_RET_SMS_CALL_BARRED},
    {11, AT_RET_SMS_RESERVED},
    {21, AT_RET_SMS_SHORT_MESSAGE_TRANSFER_REJECTED},
    {27, AT_RET_SMS_DESTINATION_OUT_OF_SERVICE},
    {28, AT_RET_SMS_UNIDENTIFIED_SUBSCRIBER},
    {29, AT_RET_SMS_FACILITY_REJECTED},
    {30, AT_RET_SMS_UNKNOWN_SUBSCRIBER},
    {38, AT_RET_SMS_NETWORK_OUT_OF_ORDER},
    {41, AT_RET_SMS_TEMPORARY_FAILURE},
    {42, AT_RET_SMS_CONGESTION},
    {47, AT_RET_SMS_RESOURCES_UNAVAILABLE},
    {50, AT_RET_SMS_REQUESTED_FACILITY_NOT_SUBSCRIBED},
    {69, AT_RET_SMS_REQUESTED_FACILITY_NOT_IMPLEMENTED},
    {81, AT_RET_SMS_INVALID_SHORT_MESSAGE_TRANSFER_REFERENCE_VALUE},
    {95, AT_RET_SMS_SEMANTICALLY_INCORRECT_MESSAGE},
    {96, AT_RET_SMS_INVALID_MANDATORY_INFORMATION},
    {97, AT_RET_SMS_MESSAGE_TYPE_NON_EXISTENT_OR_NOT_IMPLEMENTED},
    {98, AT_RET_SMS_MESSAGE_NOT_COMPATIBLE_WITH_PROTOCOL_STATE},
    {99, AT_RET_SMS_IE_NON_EXISTENT_OR_NOT_IMPLEMENTED},
    {111, AT_RET_SMS_PROTOCOL_ERROR},
    {127, AT_RET_SMS_INTERWORKING},
    {128, AT_RET_SMS_TELEMATIC_INTERWORKING_NOT_SUPPORTED},
    {129, AT_RET_SMS_TYPE0_NOT_SUPPORTED},
    {130, AT_RET_SMS_CANNOT_REPLACE_SHORT_MESSAGE},
    {143, AT_RET_SMS_UNSPECIFIED_TP_PID_ERROR},
    {144, AT_RET_SMS_DATA_CODING_SCHEME_ALPHABET_NOT_SUPPORTED},
    {145, AT_RET_SMS_MESSAGE_CLASS_NOT_SUPPORTED},
    {159, AT_RET_SMS_UNSPECIFIED_TPDCS_ERROR},
    {160, AT_RET_SMS_COMMAND_CANNOT_BE_ACTIONED},
    {161, AT_RET_SMS_COMMAND_UNSUPPORTED},
    {175, AT_RET_SMS_UNSPECIFIED_TPCOMMAND_ERROR},
    {176, AT_RET_SMS_TPDU_NOT_SUPPORTED},
    {192, AT_RET_SMS_SC_BUSY},
    {193, AT_RET_SMS_NO_SC_SUBSCRIPTION},
    {194, AT_RET_SMS_SC_SYSTEM_FAILURE},
    {195, AT_RET_SMS_INVALID_SME_ADDRESS},
    {196, AT_RET_SMS_DESTINATION_SME_BARRED},
    {197, AT_RET_SMS_SM_REJECTEDDUPLICATE_SM},
    {198, AT_RET_SMS_TPVPF_NOT_SUPPORTED},
    {199, AT_RET_SMS_TPVP_NOT_SUPPORTED},
    {208, AT_RET_SMS_SIM_SMS_STORAGE_FULL},
    {209, AT_RET_SMS_NO_SMS_STORAGE_CAPABILITY_IN_SIM},
    {210, AT_RET_SMS_ERROR_IN_MS},
    {211, AT_RET_SMS_MEMORY_CAPACITY_EXCEEDED},
    {212, AT_RET_SMS_SIM_APPLICATION_TOOLKIT_BUSY},
    {213, AT_RET_SMS_SIM_DATA_DOWNLOAD_ERROR},
    {255, AT_RET_SMS_UNSPECIFIED_ERROR_CAUSE},
    {300, AT_RET_SMS_ME_FAILURE},
    {302, AT_RET_SMS_OPERATION_NOT_ALLOWED},            /* operation not allowed */
    {303, AT_RET_SMS_OPERATION_NOT_SUPPORTED},          /* operation not supported */
    {304, AT_RET_SMS_INVALID_PDU_MODE_PARAMETER},       /* PDU PARAM INVALID */
    {305, AT_RET_SMS_INVALID_TEXT_MODE_PARAMETER},      /* TEXT PARAM INVALID */
    {310, AT_RET_SMS_U_SIM_NOT_INSERTED},               /* (U)SIM not inserted */
    {311, AT_RET_SMS_U_SIM_PIN_REQUIRED},               /* (U)SIM PIN required */
    {312, AT_RET_SMS_PH_U_SIM_PIN_REQUIRED},            /* PH-(U)SIM PIN required */
    {313, AT_RET_SMS_U_SIM_FAILURE},                    /* (U)SIM failure */
    {314, AT_RET_SMS_U_SIM_BUSY},                       /* (U)SIM busy */
    {315, AT_RET_SMS_U_SIM_WRONG},                      /* (U)SIM wrong */
    {316, AT_RET_SMS_U_SIM_PUK_REQUIRED},               /* (U)SIM PUK required */
    {317, AT_RET_SMS_U_SIM_PIN2_REQUIRED},              /* (U)SIM PIN2 required */
    {318, AT_RET_SMS_U_SIM_PUK2_REQUIRED},              /* (U)SIM PUK2 required */
    {320, AT_RET_SMS_MEMORY_ERROR},                     /* memory failure */
    {321, AT_RET_SMS_INVALID_MEMORY_INDEX},             /* invalid memory index */
    {322, AT_RET_SMS_MEMORY_FULL},                      /* memory full */
    {330, AT_RET_SMS_SMSC_ADDRESS_UNKNOWN},             /* smsc address unknown */
    {331, AT_RET_SMS_NO_NETWORK_SERVICE},               /* no network service */
    {332, AT_RET_SMS_NETWORK_TIMEOUT},                  /* network timeout */
    {340, AT_RET_SMS_NO_CNMA_ACKNOWLEDGEMENT_EXPECTED}, /* no +CNMA acknowledgement expected */
    {500, AT_RET_SMS_UNKNOWN_ERROR},                    /* unknown error */
};

// add by uninoman start
static const at_ret_cme_err_map_t g_at_cis_errno_table[] = {
    /* CIS Errors */
    {100, AT_RET_CIS_UNKNOWN_ERROR},
    {601, AT_RET_CIS_SYNTAX_ERROR},
    {602, AT_RET_CIS_DEVICE_NOT_LOGGED_OR_LOGGED},
    {651, AT_RET_CIS_OPERATION_NOT_ALLOWED},
    {652, AT_RET_CIS_UPLINK_BUSY},
    {653, AT_RET_CIS_RESOURCE_OPERATION_ERROR},
};
// add by uninoman end

/**
 * @if Eng
 * @brief  Definition of AT command type.
 * @else
 * @brief  定义AT命令类型。
 * @endif
 */
typedef enum {
    AT_CMD_TYPE_CMD = 0x00,    /*!< AT execute command. "AT+TEST", for example. */
    AT_CMD_TYPE_SET,           /*!< AT set command. "AT+TEST=520", for example. */
    AT_CMD_TYPE_READ,          /*!< AT read command. "AT+TEST?", for example. */
    AT_CMD_TYPE_TEST,          /*!< AT test command. "AT+TEST=?", for example. */
#ifdef CONFIG_AT_SUPPORT_QUERY
    AT_CMD_TYPE_QUERY,         /*!< AT query command. "AT+TEST?=", for example. */
#endif
    AT_CMD_TYPE_ERROR
} at_cmd_type_t;

/**
 * @if Eng
 * @brief  Declare AT abort function type.
 * @param  [in]  arg AT command abort func input parameter.
 * @else
 * @brief  声明AT命令打断函数类型。
 * @param  [in]  arg AT命令打断函数入参。
 * @endif
 */
typedef at_ret_t(*at_abort_func_t)(void *arg);

/**
 * @if Eng
 * @brief  Declare AT interactivity function type.
 * @param  [in]  data AT command interactivity func input parameter. This parameter must be a string.
 * @param  [in]  len The length of at command interactivity func input parameter.
 * @else
 * @brief  声明AT命令交互函数类型。
 * @param  [in]  data AT命令交互函数上报参数。这个参数必须为字符串。
 * @param  [in]  len AT命令交互函数上报参数长度。
 * @endif
 */
typedef at_ret_t(*at_interactivity_func_t)(const char *data, uint32_t len);

/**
 * @if Eng
 * @brief  Declare AT interactivity function type.
 * @param  [in]  data AT command interactivity func input parameter. This parameter must be a string.
 * @param  [in]  len The length of at command interactivity func input parameter.
 * @else
 * @brief  声明AT命令交互函数类型。
 * @param  [in]  data AT命令交互函数上报参数。这个参数必须为字符串。
 * @param  [in]  len AT命令交互函数上报参数长度。
 * @param  [in]  channel_id 传入的at通道参数。
 * @endif
 */
typedef at_ret_t(*at_hdinteractivity_func_t)(const char *data, uint32_t len,uint32_t channel_id);

/**
 * @if Eng
 * @brief  Declare AT executing function type.
 * @else
 * @brief  声明AT命令执行函数类型。
 * @endif
 */
typedef at_ret_t(*at_cmd_func_t)(void);

/**
 * @if Eng
 * @brief  Declare AT setting function type.
 * @param  [in]  arg AT command set func input parameter.
 * @else
 * @brief  声明AT命令设置函数类型。
 * @param  [in]  arg AT命令设置函数入参。
 * @endif
 */
typedef at_ret_t(*at_set_func_t)(const void *arg);

/**
 * @if Eng
 * @brief  Declare AT reading function type.
 * @else
 * @brief  声明AT命令读函数类型。
 * @endif
 */
typedef at_ret_t(*at_read_func_t)(void);

/**
 * @if Eng
 * @brief  Declare AT test function type.
 * @else
 * @brief  声明AT命令测试函数类型。
 * @endif
 */
typedef at_ret_t(*at_test_func_t)(void);

#ifdef CONFIG_AT_SUPPORT_QUERY
/**
 * @if Eng
 * @brief  Declare AT query function type.
 * @param  [in]  arg AT command query func input parameter.
 * @else
 * @brief  声明AT命令查询函数类型。
 * @param  [in]  arg AT命令查询函数入参。
 * @endif
 */
typedef at_ret_t(*at_query_func_t)(const void *arg);
#endif

/**
 * @if Eng
 * @brief  Range checking syntax definition of integer.
 * @else
 * @brief  定义基于取值范围的整型校验语法。
 * @endif
 */
typedef struct {
    int32_t min_val;
    int32_t max_val;
} at_token_int_range_t;

/**
 * @if Eng
 * @brief  White list checking syntax definition of integer.
 * @else
 * @brief  定义基于白名单的整型校验语法。
 * @endif
 */
typedef struct {
    uint32_t num;
    const int32_t *values;
} at_token_int_list_t;

/**
 * @if Eng
 * @brief  Length checking syntax definition of string.
 * @else
 * @brief  定义基于长度的字符串校验语法。
 * @endif
 */
typedef struct {
    uint32_t max_length;
} at_token_string_t;

/**
 * @if Eng
 * @brief  White list checking syntax definition of string.
 * @else
 * @brief  定义基于白名单的字符串校验语法。
 * @endif
 */
typedef struct {
    uint32_t num;
    const uint8_t * const *values;
} at_token_string_values_t;

/**
 * @if Eng
 * @brief  Range checking syntax definition of binary string.
 * @else
 * @brief  定义基于范围值的二进制字符串校验语法。
 * @endif
 */
typedef struct {
    uint32_t max_value;
} at_token_bit_string_range_t;

/**
 * @if Eng
 * @brief  White list checking syntax definition of binary string.
 * @else
 * @brief  定义基于白名单二进制字符串校验语法。
 * @endif
 */
typedef struct {
    uint32_t num;
    const uint32_t *values;
} at_token_bit_string_list_t;

/**
 * @if Eng
 * @brief  Length checking syntax definition of hexadecimal string.
 * @else
 * @brief  定义基于长度的十六进制字符串校验语法。
 * @endif
 */
typedef struct {
    /** @if Eng  Record offset of a Identifies identification length field which record \n
     *           the data length after hexadecimal string conversion. \n
     *           The identification length field can be preset in advance or \n
     *           automatically generated through the AT_SYNTAX_ATTR_ADD_LENGTH attribute. \n
     *  @else    记录标识长度字段的偏移，标识长度字段用来存储十六进制字符串转换后的数据长度。该字段 \n
     *           可以预设也可以由 AT_SYNTAX_ATTR_ADD_LENGTH 属性新增。 \n
     *  @endif */
    uint32_t length_field_offset;
    uint32_t max_length;
} at_token_hex_string_t;

/**
 * @if Eng
 * @brief  Definition of AT command parameter type.
 * @else
 * @brief  定义AT命令参数类型。
 * @endif
 */
typedef enum {
    AT_SYNTAX_TYPE_INT,
    AT_SYNTAX_TYPE_STRING,
    AT_SYNTAX_TYPE_BIT_STRING,
    AT_SYNTAX_TYPE_OCTET_STRING,
    AT_SYNTAX_TYPE_BCD_STRING,
    AT_SYNTAX_TYPE_NUM
} at_syntax_type_t;

/**
 * @if Eng
 * @brief  Definition of AT command parameter verification attribute.
 * @else
 * @brief  定义AT命令参数校验属性。
 * @endif
 */
typedef enum {
    /** @if Eng  Identify that the parameter is invalid \n
     *  @else    标识该参数当前不支持。 \n
     *  @endif */
    AT_SYNTAX_ATTR_NOT_SUPPORTED        = 0x0001,
    /** @if Eng  Identify that the parameter is defaultable \n
     *  @else    标识该参数可缺省，为保证参数顺序，缺省时‘，’不可缺省。 \n
     *  @endif */
    AT_SYNTAX_ATTR_OPTIONAL             = 0x0002,
    /** @if Eng  The attribute identifies the verification method is minimum value verification \n
     *  @else    该属性标识校验方式为最小值校验。 \n
     *  @endif */
    AT_SYNTAX_ATTR_AT_MIN_VALUE         = 0x0004,
    /** @if Eng  The attribute identifies the verification method is maximum value verification \n
     *  @else    该属性标识校验方式为最大值校验。 \n
     *  @endif */
    AT_SYNTAX_ATTR_AT_MAX_VALUE         = 0x0008,
    /** @if Eng  The attribute identifies the verification method is white list \n
     *  @else    该属性标识校验方式为白名单校验。 \n
     *  @endif */
    AT_SYNTAX_ATTR_LIST_VALUE           = 0x0010,
    /** @if Eng  The attribute identifies the verification method is length verification \n
     *  @else    该属性标识校验方式为长度校验。 \n
     *  @endif */
    AT_SYNTAX_ATTR_MAX_LENGTH           = 0x0020,
    /** @if Eng  This attribute indicates that the length field of this parameter is added for this parameter \n
     *  @else    该属性标识为该参数新增此参数的长度字段。 \n
     *  @endif */
    AT_SYNTAX_ATTR_ADD_LENGTH           = 0x0040,
    /** @if Eng  This attribute is used for strings. Identification string parameter is of mixed case type \n
     *  @else    该参数用于字符串，标识字符串支持大小写混合。 \n
     *  @endif */
    AT_SYNTAX_ATTR_FIX_CASE             = 0x0080,
    /** @if Eng  Identifies that the parameter has a preset length field \n
     *  @else    该属性标识该参数已预设长度字段。 \n
     *  @endif */
    AT_SYNTAX_ATTR_LENGTH_FIELD         = 0x0100,
    /** @if Eng  Identifies that the parameter has a preset length field \n
     *  @else    该属性标识该参数已预设长度字段。 \n
     *  @endif */
    AT_SYNTAX_ATTR_QUOTATION_OMITTED    = 0x0200,
    /** @if Eng  Identifies that the parameter has a preset length field \n
     *  @else    该属性标识该参数已预设长度字段。 \n
     *  @endif */
    AT_SYNTAX_ATTR_QUOTATION_MANDATORY  = 0x0400
} at_syntax_attribute_t;

/**
 * @if Eng
 * @brief  Define a parameter verification structure of AT command.
 * @else
 * @brief  定义AT命令某个参数校验结构。
 * @endif
 */
typedef struct {
    uint32_t type : 4;    /*!< Parameter type(at_syntax_type_t). */
    uint32_t last : 1;    /*!< Identify whether it is the last parameter. */
    uint32_t attribute : 12;    /*!< Parameter type(at_syntax_attribute_t). */
    uint32_t offset : 15;    /*!< Parameter offset of para blob. */
    union {
        at_token_int_range_t int_range;
        at_token_int_list_t  int_list;
        at_token_string_t string;
        at_token_string_values_t string_list;
        at_token_bit_string_range_t bit_string_range;
        at_token_bit_string_list_t bit_string_list;
        at_token_hex_string_t octet_string;
        at_token_hex_string_t bcd_string;
    } entry;
} at_para_parse_syntax_t;

/**
 * @if Eng
 * @brief  Definition of AT command entry.
 * @else
 * @brief  定义AT命令实体。
 * @endif
 */
typedef struct {
    const char *name;    /*!< The name cannot be duplicate. */
    const uint16_t cmd_id;    /*!< The cmd_id cannot be duplicate. */
    const uint16_t attribute;
    const at_para_parse_syntax_t *syntax;
    at_cmd_func_t cmd;
    at_set_func_t set;
    at_read_func_t read;
    at_test_func_t test;
#ifdef CONFIG_AT_SUPPORT_QUERY
    at_query_func_t query;
#endif
} at_cmd_entry_t;

/**
 * @if Eng
 * @brief  Definition of AT table type.
 * @else
 * @brief  定义AT命令列表类型。
 * @endif
 */
typedef enum {
    AT_SYNTAX_TYPE_BASIC,
    AT_SYNTAX_TYPE_EXTEND,
    AT_SYNTAX_TYPE_CALL,
    AT_SYNTAX_TYPE_COUNT
} at_cmd_table_type_t;

/**
 * @if Eng
 * @brief  Register AT Command List.
 * @param  [in]  table The address of AT command list. see @ref at_cmd_entry_t
 * @param  [in]  len The length of AT command list.
 * @param  [in]  struct_max_size The maximum size of the setting function input parameters struct.
 * @retval ERRCODE_SUCC Success.
 * @retval Other Failure. For details, see @ref errcode_t
 * @else
 * @brief  注册AT命令列表。
 * @param  [in]  table AT命令列表起始地址。参考 @ref at_cmd_entry_t
 * @param  [in]  len AT命令列表长度。
 * @param  [in]  struct_max_size AT命令列表中设置函数输入参数结构体的最大大小。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other 失败，参考 @ref errcode_t
 * @endif
 */
errcode_t uapi_at_cmd_table_register(const at_cmd_entry_t *table, uint32_t len,
                                     uint32_t struct_max_size);

/**
 * @if Eng
 * @brief  Register AT multi Command List.
 * @param  [in]  table The address of AT command list. see @ref at_cmd_entry_t
 * @param  [in]  len The length of AT command list.
 * @param  [in]  struct_max_size The maximum size of the setting function input parameters struct.
 * @param  [in]  type The multi type of the command table. see @ref at_cmd_table_type_t
 * @retval ERRCODE_SUCC Success.
 * @retval Other Failure. For details, see @ref errcode_t
 * @else
 * @brief  注册AT命令列表。
 * @param  [in]  table AT命令列表起始地址。参考 @ref at_cmd_entry_t
 * @param  [in]  len AT命令列表长度。
 * @param  [in]  struct_max_size AT命令列表中设置函数输入参数结构体的最大大小。
 * @param  [in]  type 命令列表类型。参考 @ref at_cmd_table_type_t
 * @retval ERRCODE_SUCC 成功。
 * @retval Other 失败，参考 @ref errcode_t
 * @endif
 */
errcode_t uapi_at_cmd_multi_table_register(const at_cmd_entry_t *table, uint32_t len,
                                           uint32_t struct_max_size, at_cmd_table_type_t type);

#ifdef CONFIG_AT_SUPPORT_ASYNCHRONOUS
/**
 * @if Eng
 * @brief  Register AT command abort func.
 * @param  [in]  func AT command abort func. see @ref at_abort_func_t
 * @param  [in]  arg AT command abort func input parameter.
 * @retval ERRCODE_SUCC Success.
 * @retval Other Failure. For details, see @ref errcode_t
 * @else
 * @brief  注册AT命令打断函数。
 * @param  [in]  func AT命令打断函数。参考 @ref at_abort_func_t
 * @param  [in]  arg AT命令打断函数入参。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other 失败，参考 @ref errcode_t
 * @endif
 */
errcode_t uapi_at_cmd_abort_register(at_abort_func_t func, void *arg);

/**
 * @if Eng
 * @brief  This interface is used to send AT command results for Asynchronous blocking AT command.
 * @param  [in]  err AT command execution result. If the result is successful, enter 0. Other values indicate failure.
 * @retval ERRCODE_SUCC Success.
 * @retval Other Failure. For details, see @ref errcode_t
 * @else
 * @brief  异步阻塞式AT命令结果发送接口。
 * @param  [in]  err 执行结果。成功则输入0，其他值表示失败。
 * @retval ERRCODE_SUCC 成功。
 * @retval Other 失败，参考 @ref errcode_t
 * @endif
 */
errcode_t uapi_at_send_async_result(uint16_t err);

/**
 * @if Eng
 * @brief  Register AT interactivity func.
 * @param  [in]  func AT interactivity func. see @ref at_interactivity_func_t
 * @retval ERRCODE_SUCC Success.
 * @retval Other Failure. For details, see @ref errcode_t
 * @else
 * @brief  注册AT交互命令处理函数。
 * @param  [in]  func AT命令交互命令处理函数。参考 @ref at_interactivity_func_t
 * @retval ERRCODE_SUCC 成功。
 * @retval Other 失败，参考 @ref errcode_t
 * @endif
 */
errcode_t uapi_at_interactivity_func_register(at_interactivity_func_t func);
#endif

/**
 * @if Eng
 * @brief  Output AT print information to the default channel.
 * @param  [in]  str AT print information.This parameter must have a string terminator.
 * @else
 * @brief  向默认通道输出AT打印信息。
 * @param  [in]  str AT打印信息。这个参数必须携带字符串结束符。
 * @endif
 */
void uapi_at_report(const char *str);

/**
 * @if Eng
 * @brief  Output AT print information to the default channel.
 * @param  [in]  str AT print information.
 * @param  [in]  length AT print information length.
 * @else
 * @brief  向默认通道输出AT打印信息。
 * @param  [in]  str AT打印信息。
 * @param  [in]  length AT打印信息长度。
 * @endif
 */
void uapi_at_report_with_length(const char* str, uint32_t length);

/**
 * @if Eng
 * @brief  Output AT print information to the specified channel.
 * @param  [in]  channel_id AT channel number. It is defined in the at_config.h file which is defined by product.
 * @param  [in]  str AT print information.This parameter must have a string terminator.
 * @else
 * @brief  向指定通道输出AT打印信息。
 * @param  [in]  channel_id AT通道号，在at_config.h文件中定义，at_config.h由产品定义。
 * @param  [in]  str AT打印信息。这个参数必须携带字符串结束符。
 * @endif
 */
void uapi_at_report_to_single_channel(at_channel_id_t channel_id, const char *str);

/**
 * @if Eng
 * @brief  Output AT print information to the specified channel.
 * @param  [in]  channel_id AT channel number. It is defined in the at_config.h file which is defined by product.
 * @param  [in]  str AT print information.
 * @param  [in]  length AT print information length.
 * @else
 * @brief  向指定通道输出AT打印信息。
 * @param  [in]  channel_id AT通道号，在at_config.h文件中定义，at_config.h由产品定义。
 * @param  [in]  str AT打印信息。
 * @param  [in]  length AT打印信息长度。
 * @endif
 */
void uapi_at_report_to_single_channel_with_length(at_channel_id_t channel_id, const char* str, uint32_t length);

/**
 * @if Eng
 * @brief  Output AT print information to the default channel.
 * @param  [in]  result AT result information.
 * @else
 * @brief  向默认通道输出CME错误码打印信息。
 * @param  [in]  result AT结果码。
 * @endif
 */
void uapi_at_cme_report(at_ret_t result);
/*############um add####################################*/
/**
 * @if Eng
 * @brief  Output AT print information to the default channel.
 * @param  [in]  result AT result information.
 * @else
 * @brief  ATV设置为1时向默认通道输出错误码打印信息。
 * @param  [in]  result AT结果码。
 * @endif
 */
 void uapi_at_cme_code_report(at_ret_t result);
/*############um end####################################*/
/**
 * @brief  向默认通道输出AT打印信息，不包含日志打印。
 * @param  [in]  str AT打印信息。这个参数必须携带字符串结束符。
 */
void uapi_at_report_without_log(const char* str);

/**
 * @brief  向默认通道输出AT打印信息，不包含日志打印。
 * @param  [in]  str AT打印信息。
 * @param  [in]  length AT打印信息长度。
 */
void uapi_at_report_without_log_with_length(const char* str, uint32_t length);

/**
 * @brief  AT日志打印。
 * @param  [in]  str AT打印信息。这个参数必须携带字符串结束符。
 * @param  [in]  log_flag 日志等级。
 */
void uapi_log_report(const char* str, uint32_t log_flag);

/**
 * @brief  AT日志打印。
 * @param  [in]  str AT打印信息。
 * @param  [in]  log_flag 日志等级。
 * @param  [in]  length AT打印信息长度。
 */
void uapi_log_report_with_length(const char* str, uint32_t log_flag, uint32_t length);

/**
 * @brief  向默认通道输出AT打印信息。
 * @param  [in]  str AT打印信息。
 * @param  [in]  start_rn AT打印信息起始换行。
 * @param  [in]  end_rn AT打印信息末尾换行。
 * @param  [in]  log_flag AT日志等级。
 */
void uapi_at_report_with_log_and_string_lines(const char* str, bool start_rn, bool end_rn, uint32_t log_flag);

/**
 * @brief  向默认通道输出AT打印信息。
 * @param  [in]  str AT打印信息。
 * @param  [in]  start_rn AT打印信息起始换行。
 * @param  [in]  end_rn AT打印信息末尾换行。
 * @param  [in]  log_flag AT日志等级。
 * @param  [in]  length AT打印信息长度。
 */
void uapi_at_report_with_log_and_string_lines_with_length(const char* str, bool start_rn,
    bool end_rn, uint32_t log_flag, uint32_t length);

/**
 * @brief  使能/关闭AT回显。
 * @param  [in]  enable AT回显开关。
 */
void uapi_at_set_at_echo_enable(bool enable);

#ifdef CONFIG_AT_SUPPORT_NOTIFY_REPORT
/**
 * @if Eng
 * @brief  Sends URC(Unsolicited result code) information to a specified channel.
 * @param  [in]  channel_id Channel id. It is defined in the at_config.h file which is defined by product.
 * @param  [in]  msg Unsolicitedly report messages.
 * @param  [in]  msg_len Indicates the length of the unsolicited report message.
 * @else
 * @brief  向指定通道发送主动上报信息。
 * @param  [in]  channel_id AT通道号，在at_config.h文件中定义，at_config.h由产品定义。
 * @param  [in]  msg 主动上报消息。
 * @param  [in]  msg_len 主动上报消息长度。
 * @endif
 */
errcode_t uapi_at_urc_to_channel(at_channel_id_t channel_id, const char *msg, uint32_t msg_len);
//UM_ADD
errcode_t um_uapi_at_urc_to_channel(at_channel_id_t channel_id, const char *msg, uint32_t msg_len);
//UM_ADD
#endif

/**
 * @}
 */
#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif
