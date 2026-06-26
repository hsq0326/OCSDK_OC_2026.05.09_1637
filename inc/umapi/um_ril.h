
/**
 * @file um_ril.h
 * @brief RIL (Radio Interface Layer) 无线接口层头文件
 * @details 提供网络注册、运营商信息、信号质量等功能的API接口
 * @version 1.0
 * @date 2025-07-07
 * @author unionman IOT
 *
 * @note 当前版本特性：
 *       - 支持网络运营商信息查询
 *       - 支持信号质量检测
 *       - 支持EDRX和PSM低功耗配置
 *       - 支持PDP上下文管理
 *
 * @copyright Copyright (c) 2025
 */

#ifndef __UM_RIL_H__
#define __UM_RIL_H__

#include <stdint.h>
#include <stdbool.h>
#include "um_errno.h"



/**
 * @defgroup RIL_CONSTANTS RIL常量定义
 * @{
 */
#define    UM_RIL_OPER_NAME_LEN       (17)     /*!< 运营商名称最大长度 */
#define    UM_RIL_RSSI_STR_LEN        (8)      /*!< RSSI字符串长度 */
#define    UM_RIL_BER_STR_LEN         (8)      /*!< BER字符串长度 */
#define    UM_RIL_CGMR_STR_LEN        (32)     /*!< 固件版本字符串长度 */
#define    UM_RIL_MAX_CELL_NUM        (16)     /*!< 最大小区信息数量 */
#define    UM_RIL_MAX_APN_LEN         (101)    /*!< APN最大长度 */

#define    UM_RIL_CGAUTH_MAX_USERNAME_LEN  (61)  /*!< 用户名最大长度 */
#define    UM_RIL_CGAUTH_MAX_PASSWORD_LEN  (61)  /*!< 密码最大长度 */

/** @} */


typedef void (*um_psm_status_reporting_callback)(uint8_t psm_status);

/**
 * @defgroup RIL_ENUMS RIL枚举类型定义
 * @{
 */

/**
 * @brief 网络选择模式枚举
 * @details 定义网络运营商选择模式
 */
typedef enum {
    UM_RIL_COPS_MODE_AUTO = 0,      /*!< 自动选择模式 */
    UM_RIL_COPS_MODE_MANUAL = 1,    /*!< 手动选择模式 */
    UM_RIL_COPS_MODE_DEREGISTER = 2,/*!< 注销网络模式 */
    UM_RIL_COPS_MODE_FORMAT_ONLY = 3,/*!< 仅设置格式模式 */
    UM_RIL_COPS_MODE_MANUAL_AUTO = 4 /*!< 手动/自动模式 */
} um_ril_cops_mode_e;

/**
 * @brief 运营商信息格式枚举
 * @details 定义运营商信息的显示格式
 */
typedef enum {
    UM_RIL_COPS_FORMAT_LONG = 0,    /*!< 长格式运营商名称 */
    UM_RIL_COPS_FORMAT_SHORT = 1,   /*!< 短格式运营商名称 */
    UM_RIL_COPS_FORMAT_NUMERIC = 2  /*!< 数字格式运营商代码 */
} um_ril_cops_format_e;

/**
 * @brief 网络接入技术枚举
 * @details 定义网络接入技术类型
 */
typedef enum {
    UM_RIL_ACT_GSM = 0,             /*!< GSM网络 */
    UM_RIL_ACT_GSM_COMPACT = 1,     /*!< GSM紧凑型网络 */
    UM_RIL_ACT_UTRAN = 2,           /*!< UTRAN网络 */
    UM_RIL_ACT_GSM_EGPRS = 3,       /*!< GSM EGPRS网络 */
    UM_RIL_ACT_UTRAN_HSDPA = 4,     /*!< UTRAN HSDPA网络 */
    UM_RIL_ACT_UTRAN_HSUPA = 5,     /*!< UTRAN HSUPA网络 */
    UM_RIL_ACT_UTRAN_HSDPA_HSUPA = 6, /*!< UTRAN HSDPA+HSUPA网络 */
    UM_RIL_ACT_EUTRAN = 7,          /*!< E-UTRAN(LTE)网络 */
    UM_RIL_ACT_EUTRAN_NB_S1 = 8,    /*!< E-UTRAN NB-IoT网络 */
    UM_RIL_ACT_EUTRAN_5GCN = 9      /*!< E-UTRAN连接5GCN网络 */
} um_ril_act_e;

/**
 * @brief 功能设置模式枚举
 * @details 定义设备功能设置模式(AT+CFUN)
 */
