/**
 * @file mcu_sync_cmd.c
 * @brief 同步命令执行模块 - 用于初始化阶段顺序执行命令并等待响应
 * 
 * 特性：
 * - 使用 send2slave 发送命令
 * - 直接使用 mcu_comm.h 中的 SUB_CMD 枚举
 * - 支持超时重试
 * - 支持批量命令序列执行
 */

#include "mcu_sync_cmd.h"
#include "mcu_comm.h"
#include "um_uart.h"
#include "um_os.h"
#include "um_sys.h"
#include "string.h"
#include "stdlib.h"
#include "db.h"

/* 事件标志定义 */
#define EVENT_RSP_RECEIVED      0x00000001

/* 静态变量 */
static sync_cmd_ctx_t s_cmd_ctx;
static osEventFlagsId_t s_cmd_event = NULL;
static osMutexId_t s_cmd_mutex = NULL;

/* 前向声明解析函数 */
static int parse_sn_response(uint8_t *data, uint16_t len, void *out_buf, uint16_t buf_size);
static int parse_dev_info_response(uint8_t *data, uint16_t len, void *out_buf, uint16_t buf_size);
static int parse_dev_key_response(uint8_t *data, uint16_t len, void *out_buf, uint16_t buf_size);

/* 命令表定义 - 直接使用 SUB_CMD */
static const sync_cmd_def_t s_cmd_table[] = {
    /* SUB_CMD_VER (0x06): 获取序列号 - 55 00 A0 08 00 06 7B EF */
    {
        .sub_cmd = SUB_CMD_VER,
        .timeout_ms = 1000,
        .max_retry = 3,
        .rsp_data_type = DATA_SN,
        .min_rsp_len = 10,
        .parse_fn = parse_sn_response
    },
    /* SUB_CMD_DEV_INFO (0x0D): 获取设备信息 - 55 00 A0 08 00 0D 10 5E */
    {
        .sub_cmd = SUB_CMD_DEV_INFO,
        .timeout_ms = 1000,
        .max_retry = 3,
        .rsp_data_type = DATA_DEV_INFO,
        .min_rsp_len = 17,
        .parse_fn = parse_dev_info_response
    },
    /* SUB_CMD_GET_DEV_KEY (0x4D): 获取设备Key - 55 00 A0 08 00 4D D4 16 */
    {
        .sub_cmd = SUB_CMD_GET_DEV_KEY,
        .timeout_ms = 1000,
        .max_retry = 3,
        .rsp_data_type = DATA_GET_DEV_KEY,
        .min_rsp_len = 32,
        .parse_fn = parse_dev_key_response
    }
};

#define CMD_TABLE_SIZE (sizeof(s_cmd_table) / sizeof(s_cmd_table[0]))

/**
 * @brief 解析SN响应
 * @param data 响应数据（不含data_type字节）
 * @param len 数据长度
 * @param out_buf 输出缓冲区
 * @param buf_size 缓冲区大小
 * @return 0成功，-1失败
 */
static int parse_sn_response(uint8_t *data, uint16_t len, void *out_buf, uint16_t buf_size)
{
    if (len < 10 || buf_size < 11) {
        UM_DEBUG("parse_sn: len=%d too small or buf=%d too small\n", len, buf_size);
        return -1;
    }
    
    /* SN通常是10字节ASCII */
    memcpy(out_buf, data, 10);
    ((char*)out_buf)[10] = '\0';
    
    UM_DEBUG("parse_sn: SN=%s\n", (char*)out_buf);
    return 0;
}

/**
 * @brief 解析设备信息响应
 */
static int parse_dev_info_response(uint8_t *data, uint16_t len, void *out_buf, uint16_t buf_size)
{
    if (len == 0 || buf_size < len + 1) {
        UM_DEBUG("parse_dev_info: len=%d, buf_size=%d\n", len, buf_size);
        return -1;
    }
    
    memcpy(out_buf, data, len);
    ((uint8_t*)out_buf)[len] = '\0';
    
    UM_DEBUG("parse_dev_info: len=%d\n", len);
    return 0;
}

/**
 * @brief 解析设备Key响应
 */
static int parse_dev_key_response(uint8_t *data, uint16_t len, void *out_buf, uint16_t buf_size)
{
    if (len == 0 || buf_size < len + 1) {
        UM_DEBUG("parse_dev_key: len=%d, buf_size=%d\n", len, buf_size);
        return -1;
    }
    
    memcpy(out_buf, data, len);
    ((uint8_t*)out_buf)[len] = '\0';
    
    UM_DEBUG("parse_dev_key: len=%d\n", len);
    return 0;
}

