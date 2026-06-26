/**
 * @file mcu_sync_cmd.h
 * @brief 同步命令执行模块头文件
 * 
 * 用于在初始化阶段顺序执行命令并等待响应。
 * 特性：
 * - 直接使用 mcu_comm.h 中的 SUB_CMD 枚举作为命令ID
 * - 使用现有的 send2slave 函数发送命令
 * - 支持超时重试机制
 * - 支持批量命令序列执行
 */

#ifndef __MCU_SYNC_CMD_H__
#define __MCU_SYNC_CMD_H__

#include <stdint.h>
#include <stdbool.h>
#include "mcu_comm.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 响应缓冲区大小 */
#define SYNC_CMD_RSP_BUF_SIZE   512

/* 命令执行结果 */
typedef enum {
    CMD_RESULT_OK = 0,              /* 成功 */
    CMD_RESULT_TIMEOUT,             /* 超时 */
    CMD_RESULT_INVALID_CMD,         /* 无效命令 */
    CMD_RESULT_INVALID_RSP,         /* 无效响应 */
    CMD_RESULT_SEND_FAILED,         /* 发送失败 */
    CMD_RESULT_MAX_RETRY_EXCEED,    /* 超过最大重试次数 */
} cmd_result_t;

/* 命令响应解析回调函数类型 */
typedef int (*cmd_parse_fn_t)(uint8_t *data, uint16_t len, void *out_buf, uint16_t buf_size);

/**
 * @brief 命令定义结构体
 * 
 * 注意：直接使用 mcu_comm.h 中的 SUB_CMD 枚举值
 */
typedef struct {
    uint8_t         sub_cmd;            /* 子命令码 (来自 SUB_CMD 枚举) */
    uint16_t        timeout_ms;         /* 单次超时时间(ms) */
    uint8_t         max_retry;          /* 最大重试次数 */
    uint8_t         rsp_data_type;      /* 期望的响应数据类型 (来自 DATA_TYPE 枚举) */
    uint16_t        min_rsp_len;        /* 最小响应数据长度 */
    cmd_parse_fn_t  parse_fn;           /* 响应解析函数，NULL表示直接拷贝 */
} sync_cmd_def_t;

/**
 * @brief 命令执行上下文
 */
typedef struct {
    uint8_t         current_cmd;        /* 当前执行的命令 */
    bool            waiting_rsp;        /* 是否正在等待响应 */
    uint8_t         expected_data_type; /* 期望的响应数据类型 */
    uint8_t        *rsp_buffer;         /* 响应数据缓冲区 */
    uint16_t        rsp_buf_size;       /* 缓冲区大小 */
    uint16_t        rsp_len;            /* 实际接收长度 */
    bool            rsp_received;       /* 响应接收标志 */
} sync_cmd_ctx_t;

/*=============================================================================
 * 接口函数声明
 *============================================================================*/

 int sync_cmd_uninit(void);
 
/**
 * @brief 初始化同步命令模块
 * @return 0成功，-1失败
 * @note 在系统初始化时调用一次
 */
int sync_cmd_init(void);

/**
 * @brief 执行单个同步命令（阻塞直到收到响应或超时）
 * @param sub_cmd 子命令码（来自 SUB_CMD 枚举）
 * @param result_buf 结果缓冲区，用于存储解析后的数据
 * @param buf_size 缓冲区大小
 * @return 命令执行结果
 * 
 * @example
 *   char sn[16] = {0};
 *   cmd_result_t result = sync_cmd_execute(SUB_CMD_VER, sn, sizeof(sn));
 *   if (result == CMD_RESULT_OK) {
 *       printf("SN: %s\n", sn);
 *   }
 */
cmd_result_t sync_cmd_execute(uint8_t sub_cmd, void *result_buf, uint16_t buf_size);

/**
 * @brief 批量执行命令序列
 * @param cmd_list 命令列表（SUB_CMD 数组）
 * @param cmd_count 命令数量
 * @param result_buffers 结果缓冲区指针数组（可为NULL）
 * @param buf_sizes 缓冲区大小数组（可为NULL）
 * @return CMD_RESULT_OK 全部成功，其他值表示第几个命令失败
 * 
 * @example
 *   uint8_t cmds[] = {SUB_CMD_VER, SUB_CMD_DEV_INFO, SUB_CMD_GET_DEV_KEY};
 *   void *bufs[] = {sn_buf, info_buf, key_buf};
 *   uint16_t sizes[] = {16, 128, 32};
 *   cmd_result_t result = sync_cmd_execute_sequence(cmds, 3, bufs, sizes);
 */
cmd_result_t sync_cmd_execute_sequence(const uint8_t *cmd_list, 
                                       uint8_t cmd_count,
                                       void **result_buffers,
                                       uint16_t *buf_sizes);

/**
 * @brief 通知响应到达（由接收处理函数调用）
 * @param data_type 数据类型（来自 DATA_TYPE 枚举）
 * @param data 数据指针
 * @param len 数据长度
 * @note 此函数在 mcu_comm.c 的 host_uart_data_para 中调用
 */
void sync_cmd_notify_response(uint8_t data_type, uint8_t *data, uint16_t len);

/**
 * @brief 获取结果码对应的字符串描述
 * @param result 结果码
 * @return 字符串描述
 */
const char* sync_cmd_result_str(cmd_result_t result);

/**
 * @brief 检查是否正在等待响应
 * @return true正在等待，false空闲
 */
bool sync_cmd_is_waiting(void);

/**
 * @brief 获取当前正在执行的命令
 * @return 当前命令码，如果没有执行则返回0
 */
uint8_t sync_cmd_current_cmd(void);

#ifdef __cplusplus
}
#endif

#endif /* __MCU_SYNC_CMD_H__ */