typedef enum {
    UM_RIL_CFUN_MIN_FUNC = 0,       /*!< 最小功能模式 */
    UM_RIL_CFUN_FULL_FUNC = 1,      /*!< 全功能模式 */
    //UM_RIL_CFUN_DISABLE_TX = 2,     /*!< 禁用发射功能 */
    //UM_RIL_CFUN_DISABLE_RX = 3,     /*!< 禁用接收功能 */
    UM_RIL_CFUN_DISABLE_TX_RX = 4,  /*!< 禁用收发功能 */
    UM_RIL_CFUN_FACTORY_TEST = 5,   /*!< 工厂测试模式 */
    //UM_RIL_CFUN_RESET = 6,          /*!< 重置模式 */
    //UM_RIL_CFUN_OFFLINE = 7         /*!< 离线模式 */
} um_ril_cfun_e;

/**
 * @brief 网络注册状态枚举
 * @details 定义PS网络注册状态
 */
typedef enum {
    UM_RIL_CEREG_NOT_SEARCHING = 0, /*!< 未搜索网络 */
    UM_RIL_CEREG_REGISTERED_HOME = 1, /*!< 注册到本地网络 */
    UM_RIL_CEREG_SEARCHING = 2,     /*!< 正在搜索网络 */
    UM_RIL_CEREG_DENIED = 3,        /*!< 注册被拒绝 */
    UM_RIL_CEREG_UNKNOWN = 4,       /*!< 未知状态 */
    UM_RIL_CEREG_REGISTERED_ROAMING = 5 /*!< 注册到漫游网络 */
} um_ril_cereg_state_e;

/**
 * @brief SIM卡PIN状态枚举
 * @details 定义SIM卡PIN码状态
 */
typedef enum {
    UM_RIL_CPIN_READY = 0,          /*!< SIM卡就绪 */
    UM_RIL_CPIN_SIM_PIN = 1,        /*!< 需要PIN码 */
    UM_RIL_CPIN_SIM_PUK = 2,        /*!< 需要PUK码 */
    UM_RIL_CPIN_SIM_PIN2 = 3,       /*!< 需要PIN2码 */
    UM_RIL_CPIN_SIM_PUK2 = 4        /*!< 需要PUK2码 */
} um_ril_cpin_state_e;

/**
 * @brief PSM模式枚举
 * @details 定义PSM模式
 */
typedef enum {
    UM_RIL_PSM_MODE_NORMAL = 0,    /*!< 正常模式 */
    UM_RIL_PSM_MODE_STANDARD = 1,   /*!< 标准型PSM模式 */
    UM_RIL_PSM_MODE_ENHANCED = 2,   /*!< 增强型PSM模式 */
    UM_RIL_PSM_MODE_INVALID = 3     /*!< 无效模式 */
}um_ril_psm_mode_e;

/**
 * @brief 自动拨号模式枚举
 * @details 定义是否自动尝试连接网络
 */
typedef enum {
    UM_RIL_AUTOSTART_MODE_NULL = 0,     /*!< 关闭自动拨号 */
    UM_RIL_AUTOSTART_MODE_APP = 1,      /*!< 自动内置拨号 */
    UM_RIL_AUTOSTART_MODE_NDIS = 2      /*!< 自动外置NDIS拨号 */
}um_ril_autostart_mode_e;

/**
 * @brief pdp 状态
 * @details pdp 状态
 */
typedef enum {
    UM_RIL_PDP_CONTEXT_REPORT_DEACTIVATE_RESULT,    /*!< 去激活 */
    UM_RIL_PDP_CONTEXT_REPORT_ACTIVATE_RESULT       /*!< 激活 */
} um_ril_pdp_context_report_result_state_e;

/**
 * @brief pdp result
 * @details pdp result
 */
typedef enum {
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_OK,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_NO_CONTEXT_DEFINED,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_CONTEXT_NOT_ACTIVE,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_CONTEXT_ALREADY_ACTIVE,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_RESOURCE_ERROR,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_LOCAL_REJECT,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_APN_ERROR,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_APN_BACKOFF_RUNNING,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_IPV4_ONLY,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_IPV6_ONLY,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_IP_ONLY,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_NON_IP_ONLY,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_SINGLE_IP_ONLY,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_SERVICE_ERROR,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_MAX_CONN_REACHED,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_REACTIVATION_REQUESTED,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_LAST_PDN_DISC_NOT_ALLOWED,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_FAILED,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_NSLPI_OVERRIDE_NOT_ALLOWED,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_ATTACHING,
    UM_RIL_PDP_CONTEXT_REPORT_RESULT_BEARER_NOT_EXIT,
} um_ril_pdp_context_report_result_e;

