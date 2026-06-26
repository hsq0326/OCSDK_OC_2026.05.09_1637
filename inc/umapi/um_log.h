#ifndef __UM_LOG_H__
#define __UM_LOG_H__

#include <stdint.h>
#include <stdbool.h>


 typedef enum {
  UM_LL_VERBOSE = 0,
  UM_LL_NORMAL,
  UM_LL_WARNING,
  UM_LL_ERROR,
  UM_LL_DISABLE,
} um_log_level_e;

#define SERIAL_NUMBER_LEN 16
#define UART_LOG_MAX_LEN  180

#define UM_LOG_PRINT(level, fmt, ...)  do { um_log_printf(level, fmt, ##__VA_ARGS__); } while (0)
#define UM_LOG_ERROR(fmt, ...)   UM_LOG_PRINT(UM_LL_ERROR, fmt, ##__VA_ARGS__)
#define UM_LOG_DEBUG(fmt, ...)   UM_LOG_PRINT(UM_LL_WARNING, fmt, ##__VA_ARGS__)
#define UM_LOG_INFO(fmt, ...)    UM_LOG_PRINT(UM_LL_NORMAL, fmt, ##__VA_ARGS__)
#define UM_LOG_VERBOSE(fmt, ...) UM_LOG_PRINT(UM_LL_VERBOSE, fmt, ##__VA_ARGS__)

/**
 * @brief 设置 log 输出等级
 *
 * @param log_level [in]  g_um_log_level_e
 */
void um_log_level_set(um_log_level_e log_level);

/**
 * @brief 获取 log 输出等级
 *
 * @return log 输出等级
 */
int um_log_level_get(void);

/**
 * @brief 打印log信息
 *  
 * @param [in] log_level log等级,暂不支持，传入任意值即可
 * @param [in] fmt 格式化字符串
 * @param [in] ... 格式化字符串参数
 * 
 * @return 空
 * 
 * @details 本接口内部会申请一段180字节长度的buff用于组包log（不可传入超过180字节的数据。超过180字节时，接口会检查到数据错误，不会执行log打印） \n
 *          log通过DEBUG串口（DBG_RX DBG_TX）输出。本平台的DEBUG口为串口，频繁使用串口打印可能会影响系统功能 \n
 *          因为底层默认配置，此接口最多支持打印128字节（含OpenCPU标识“[ cmlog ][OPENCPU]:”）的log，故用户只能用此接口打印不超过108字节的log
 */
void um_log_printf(uint8_t log_level, const char *fmt, ...);


#endif /* __UM_LOG_H__ */