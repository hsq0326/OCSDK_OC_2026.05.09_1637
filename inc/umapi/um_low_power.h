#ifndef _UM_LOW_POWER_H
#define _UM_LOW_POWER_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    UM_NOT_ALLOW_SLEEP_MODE = 0,     /*!< 不允许进入休眠（低功耗） */
    UM_ALLOW_SLEEP_MODE = 1          /*!< 满足休眠条件时允许进入休眠（低功耗） */
} um_low_power_mode_e;

/**
 * @brief 功耗相关的模块的ID
 * @details 功耗相关的模块的ID
 *
 */
typedef enum {
    UM_PM_ID_ADAPTER,   // 0
    UM_PM_ID_SYS,       // 1
    UM_PM_ID_MEM_SHARE, // 2
    UM_PM_ID_MEM_HW,    // 3
    UM_PM_ID_OS,        // 4
    UM_PM_ID_DMA,       // 5
    UM_PM_ID_UART,      // 6
    UM_PM_ID_SPI,       // 7
    UM_PM_ID_I2C,       // 8
    UM_PM_ID_PWM,       // 9
    UM_PM_ID_IPC,       // 10
    UM_PM_ID_DEBUG,     // 11
    UM_PM_ID_ADC,       // 12
    UM_PM_ID_DFX,       // 13
    UM_PM_ID_UICC,      // 14
    UM_PM_ID_USB,       // 15
    UM_PM_ID_SIO,       // 16
    UM_PM_ID_PROTOCOL,  // 17
    UM_PM_ID_RPC,       // 18
    UM_PM_ID_LOG,       // 19
    UM_PM_ID_MAX        // 20
}um_power_module_id_e;

/**
 * @brief 初始化睡眠模式
 * @details 初始化睡眠模式
 *
 */
void sleep_mode_init(void);

/**
 * @brief 设置低功耗模式
 * @details 设置低功耗模式
 * @param[in] mode 范围 um_low_power_mode_e
 * @param[in] save_flag 是否保存 0 : 不保存 1 保存
 *
 * @return 配置结果，0 : 成功， 其他：失败
 *
 */
int um_set_low_power_mode(uint8_t mode, uint8_t save_flag);

/**
 * @brief 获取低功耗模式
 * @details 获取低功耗模式
 * @param[out] mode 范围 um_low_power_mode_e
 *
 * @return 获取结果，0 : 成功， 其他：失败
 *
 */
int um_get_low_power_mode(uint8_t* mode);

/**
 * @brief 设置延迟休眠时间(满足延迟休眠条件后等待超过延迟时间后进休眠)
 * @details 设置延迟休眠时间
 * @param[out] sleep_delay_time  单位: 秒
 *
 */
void set_sleep_delay_time(uint32_t sleep_delay_time);

/**
 * @brief 获取延迟休眠时间
 * @details 获取延迟休眠时间
 *
 * @return 延迟休眠时间  单位: 秒
 *
 */
uint32_t get_sleep_delay_time(void);

/**
 * @brief 获取模块id阻止休眠的投票
 * @details 获取模块id阻止休眠的投票
 *
 * @param[in] id 范围 um_power_module_id_e
 * @return 0 不阻止休眠，阻止休眠的投票次数。
 *
 */
uint32_t um_pm_veto_get_id_cnt(uint8_t id);

/**
 * @brief 获取所有PM模块阻止休眠的情况
 * @details 获取所有PM模块阻止休眠的情况
 *
 * @return 0 不阻止休眠，每个bit位非0 表示对应的id 阻止休眠。
 *         如 0x8 ,表示 UM_PM_ID_MEM_HW 阻止休眠
 */
uint32_t um_pm_veto_get_all_id_status(void);

/**
 * @brief 设置wakeup_out引脚电平高低
 * @details 设置wakeup_out引脚电平高低
 *
 * @return 无
 */
void wakeup_out_level_set(uint8_t level);

/**
 * @brief 获取低功耗唤醒使能状态
 * @details 从内存中获取当前的低功耗唤醒功能使能状态。
 *          该状态为系统启动时从NV加载的值，并通过um_set_wakeup_enable函数保持同步。
 * @param[out] is_enable 唤醒使能状态指针
 *          - true: 唤醒功能使能
 *          - false: 唤醒功能禁用
 *
 * @return 执行结果
 *         - 0: 成功
 *         - 其他: 失败（如参数错误）
 *
 */
int um_get_low_wakeup_enable(bool *is_enable);

/**
 * @brief 设置低功耗唤醒使能状态
 * @details 设置低功耗唤醒功能的使能状态，并保存到NV存储中。
 *          设置成功后，内存中的状态值会同步更新。
 * @param[in] is_enable 要设置的唤醒使能状态
 *          - true: 使能唤醒功能
 *          - false: 禁用唤醒功能
 *
 * @return 设置结果
 *         - 0: 成功
 *         - 其他: 失败（如NV读写失败）
 */
int um_set_wakeup_enable(bool is_enable);


#ifdef CFG_QI_POS_ENABLE
void qsclk_set_mode(uint8_t mode);
#endif
#endif