/**
 * @brief 无数传时快速进入idle 态功能开关
 * @details 无数传时快速进入idle 态功能开关
 */
typedef enum {
    UM_RIL_SET_FAST_SLEEP_SWITCH_OFF = 0,     /*!< 关闭功能 */
    UM_RIL_SET_FAST_SLEEP_SWITCH_ON = 1,      /*!< 打开功能 */
} um_ril_set_fast_sleep_switch_status_e;

/**
 * @brief 获取承载的 ip 地址的类型
 * @details 获取承载的 ip 地址的类型
 */
typedef enum {
    UM_RIL_IP_TYPE_IPV4,
    UM_RIL_IP_TYPE_IPV6,
    UM_RIL_IP_TYPE_ALL,
} um_ril_ip_type_e;

/**
 * @brief 获取承载的 ip 地址
 * @details 获取承载的 ip 地址
 */
typedef struct {
    uint8_t ipv4_effect;    /*!< 0: ipv4 地址无效， 1: ipv4 地址有效 */
    uint8_t ipv6_effect;    /*!< 0: ipv6 地址无效， 1: ipv6 地址有效 */
    uint32_t ipv4_addr;     /*!< ipv4 地址 */
    uint32_t ipv6_addr[4];  /*!< ipv6 地址 */
} um_ril_ip_t;

/**
 * @brief 运营商信息结构体
 * @details 用于存储网络运营商相关信息(AT+COPS)
 */
typedef struct  
{
    uint8_t mode;         /*!< 网络选择模式，参见 @ref um_ril_cops_mode_e */
    uint8_t format;       /*!< 运营商信息格式，参见 @ref um_ril_cops_format_e */
    uint8_t oper[17];     /*!< 运营商信息字符串，最大16字符+结束符 */
    //uint8_t act;          /*!< 网络接入技术，参见 @ref um_ril_act_e */
} um_cops_info_t;

typedef enum {
    UM_RIL_INVALID_PDN = 0x0,
    UM_RIL_PDN_IPV4        = 0x1,
    UM_RIL_PDN_IPV6        = 0x2,
    UM_RIL_PDN_IPV4V6      = 0x3,
    /* UM_RIL_PDN_UNSED       = 0x04. -- shall be interpreted as "IPv6" if received by the network */
    UM_RIL_PDN_NON_IP      = 0x5
} um_ril_nas_pdn_type_e;

typedef enum {
    UM_RIL_PDN_REQ_TYPE_NORMAL = 0,         /*!< 既可以用于建立新的PDP上下文，也可以在非3GPP接入网络切换时使用。 */
    UM_RIL_PDN_REQ_TYPE_EMERGENCY = 1,      /*!< 用于紧急承载业务 */
    UM_RIL_PDN_REQ_TYPE_NEW_PDP = 2,        /*!< 用于新的PDP上下文建立（暂不支持） */
    UM_RIL_PDN_REQ_TYPE_HANDOVER = 3,       /*!< 用于从非3GPP接入网切换（暂不支持） */
    UM_RIL_PDN_REQ_TYPE_HANDOVER_EMERGENCY = 4,  /*!< 用于从非3GPP接入网切换紧急承载业务（暂不支持） */
    UM_RIL_PDN_REQ_TYPE_BUTT
} um_ril_esm_pdn_req_type_e;                         /* 3GPP TS 27.007 10.1.1 request_type */

typedef enum {
    UM_RIL_SOC_PDN_TYPE_INVALID = 0x0,
    UM_RIL_SOC_PDN_TYPE_IPV4 = 0x1,
    UM_RIL_SOC_PDN_TYPE_IPV6 = 0x2,
    UM_RIL_SOC_PDN_TYPE_IPV4V6 = 0x3,
    UM_RIL_SOC_PDN_UNUSED = 0x4, /* shall be interpreted as "IPv6" if received by the network */
    UM_RIL_SOC_PDN_TYPE_NON_IP = 0x5
} um_ril_soc_pdn_type_e;

typedef enum {
    UM_RIL_SOC_PDP_AUTH_PROTO_NONE = 0, /* NONE */
    UM_RIL_SOC_PDP_AUTH_PROTO_PAP = 1,  /* PAP */
    UM_RIL_SOC_PDP_AUTH_PROTO_CHAP = 2, /* CHAP */
    UM_RIL_SOC_PDP_AUTH_PROTO_PAP_FIRST = 3, /* PAP优先，CHAP次选 */
} um_ril_soc_pdp_auth_proto_e;