/**
 * @brief 查找命令定义
 */
static const sync_cmd_def_t* find_cmd_def(uint8_t sub_cmd)
{
    for (uint8_t i = 0; i < CMD_TABLE_SIZE; i++) {
        if (s_cmd_table[i].sub_cmd == sub_cmd) {
            return &s_cmd_table[i];
        }
    }
    return NULL;
}

/*=============================================================================
 * 接口函数实现
 *============================================================================*/
int sync_cmd_uninit(void)
{
    if(s_cmd_event != NULL){
        osEventFlagsDelete(s_cmd_event);
    }  
    if (s_cmd_mutex != NULL) {
        osMutexDelete(s_cmd_mutex);
    }
    if (s_cmd_ctx.rsp_buffer != NULL) {
        free(s_cmd_ctx.rsp_buffer);
    }
    return 0;
}
int sync_cmd_init(void)
{
    if (s_cmd_event == NULL) {
        s_cmd_event = osEventFlagsNew(NULL);
        if (s_cmd_event == NULL) {
            UM_DEBUG("sync_cmd_init: create event failed\n");
            return -1;
        }
    }

    if (s_cmd_mutex == NULL) {
        s_cmd_mutex = osMutexNew(NULL);
        if (s_cmd_mutex == NULL) {
            UM_DEBUG("sync_cmd_init: create mutex failed\n");
            return -1;
        }
    }
    
    memset(&s_cmd_ctx, 0, sizeof(s_cmd_ctx));
    
    /* 分配响应缓冲区 */
    if (s_cmd_ctx.rsp_buffer == NULL) {
        s_cmd_ctx.rsp_buffer = (uint8_t*)malloc(SYNC_CMD_RSP_BUF_SIZE);
        if (s_cmd_ctx.rsp_buffer == NULL) {
            UM_DEBUG("sync_cmd_init: malloc failed\n");
            return -1;
        }
    }
    
    s_cmd_ctx.rsp_buf_size = SYNC_CMD_RSP_BUF_SIZE;
    s_cmd_ctx.waiting_rsp = false;
    s_cmd_ctx.current_cmd = 0;
    
    UM_DEBUG("sync_cmd_init: success\n");
    return 0;
}

cmd_result_t sync_cmd_execute(uint8_t sub_cmd, void *result_buf, uint16_t buf_size)
{
    unused(result_buf);
    unused(buf_size);
    const sync_cmd_def_t *cmd_def = find_cmd_def(sub_cmd);
    
    if (cmd_def == NULL) {
        UM_DEBUG("sync_cmd_execute: unknown sub_cmd 0x%02X\n", sub_cmd);
        return CMD_RESULT_INVALID_CMD;
    }
    
    osMutexAcquire(s_cmd_mutex, osWaitForever);
    
    cmd_result_t result = CMD_RESULT_MAX_RETRY_EXCEED;
    uint8_t send_data = sub_cmd;
    #if 1
    for (uint8_t retry = 0; retry < cmd_def->max_retry; retry++) {
        /* 重置状态 */
        s_cmd_ctx.current_cmd = sub_cmd;
        s_cmd_ctx.waiting_rsp = true;
        s_cmd_ctx.rsp_received = false;
        s_cmd_ctx.rsp_len = 0;
        s_cmd_ctx.expected_data_type = cmd_def->rsp_data_type;
        osEventFlagsClear(s_cmd_event, 0xFFFFFFFF);
        
        /* 发送命令 - 使用 send2slave */
        /* send2slave(data, size, dataType, card_type) */
        send2slave(&send_data, 1, sub_cmd, 0);
        
        UM_DEBUG("sync_cmd: send cmd 0x%02X, wait rsp type 0x%02X (retry %d/%d)...\n", 
                 sub_cmd, cmd_def->rsp_data_type, retry + 1, cmd_def->max_retry);
        
        /* 等待响应 */
        uint32_t flags = osEventFlagsWait(s_cmd_event, 
                                          EVENT_RSP_RECEIVED,
                                          osFlagsWaitAny, 
                                          cmd_def->timeout_ms);
        
        if (flags & EVENT_RSP_RECEIVED) {
            /* 收到响应 */
            if (s_cmd_ctx.rsp_len >= cmd_def->min_rsp_len) {
                if (cmd_def->parse_fn != NULL) {
                    if (cmd_def->parse_fn(s_cmd_ctx.rsp_buffer, s_cmd_ctx.rsp_len, 
                                          result_buf, buf_size) == 0) {
                        result = CMD_RESULT_OK;
                        UM_DEBUG("sync_cmd: cmd 0x%02X success, len=%d\n", 
                                sub_cmd, s_cmd_ctx.rsp_len);
                        break;
                    } else {
                        result = CMD_RESULT_INVALID_RSP;
                        UM_DEBUG("sync_cmd: cmd 0x%02X parse failed\n", sub_cmd);
                    }
                } else {
                    /* 无解析函数，直接拷贝 */
                    uint16_t copy_len = (s_cmd_ctx.rsp_len < buf_size) ? 
                                        s_cmd_ctx.rsp_len : buf_size - 1;
                    if (result_buf != NULL && buf_size > 0) {
                        memcpy(result_buf, s_cmd_ctx.rsp_buffer, copy_len);
                        ((uint8_t*)result_buf)[copy_len] = '\0';
                    }
                    result = CMD_RESULT_OK;
                    break;
                }
            } else {
                result = CMD_RESULT_INVALID_RSP;
                UM_DEBUG("sync_cmd: cmd 0x%02X rsp too short: %d < %d\n", 
                        sub_cmd, s_cmd_ctx.rsp_len, cmd_def->min_rsp_len);
            }
        } else {
            result = CMD_RESULT_TIMEOUT;
            UM_DEBUG("sync_cmd: cmd 0x%02X timeout\n", sub_cmd);
        }
        
        /* 重试间隔 */
        osDelay(100);
    }
    #else
    send2slave(&send_data, 1, sub_cmd, 0);
    #endif
    s_cmd_ctx.waiting_rsp = false;
    s_cmd_ctx.current_cmd = 0;
    osMutexRelease(s_cmd_mutex);
    
    return result;
}