typedef struct {
    uint8_t len;
    uint8_t apn[UM_RIL_MAX_APN_LEN];
} um_ril_nas_apn_t;

/**
 * @brief 配置PDP 的结构体
 * @details 用于配置PDP 参数(AT+CGDCONT)
 */
typedef struct
{
    uint8_t                     pcid;
    um_ril_nas_pdn_type_e       pdn_type;       /*!< 数据协议类型 */
    uint8_t                     h_comp;         /*!< 控制PDP头压缩 0: 关闭 1: 打开 */
    um_ril_esm_pdn_req_type_e   request_type;   /*!< PDP上下文激活请求类型 */
    /*!< PDP上下文请求的NAS信令优先级 0：其低优先级参数由MT设置, 
          1: 其低优先级参数需设置为 "MS is notconfigured for NAS ignalling low priority" */
    bool                        nslpi;
    um_ril_nas_apn_t            apn;            /*!< APN */
} um_ril_esm_pdn_cntx_t;

/**
 * @brief 获取PDP 的结构体
 * @details 用于获取PDP 参数(AT+CGDCONT)
 */
typedef struct  
{
    um_ril_soc_pdn_type_e pdp_type;         /*!< 数据协议类型 */
    uint8_t ebi; /* Used by +CGCONTRDP */
    uint8_t cid;                            /*!< 承载ID */
    uint8_t pcid;
    uint8_t h_comp;                         /*!< 控制PDP头压缩 0: 关闭 1: 打开 */
    uint8_t d_comp;                         /*!< 控制PDP数据压缩。（暂不支持） */
    uint8_t nslpi;
    uint8_t secure_pco;                     /*!< 是否请求PCO的安全保护传输 0: 不请求 1: 请求 */
    uint8_t req_apn_len;                    /*!< 请求的APN长度 */
    uint8_t apn_nw_len;                     /*!< 网侧的APN长度 */
    uint8_t request_type;                   /*!< PDP上下文激活请求类型 */
    uint8_t p_cscf_discovery;
    uint8_t req_apn[UM_RIL_MAX_APN_LEN];
    uint8_t apn_nw[UM_RIL_MAX_APN_LEN];
    bool    is_cplane_cntx;
    bool    im_cn_signalling;
    uint16_t  serv_plmn_ctrl_rate_count;
} um_ril_soc_pdp_context_t;

/**
 * @brief 配置获取认证的用户名、密码
 * @details 用于存储认证的用户名、密码(AT+CGAUTH)
 */
typedef struct {
    uint8_t auth_prot;                                   /*!< 认证类型 @ref um_ril_soc_pdp_auth_proto_e */
    uint8_t login_len;                                   /*!< 用户名长度 */
    uint8_t password_len;                                /*!< 密码名长度 */
    uint8_t login[UM_RIL_CGAUTH_MAX_USERNAME_LEN];       /*!< 用户名 */
    uint8_t password[UM_RIL_CGAUTH_MAX_PASSWORD_LEN];    /*!< 密码 */
} um_ril_soc_cgauth_param;

/**
 * @brief EDRX设置配置结构体
 * @details 用于配置扩展不连续接收参数(AT+CEDRXS)
 */
typedef struct
{
    uint8_t mode;                   /*!< EDRX配置模式: 0=禁用, 1=启用, 2=启用并使用URC, 3=禁用并重置 */
    uint8_t act_type;               /*!< 网络访问技术类型，参见 @ref um_ril_act_e */
    uint8_t requested_edrx_value;   /*!< 请求的EDRX值(4位二进制编码) */
} um_edrx_cfg_set_t;

/**
 * @brief EDRX获取配置结构体
 * @details 用于获取当前EDRX配置参数(AT+CEDRXRDP)
 */
typedef struct
{
    uint8_t act_type;               /*!< 网络访问技术类型，参见 @ref um_ril_act_e */
    uint8_t requested_edrx_value;   /*!< 请求的EDRX值(4位二进制编码) */
    uint8_t nw_provided_edrx_value; /*!< 网络提供的EDRX值(4位二进制编码) */
    uint8_t paging_time_window;     /*!< 寻呼时间窗口(4位二进制编码) */
} um_edrx_cfg_get_t;

/**
 * @brief PSM配置结构体
 * @details 用于配置省电模式参数(AT+CPSMS)
 */
typedef struct
{
    uint8_t mode;                   /*!< PSM模式: 0=禁用, 1=启用, 2=禁用并重置 */
    uint8_t requested_periodic_tau; /*!< 请求的周期性TAU值(T3412定时器，8位编码) */
    uint8_t requested_active_time;  /*!< 请求的活跃时间值(T3324定时器，8位编码) */
} um_psm_cfg_t;

/**
 * @brief PS网络注册状态结构体
 * @details 用于存储PS域网络注册状态信息(AT+CEREG)
 */
typedef struct
{
    //uint8_t n;            /*!< 网络注册URC模式: 0=禁用, 1=启用, 2=启用位置信息 */
    uint8_t state;        /*!< 网络注册状态，参见 @ref um_ril_cereg_state_e */
    uint16_t tac;         /*!< 位置区码(Tracking Area Code) */
    uint32_t ci;          /*!< 小区识别码(Cell Identity) */
    uint8_t reject_cause; /*!< 注册失败原因码 */
    uint8_t active_time;  /*!< T3324定时器值(活跃时间) */
    uint8_t periodic_tau; /*!< T3412定时器值(周期性TAU) */
} um_cereg_state_t;

/**
 * @brief 驻网状态变化回调
 * @details 上报驻网状态变化(AT+CEREG)
 */
typedef void (*um_ril_cereg_state_cb)(um_cereg_state_t *cereg);

/**
 * @brief pdp 状态变化回调
 * @details 上报pdp 状态变化
 * @note cid 是承载 id ,state 参见 um_ril_pdp_context_report_result_state_e
 *       result 参见 um_ril_pdp_context_report_result_e
 */
typedef void (*um_ril_pdp_context_report_cb)(uint8_t cid, uint8_t state, uint8_t result);

/**
 * @brief 配置默认pdp上下文内容的回调
 * @details 配置默认pdp上下文内容的回调
 * @param[out] context ,返回配置的PDP 内容
 * 
 */
typedef void (*um_ril_config_default_pdp_cb)(um_ril_esm_pdn_cntx_t *context);

/**
 * @brief 无线信息结构体
 * @details 用于存储无线相关信息
 */
typedef struct
{
    int32_t rsrq;         /*!< 参考信号接收质量(dB) */
    int16_t snr;          /*!< 信噪比(dB) */
    uint32_t earfcn;      /*!< E-UTRA绝对射频信道号 */
    uint16_t pci;         /*!< 物理小区标识 */
    uint8_t current_band; /*!< 当前频段 */
    //uint16_t tac;         /*!< 跟踪区域码 */
    uint32_t cell_id;     /*!< 小区标识 */
} um_radio_info_t;

/**
 * @brief 小区信息结构体
 * @details 用于存储邻区信息
 */
typedef struct
{
    bool primary_cell;    /*!< 是否为主小区 */
    bool valid;           /*!< 是否有效 */
    uint32_t earfcn;      /*!< E-UTRA绝对射频信道号 */
    uint16_t pci;         /*!< 物理小区标识 */
    int16_t rsrp;         /*!< 参考信号接收功率(dBm) */
    int16_t rsrq;         /*!< 参考信号接收质量(dB) */
    int16_t rssi;         /*!< 接收信号强度指示(dBm) */
    int16_t snr;          /*!< 信噪比(dB) */
    int16_t srxlev;       /*!< 接收电平(dBm) */
} um_cell_info_t;

/** @} */

/**
 * @defgroup RIL_FUNCTIONS RIL函数接口
 * @{
 */