cmd_result_t sync_cmd_execute_sequence(const uint8_t *cmd_list, 
                                       uint8_t cmd_count,
                                       void **result_buffers,
                                       uint16_t *buf_sizes)
{
    cmd_result_t result;
    
    for (uint8_t i = 0; i < cmd_count; i++) {
        void *buf = (result_buffers != NULL && result_buffers[i] != NULL) ? 
                    result_buffers[i] : NULL;
        uint16_t buf_size = (buf_sizes != NULL) ? buf_sizes[i] : 0;
        
        result = sync_cmd_execute(cmd_list[i], buf, buf_size);
        
        if (result != CMD_RESULT_OK) {
            UM_DEBUG("sync_cmd_sequence: cmd 0x%02X failed at index %d, result=%d\n", 
                    cmd_list[i], i, result);
            return result;
        }
    }
    
    return CMD_RESULT_OK;
}

void sync_cmd_notify_response(uint8_t data_type, uint8_t *data, uint16_t len)
{
    if (!s_cmd_ctx.waiting_rsp) {
        return;
    }
    
    /* 检查数据类型是否匹配期望值 */
    if (data_type != s_cmd_ctx.expected_data_type) {
        UM_DEBUG("sync_cmd_notify: type mismatch, expect 0x%02X, got 0x%02X\n",
                s_cmd_ctx.expected_data_type, data_type);
        return;
    }
    
    /* 保存响应数据 */
    if (len > s_cmd_ctx.rsp_buf_size) {
        len = s_cmd_ctx.rsp_buf_size;
    }
    
    if (data != NULL && len > 0) {
        memcpy(s_cmd_ctx.rsp_buffer, data, len);
    }
    
    s_cmd_ctx.rsp_len = len;
    s_cmd_ctx.rsp_received = true;
    
    /* 通知等待任务 */
    osEventFlagsSet(s_cmd_event, EVENT_RSP_RECEIVED);
    
    UM_DEBUG("sync_cmd_notify: rsp received, type=0x%02X, len=%d\n", data_type, len);
}

const char* sync_cmd_result_str(cmd_result_t result)
{
    switch (result) {
        case CMD_RESULT_OK: return "OK";
        case CMD_RESULT_TIMEOUT: return "TIMEOUT";
        case CMD_RESULT_INVALID_CMD: return "INVALID_CMD";
        case CMD_RESULT_INVALID_RSP: return "INVALID_RSP";
        case CMD_RESULT_SEND_FAILED: return "SEND_FAILED";
        case CMD_RESULT_MAX_RETRY_EXCEED: return "MAX_RETRY_EXCEED";
        default: return "UNKNOWN";
    }
}

bool sync_cmd_is_waiting(void)
{
    return s_cmd_ctx.waiting_rsp;
}

uint8_t sync_cmd_current_cmd(void)
{
    return s_cmd_ctx.current_cmd;
}