#ifdef __cplusplus
#define EXTERN extern "C"
extern "C"
{
#else
#define EXTERN extern
#endif

/**
 * @brief 获取运营商信息
 * @details 获取当前网络运营商信息(AT+COPS?)
 *
 * @param[out] cops 运营商信息结构体，不能为NULL
 *
 *
 * @note 返回的运营商信息包括选择模式、格式、运营商名称和接入技术
 * @warning cops参数不能为NULL
 *
 */
EXTERN int32_t um_ril_get_cops(um_cops_info_t *cops);

/**
 * @brief 获取信号质量
 * @details 获取当前信号强度和误码率信息(AT+CSQ)
 *
 * @param[out] rssi 接收信号强度指示输出缓冲区，不能为NULL，长度至少UM_RIL_RSSI_STR_LEN字节
 * @param[out] ber  误码率输出缓冲区，不能为NULL，长度至少UM_RIL_BER_STR_LEN字节
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note RSSI范围: 0-31(对应-113dBm到-51dBm), 99表示未知
 * @note BER范围: 0-7(对应不同误码率), 99表示未知
 * @warning rssi和ber参数都不能为NULL
 *
 */
EXTERN int32_t um_ril_get_csq(char *rssi, char *ber);

/**
 * @brief 获取无线信息
 * @details 获取详细的无线信号信息，包括RSSI、RSRP、RSRQ等
 *
 * @param[out] radio_info 无线信息结构体，不能为NULL
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 提供比CSQ更详细的信号质量信息
 * @warning radio_info参数不能为NULL
 */
EXTERN int32_t um_ril_get_radio_info(um_radio_info_t *radio_info);

/**
 * @brief 获取小区信息
 * @details 获取当前服务小区和邻区信息列表
 *
 * @param[out] cell_info     小区信息数组，不能为NULL
 * @param[in]  cell_info_num 小区信息数组大小，建议使用UM_RIL_MAX_CELL_NUM
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 返回的小区数量可能少于请求的数量
 * @warning cell_info参数不能为NULL，cell_info_num必须大于0
 */
EXTERN int32_t um_ril_get_cell_info(um_cell_info_t cell_info[], uint16_t *cell_info_num);

/**
 * @brief 设置设备功能
 * @details 设置设备的功能模式(AT+CFUN)
 *
 * @param[in] fun 功能模式，参见 @ref um_ril_cfun_e
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 某些功能模式切换可能导致设备重启
 * @warning 设置为重置模式(6)会导致设备重启
 *
 */
EXTERN int32_t um_ril_set_cfun(uint16_t fun);

/**
 * @brief 获取设备功能状态
 * @details 获取当前设备的功能模式状态(AT+CFUN?)
 *
 * @return 功能模式值，参见 @ref um_ril_cfun_e；负数表示错误
 *
 * @note 返回值为非负数时表示当前功能模式
 *
 */
EXTERN int32_t um_ril_get_cfun(void);

/**
 * @brief 获取网络注册状态
 * @details 获取PS域网络注册状态信息(AT+CEREG?)
 *
 * @param[out] cereg 网络注册状态结构体，不能为NULL
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 包含注册状态、位置信息、小区信息等详细数据
 * @warning cereg参数不能为NULL
 *
 */
EXTERN int32_t um_ril_get_cereg_state(um_cereg_state_t *cereg);

/**
 * @brief 注册网络状态变化回调
 * @details 注册网络状态变化回调(AT+CEREG?)
 *
 * @param[out] state_cb 回调函数，为NULL 时无效
 *
 * @return 操作结果，无
 *
 * @note 状态变化时触发回调
 *
 */
EXTERN void um_ril_register_cereg_state_cb(um_ril_cereg_state_cb state_cb);

/**
 * @brief 注册PDP状态变化回调
 * @details 注册PDP状态变化回调
 *
 * @param[out] cb 回调函数，为NULL 时无效
 *
 * @return 操作结果，无
 *
 * @note PDP状态变化时触发回调
 *
 */
EXTERN void um_ril_register_pdp_context_report_cb(um_ril_pdp_context_report_cb cb);

/**
 * @brief 获取连接状态
 * @details 获取当前RRC连接状态(AT+CSCON?)
 *
 * @return 连接状态值；负数表示错误
 * @retval 0                        空闲状态(IDLE)
 * @retval 1                        连接状态(CONNECTED)
 *
 * @note RRC连接状态影响设备功耗和数据传输能力
 *
 */
EXTERN int32_t um_ril_get_cscon(void);

/**
 * @brief 删除PDP承载
 * @details 删除PDP承载
 *
 * @param[in] cid PDP上下文标识符(1-16)
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 
 *
 */
EXTERN int32_t um_ril_delete_pdp_context(uint16_t cid);

/**
 * @brief 设置PDP承载的上下文参数
 * @details 设置PDP承载的上下文参数，包括APN ，IP类型 (AT+CGDCONT=)
 *
 * @param[in] cid PDP上下文标识符(1-16)
 * @param[in] context PDP上下文内容
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 
 *
 */
EXTERN int32_t um_ril_set_pdp_context(uint16_t cid, um_ril_esm_pdn_cntx_t *context);

/**
 * @brief 获取PDP上下文参数
 * @details 获取PDP上下文参数 (AT+CGDCONT?)
 *
 * @param[in] cid PDP上下文标识符(1-16)
 * @param[out] context PDP上下文内容
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 
 *
 */
EXTERN int32_t um_ril_get_pdp_context(uint16_t cid, um_ril_soc_pdp_context_t *context);

/**
 * @brief 注册配置默认ppd 的回调
 * @details 注册配置默认ppd 的回调
 *
 * @param[in] cb 回调函数
 * 
 * @note 在回调函数中配置默认承载的内容
 *
 */
EXTERN void um_ril_register_config_default_pdp_callback(um_ril_config_default_pdp_cb cb);

/**
 * @brief 设置PDP上下文鉴权参数
 * @details 设置PDP上下文鉴权参数 (AT+CGAUTH=)
 *
 * @param[in] cid PDP上下文标识符(1-16)
 * @param[in] param PDP上下文用户名密码
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 无APN 时，无法配置鉴权参数
 *
 */
EXTERN int32_t um_ril_set_pdp_context_auth_param(uint16_t cid, um_ril_soc_cgauth_param *param);

/**
 * @brief 获取PDP上下文鉴权参数
 * @details 获取PDP上下文鉴权参数 (AT+CGAUTH?)
 *
 * @param[in] cid PDP上下文标识符(1-16)
 * @param[out] param PDP上下文用户名密码
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 未配置鉴权参数,函数返回错误。
 *
 */
EXTERN int32_t um_ril_get_pdp_context_auth_param(uint16_t cid, um_ril_soc_cgauth_param *param);

/**
 * @brief 自动拨号
 * @details 自动拨号
 *
 * @note 每次调用 cfun0 cfun1 后都需要再次拨号。
 *       若拨号模式时 UM_RIL_AUTOSTART_MODE_APP 或 UM_RIL_AUTOSTART_MODE_NDIS 调用该接口使用默认承载拨号；
 *       拨号是否成功可以通过PDP状态变化回调知道；默认是 UM_RIL_AUTOSTART_MODE_APP。
 *       若拨号模式是 UM_RIL_AUTOSTART_MODE_NDIS ，调用该接口，拨号成功后，上位机可以获取到ip。
 *
 */
EXTERN void um_ril_auto_dial_imp(void);

/**
 * @brief 激活PDP上下文
 * @details 激活指定的PDP上下文连接(AT+CGACT)
 *
 * @param[in] cid PDP上下文标识符(1-16)
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note PDP上下文激活后才能进行数据通信
 * @warning CID必须在1-16范围内
 *
 */
EXTERN int32_t um_ril_activate_pdp(uint16_t cid);

/**
 * @brief 去激活PDP上下文
 * @details 去激活指定的PDP上下文连接(AT+CGACT)
 *
 * @param[in] cid PDP上下文标识符(1-16)
 *
 * @return 操作结果，参见 @ref um_err_code_e
 *
 * @note 去激活后将断开数据连接
 * @warning CID必须在1-16范围内
 *
 */
EXTERN int32_t um_ril_deactivate_pdp(uint16_t cid);

/**
 * @brief 获取PDP上下文状态
 * @details 获取指定PDP上下文的激活状态(AT+CGACT?)
 *
 * @param[in] cid PDP上下文标识符(1-16)
 *
 * @return PDP状态值；负数表示错误
 * @retval 0                        PDP上下文未激活
 * @retval 1                        PDP上下文已激活
 * @retval UM_RIL_ERR_INVALID_PARAM 参数无效(CID超出范围)
 * @retval UM_RIL_ERR_PDP_ERROR     PDP状态查询失败
 * @retval UM_RIL_ERR_TIMEOUT       操作超时
 *
 * @note 返回值为非负数时表示PDP激活状态
 * @warning CID必须在1-16范围内
 *
 */
EXTERN int32_t um_ril_get_pdp_state(uint16_t cid);

/**
 * @brief 获取SIM卡PIN状态
 * @details 获取SIM卡PIN码状态(AT+CPIN?)
 *
 * @return PIN状态值，参见 @ref um_ril_cpin_state_e；负数表示错误
 * @retval UM_RIL_CPIN_READY        SIM卡就绪
 * @retval UM_RIL_CPIN_SIM_PIN      需要PIN码
 * @retval UM_RIL_CPIN_SIM_PUK      需要PUK码
 * @retval UM_RIL_ERR_CPIN_ERROR    PIN状态查询失败
 * @retval UM_RIL_ERR_TIMEOUT       操作超时
 *
 * @note 只有SIM卡就绪时才能进行网络注册
 *
 */
EXTERN int32_t um_ril_get_cpin(void);


/**
 * @brief 检查网络状态
 * @details 检查网络，在超时时间内驻上网或者过了超时时间才会退出
 * 
 * @param[in] timeout_ms 超时时间
 *
 * @return 检查网络的结果，参见 @ref um_err_code_e
 *
 */
EXTERN int um_net_check_status(unsigned int timeout_ms);

/**
 * @brief 获取PSM模式及参数
 * @details 获取当前PSM模式以及3412定时器和3324定时器配置
 * 
 * @param[in] psm 省电模式结构体，不能为NULL
 *
 * @return 获取结果，参见 @ref um_err_code_e
 *
 */
EXTERN int32_t um_get_power_saving_mode(um_psm_cfg_t *psm);

/**
 * @brief 配置PSM模式及参数
 * @details 启用或禁用PSM模式，以及配置3412计时器和3324计时器
 * 
 * @param[in] psm 省电模式结构体，传入不能为NULL
 *
 * @return 配置结果，参见 @ref um_err_code_e
 *
 */
EXTERN int32_t um_set_power_saving_mode(um_psm_cfg_t psm);

/**
 * @brief 配置PSM模式
 * @details 配置标准型PSM模式还是增强型PSM模式
 * 
 * @param[in] enter_psm_mode PSM模式，0：正常模式，1：标准型，2：增强型
 *
 * @return 配置结果，参见 @ref um_err_code_e
 *
 */
EXTERN int32_t um_set_psm_mode(uint16_t enter_psm_mode);

/**
 * @brief 获取PSM模式
 * @details 获取当前PSM模式
 * 
 * @param[out] psm_mode PSM模式，0: 正常模式，1: 标准型，2: 增强型
 *
 * @return 获取结果，参见 @ref um_err_code_e
 *
 */
EXTERN int32_t um_get_psm_mode(uint16_t *psm_mode);

/**
 * @brief 获取IP地址
 * @details 获取指定PDP上下文的IP地址
 * 
 * @param[in] cid PDP上下文标识符(0-15)
 * @param[out] ip_addr IP地址
 * @param[in] ip_addr_type IP地址类型，@ref um_ril_ip_type_e
 */
EXTERN int32_t um_ril_get_ip_addr(uint16_t cid, um_ril_ip_t *ip_addr, uint8_t ip_addr_type);

/**
 * @brief 配置PSM模式状态报告回调
 * @details 配置PSM模式状态报告回调
 * 
 * @param[in] callback PSM模式状态报告回调
 *
 */
EXTERN void um_set_psm_status_reporting_callback(um_psm_status_reporting_callback callback);

/**
 * @brief 快速释放RC链接
 * @details 快速释放RC链接
 * 
 * @param[in] void
 *
 */
EXTERN int32_t um_ril_indicate_release_conn(void);

/**
 * @brief 配置无数传时快速进入idle 态
 * @details 配置无数传时快速进入idle 态（释放RRC 连接）
 * 
 * @param[in] switch_status  参见 um_ril_set_fast_sleep_switch_status_e
 * @param[in] time_ms 开启功能后没有数传时快速进入idle态时间，单位 ms（大于100 ms 有效，默认 5000 ms）
 *
 * note 功能默认关闭，配置后立即生效，掉电不保存，不建议设置时间小于1s，时间太短可能会导致数传失败
 */
EXTERN void um_ril_set_fast_sleep_info(uint8_t switch_status, uint32_t time_ms);

/**
 * @brief 获取无数传时快速进入idle 态的功能配置
 * @details 获取无数传时快速进入idle 态的功能配置
 * 
 * @param[out] switch_status  参见 um_ril_set_fast_sleep_switch_status_e
 * @param[out] time_ms 开启功能后没有数传时快速进入idle态时间，单位 ms
 *
 * @return 结果，参见 @ref um_err_code_e
 * note 
 */
EXTERN int32_t um_ril_get_fast_sleep_info(uint8_t *switch_status, uint32_t *time_ms);

/**
 * @brief 获取自动拨号模式
 * @details 获取自动拨号模式
 * 
 *
 * @return 获取结果，参见 @ref um_ril_autostart_mode_e
 *
 */
EXTERN uint16_t um_ril_get_ue_autostart_mode(void);

/**
 * @brief 设置自动拨号模式
 * @details 设置自动拨号模式
 * @param[in] enabled 范围 um_ril_autostart_mode_e
 *
 * @return 配置结果，参见 @ref um_err_code_e
 *
 * @note 掉电保存,保存在 NV 中
 */
EXTERN int32_t um_ril_set_ue_autostart_mode(uint16_t enabled);

/**
 * @brief 检查模组是否校准
 * @details 检查模组是否校准
 * @param[out] is_calibration 0: 未校准 1: 校准
 *
 * @return 配置结果，参见 @ref um_err_code_e
 *
 */
EXTERN int32_t um_ril_check_rf_calibration(uint8_t *is_calibration);

/** @} */

#undef EXTERN
#ifdef __cplusplus
}
#endif

#endif /* __UM_RIL_H__ */

/**
 * @}
 */
