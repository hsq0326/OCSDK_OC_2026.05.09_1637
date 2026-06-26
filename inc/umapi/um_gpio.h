/**
 * @file um_gpio.h
 * @brief GPIO (General Purpose Input/Output) 通用输入输出接口头文件
 * @details 提供GPIO引脚配置、电平控制、中断处理等功能的API接口
 * @version 1.0
 * @date 2025-07-07
 * @author unionman IOT
 *
 * @note 当前版本限制：
 *       - 支持30个GPIO引脚(GPIO0-GPIO29)
 *       - 部分平台可能不支持上下拉配置
 *       - 中断功能支持多种触发模式
 *
 * @copyright Copyright (c) 2025
 */

#ifndef __UM_GPIO_H__
#define __UM_GPIO_H__

#include <stdint.h>
#include <stdbool.h>
#include "um_errno.h"


/**
 * @defgroup GPIO_ENUMS GPIO枚举类型定义
 * @{
 */

/**
 * @brief GPIO引脚编号枚举
 * @details 定义系统中可用的GPIO引脚编号
 */
typedef enum{
    UM_GPIO_NUM_0 = 0,      /*!< GPIO引脚0 */
    UM_GPIO_NUM_1,          /*!< GPIO引脚1 */
    UM_GPIO_NUM_2,          /*!< GPIO引脚2 */
    UM_GPIO_NUM_3,          /*!< GPIO引脚3 */
    UM_GPIO_NUM_4,          /*!< GPIO引脚4 */
    UM_GPIO_NUM_5,          /*!< GPIO引脚5 */
    UM_GPIO_NUM_6,          /*!< GPIO引脚6 */
    UM_GPIO_NUM_7,          /*!< GPIO引脚7 */
    UM_GPIO_NUM_8,          /*!< GPIO引脚8 */
    UM_GPIO_NUM_9,          /*!< GPIO引脚9 */
    UM_GPIO_NUM_10,         /*!< GPIO引脚10 */
    UM_GPIO_NUM_11,         /*!< GPIO引脚11 */
    UM_GPIO_NUM_12,         /*!< GPIO引脚12 */
    UM_GPIO_NUM_13,         /*!< GPIO引脚13 */
    UM_GPIO_NUM_14,         /*!< GPIO引脚14 */
    UM_GPIO_NUM_15,         /*!< GPIO引脚15 */
    UM_GPIO_NUM_16,         /*!< GPIO引脚16 */
    UM_GPIO_NUM_17,         /*!< GPIO引脚17 */
    UM_GPIO_NUM_18,         /*!< GPIO引脚18 */
    UM_GPIO_NUM_19,         /*!< GPIO引脚19 */
    UM_GPIO_NUM_20,         /*!< GPIO引脚20 */
    UM_GPIO_NUM_21,         /*!< GPIO引脚21 */
    UM_GPIO_NUM_22,         /*!< GPIO引脚22 */
    UM_GPIO_NUM_23,         /*!< GPIO引脚23 */
    UM_GPIO_NUM_24,         /*!< GPIO引脚24 */
    UM_GPIO_NUM_25,         /*!< GPIO引脚25 */
    UM_GPIO_NUM_26,         /*!< GPIO引脚26 */
    UM_GPIO_NUM_27,         /*!< GPIO引脚27 */
    UM_GPIO_NUM_28,         /*!< GPIO引脚28 */
    UM_GPIO_NUM_29,         /*!< GPIO引脚29 */
    UM_GPIO_NUM_30,         /*!< GPIO引脚30 */
    UM_GPIO_NUM_31,         /*!< GPIO引脚31 */
    UM_GPIO_NUM_32,         /*!< GPIO引脚32 */
    UM_GPIO_NUM_33,         /*!< GPIO引脚33 */
    UM_GPIO_NUM_34,         /*!< GPIO引脚34 */
    UM_GPIO_NUM_35,         /*!< GPIO引脚35 */
    UM_GPIO_NUM_36,         /*!< GPIO引脚36 */
    UM_GPIO_NUM_37,         /*!< GPIO引脚37 */
    UM_GPIO_NUM_38,         /*!< GPIO引脚38 */
    UM_GPIO_NUM_39,         /*!< GPIO引脚39 */
    UM_GPIO_NUM_40,         /*!< GPIO引脚40 */
    UM_GPIO_NUM_41,         /*!< GPIO引脚41 */
    UM_GPIO_NUM_42,         /*!< GPIO引脚42 */
    UM_GPIO_NUM_43,         /*!< GPIO引脚43 */
    UM_GPIO_NUM_44,         /*!< GPIO引脚44 */
    UM_GPIO_NUM_45,         /*!< GPIO引脚45 */
    UM_GPIO_NUM_46,         /*!< GPIO引脚46 */
    UM_GPIO_NUM_47,         /*!< GPIO引脚47 */
    UM_GPIO_NUM_48,         /*!< GPIO引脚48 */
    UM_GPIO_NUM_MAX         /*!< GPIO引脚总数 */
}um_gpio_num_e;


/**
 * @brief GPIO工作模式枚举
 * @details 定义GPIO引脚的工作模式
 */
typedef enum{
    UM_GPIO_MODE_ALTERNATE_0 = 0,
    UM_GPIO_MODE_ALTERNATE_1,
    UM_GPIO_MODE_ALTERNATE_2,
    UM_GPIO_MODE_ALTERNATE_3,
    UM_GPIO_MODE_ALTERNATE_4,
    UM_GPIO_MODE_ALTERNATE_5,
    UM_GPIO_MODE_ALTERNATE_6,
    UM_GPIO_MODE_ALTERNATE_7,
    UM_GPIO_MODE_ALTERNATE_MAX
}um_gpio_mode_e;

/**
 * @brief GPIO输入输出方向枚举
 * @details 定义GPIO引脚的数据方向
 */
typedef enum{
    UM_GPIO_DIRECTION_INPUT = 0,    /*!< 输入模式 - 引脚作为输入使用 */
    UM_GPIO_DIRECTION_OUTPUT,       /*!< 输出模式 - 引脚作为输出使用 */
}um_gpio_direction_e;

/**
 * @brief GPIO上下拉配置枚举
 * @details 定义GPIO引脚的上下拉电阻配置
 */
typedef enum{
    UM_GPIO_PULL_NONE = 0,      /*!< 无上下拉 - 高阻态 */
    UM_GPIO_PULL_UP,            /*!< 上拉 - 内部上拉电阻使能 */
    UM_GPIO_PULL_DOWN,          /*!< 下拉 - 内部下拉电阻使能 */
    UM_GPIO_STRONG_PULL_UP = 3, // only io0~io9 support
}um_gpio_pull_e;

/**
 * @brief GPIO中断触发模式枚举
 * @details 定义GPIO引脚的中断触发条件
 */
typedef enum{
    UM_GPIO_INT_TRIG_RISING = 0,    /*!< 上升沿触发中断 */
    UM_GPIO_INT_TRIG_FALLING,       /*!< 下降沿触发中断 */
    UM_GPIO_INT_TRIG_BOTH_EDGES,    /*!< 双边沿触发中断 */
    UM_GPIO_INT_TRIG_HIGH,          /*!< 高电平触发中断 */
    UM_GPIO_INT_TRIG_LOW,           /*!< 低电平触发中断 */
}um_gpio_interrupt_e;

/**
 * @brief GPIO电平状态枚举
 * @details 定义GPIO引脚的电平状态
 */
typedef enum{
    UM_GPIO_LEVEL_LOW = 0,      /*!< 低电平 - 逻辑0 */
    UM_GPIO_LEVEL_HIGH,         /*!< 高电平 - 逻辑1 */
}um_gpio_level_e;

/**
 * @brief GPIO使能
 * @details 定义GPIO引脚的使能状态
 */
typedef enum {
    UM_GPIO_IE_0    = 0,  //去使能
    UM_GPIO_IE_1    = 1,  //使能
    UM_GPIO_IE_MAX
} um_gpio_ie_t;

/**
 * @brief GPIO控制命令枚举
 * @details 定义GPIO ioctl操作的命令码
 */
typedef enum{
    UM_GPIO_CMD_SET_PULL = 0,       /*!< 设置上下拉配置命令码 */
    UM_GPIO_CMD_GET_PULL,           /*!< 获取上下拉配置命令码 */
    UM_GPIO_CMD_SET_LEVEL,          /*!< 设置电平状态命令码 */
    UM_GPIO_CMD_GET_LEVEL,          /*!< 获取电平状态命令码 */
    UM_GPIO_CMD_SET_DIRECTION,      /*!< 设置输入输出方向命令码 */
    UM_GPIO_CMD_GET_DIRECTION,      /*!< 获取输入输出方向命令码 */
} um_gpio_cmd_e;

/** @} */

/**
 * @defgroup GPIO_STRUCTS GPIO结构体定义
 * @{
 */

/**
 * @brief GPIO配置结构体
 * @details 用于配置GPIO引脚的工作参数
 */
typedef struct{
    um_gpio_mode_e      mode;       /*!< GPIO工作模式*/
    um_gpio_direction_e direction;  /*!< 输入输出方向配置 */
    um_gpio_pull_e      pull;       /*!< 上下拉电阻配置 */
} um_gpio_cfg_t;

/**
 * @brief GPIO状态信息结构体
 * @details 用于获取GPIO引脚的状态信息
 */
typedef struct{
    um_gpio_direction_e direction;      /*!< 当前方向配置 */
    um_gpio_pull_e      pull;           /*!< 当前上下拉配置 */
    um_gpio_level_e     level;          /*!< 当前电平状态 */
    bool                interrupt_enabled; /*!< 中断是否使能 */
    um_gpio_interrupt_e interrupt_mode; /*!< 中断触发模式 */
} um_gpio_info_t;

/** @} */





/**
 * @defgroup GPIO_FUNCTIONS GPIO函数接口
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
 * @brief GPIO事件回调函数类型定义
 * @param[in] pin 触发中断的GPIO引脚编号
 * @param[in] param 回调参数
 */
typedef void (*gpio_event_t)(um_gpio_num_e pin, uint32_t param);

/**
 * @brief 初始化GPIO引脚
 * @details 配置指定GPIO引脚的工作参数
 *
 * @param[in] num GPIO引脚编号，参见 @ref um_gpio_num_e
 * @param[in] cfg GPIO配置参数，不能为NULL
 * @note 使用GPIO引脚前必须先调用此函数进行初始化
 * @warning cfg参数不能为NULL，否则返回参数错误
 *
 */
EXTERN int32_t um_gpio_init(um_gpio_num_e num, const um_gpio_cfg_t *cfg);

/**
 * @brief 设置GPIO输出电平
 * @details 设置指定GPIO引脚的输出电平状态
 *
 * @param[in] num   GPIO引脚编号，参见 @ref um_gpio_num_e
 * @param[in] level 要设置的电平状态，参见 @ref um_gpio_level_e
 *
 * @note 只有配置为输出模式的引脚才能设置电平
 *
 */
EXTERN int32_t um_gpio_set_level(um_gpio_num_e num, um_gpio_level_e level);

/**
 * @brief 获取GPIO电平状态
 * @details 读取指定GPIO引脚的当前电平状态
 *
 * @param[in]  num   GPIO引脚编号，参见 @ref um_gpio_num_e
 * @param[out] level 电平状态输出缓冲区，不能为NULL
 *
 * @return 操作结果，参见 @ref um_err_code_e
 */
EXTERN int32_t um_gpio_get_level(um_gpio_num_e num, um_gpio_level_e *level);

/**
 * @brief 读取GPIO输入电平状态
 * @details 读取指定GPIO引脚的实际输入电平（适用于输入模式的引脚）
 *
 * @param[in]  num   GPIO引脚编号，参见 @ref um_gpio_num_e
 * @param[out] level 输入电平状态输出缓冲区，不能为NULL
 *
 * @return 操作结果，参见 @ref um_err_code_e
 */
EXTERN int32_t um_gpio_get_input_level(um_gpio_num_e num, um_gpio_level_e *level);

/**
 * @brief 设置GPIO引脚复用模式
 * @details 配置指定GPIO引脚的复用功能模式
 *
 * @param[in] num  GPIO引脚编号，参见 @ref um_gpio_num_e
 * @param[in] mode 复用模式，参见 @ref um_gpio_mode_e
 *
 * @return 操作结果，参见 @ref um_err_code_e
 */
EXTERN int32_t um_gpio_set_mode(um_gpio_num_e num, um_gpio_mode_e mode);

/**
 * @brief 获取GPIO引脚复用模式
 * @details 读取指定GPIO引脚当前的复用功能模式
 *
 * @param[in]  num  GPIO引脚编号，参见 @ref um_gpio_num_e
 * @param[out] mode 复用模式输出缓冲区，不能为NULL
 *
 * @return 操作结果，参见 @ref um_err_code_e
 */
EXTERN int32_t um_gpio_get_mode(um_gpio_num_e num, um_gpio_mode_e *mode);

/**
 * @brief 设置GPIO上下拉配置
 * @details 配置指定GPIO引脚的上下拉电阻
 *
 * @param[in] num  GPIO引脚编号，参见 @ref um_gpio_num_e
 * @param[in] type 上下拉类型，参见 @ref um_gpio_pull_e
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @note 部分平台可能不支持上下拉配置功能
 */
EXTERN int32_t um_gpio_set_pull(um_gpio_num_e num, um_gpio_pull_e type);

/**
 * @brief 获取GPIO上下拉配置
 * @details 读取指定GPIO引脚的上下拉电阻配置
 *
 * @param[in]  num  GPIO引脚编号，参见 @ref um_gpio_num_e
 * @param[out] type 上下拉类型输出缓冲区，不能为NULL
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @note 部分平台可能不支持上下拉配置功能
 */
EXTERN int32_t um_gpio_get_pull(um_gpio_num_e num, um_gpio_pull_e *type);

/**
 * @brief 设置GPIO输入输出方向
 * @details 配置指定GPIO引脚的数据方向
 *
 * @param[in] num GPIO引脚编号，参见 @ref um_gpio_num_e
 * @param[in] dir 数据方向，参见 @ref um_gpio_direction_e
 *
 * @note 改变方向可能会影响引脚的电平状态
 */
EXTERN int32_t um_gpio_set_direction(um_gpio_num_e num, um_gpio_direction_e dir);

/**
 * @brief 获取GPIO输入输出方向
 * @details 读取指定GPIO引脚的数据方向配置
 *
 * @param[in]  num GPIO引脚编号，参见 @ref um_gpio_num_e
 * @param[out] dir 数据方向输出缓冲区，不能为NULL
 */
EXTERN int32_t um_gpio_get_direction(um_gpio_num_e num, um_gpio_direction_e *dir);

/**
 * @brief 注册GPIO中断服务程序
 * @details 为指定GPIO引脚注册中断回调函数
 *
 * @param[in] num       GPIO引脚编号，参见 @ref um_gpio_num_e
 * @param[in] intr_mode 中断触发模式，参见 @ref um_gpio_interrupt_e
 * @param[in] event     中断回调函数，不能为NULL
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @note 注册后需要调用um_gpio_enable_isr使能中断
 * @warning 中断回调函数应尽量简短，避免长时间阻塞
 *
 */
EXTERN int32_t um_gpio_register_isr(um_gpio_num_e num, um_gpio_interrupt_e intr_mode, gpio_event_t event);

/**
 * @brief 使能GPIO中断
 * @details 使能指定GPIO引脚的中断功能
 *
 * @param[in] num GPIO引脚编号，参见 @ref um_gpio_num_e
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @note 使能前必须先注册中断服务程序
 */
EXTERN int32_t um_gpio_enable_isr(um_gpio_num_e num);

/**
 * @brief 禁用GPIO中断
 * @details 禁用指定GPIO引脚的中断功能
 *
 * @param[in] num GPIO引脚编号，参见 @ref um_gpio_num_e
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @note 禁用后中断不会触发，但中断服务程序仍然注册
 */
EXTERN int32_t um_gpio_disable_isr(um_gpio_num_e num);

/**
 * @brief  清除GPIO指定端口的中断。
 *
 * @param  [in]  pin IO， 参考 @ref um_gpio_num_e 。
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @endif
 */
EXTERN int32_t um_gpio_clear_isr(um_gpio_num_e num);

/**
 * @brief  去注册GPIO的中断。
 *
 * @param  [in]  pin IO， 参考 @ref um_gpio_num_e 。
 *
 * @return 操作结果，参见 @ref um_err_code_e
 * @endif
 */
EXTERN int32_t um_gpio_unregister_isr_func(um_gpio_num_e num);

/**
 * @brief GPIO控制接口
 * @details 通用的GPIO控制接口，支持多种控制命令
 *
 * @param[in] gpio_num GPIO引脚编号，参见 @ref um_gpio_num_e
 * @param[in] cmd      控制命令，参见 @ref um_gpio_cmd_e
 * @param[in,out] arg  命令参数，根据命令类型而定
 *
 * @return 操作结果，参见 @ref um_err_code_e
 */
EXTERN int32_t um_gpio_ioctl(um_gpio_num_e num, int32_t cmd, void *arg);

/** @} */

/**
 * @brief GPIO使能接口
 * @details 通用的GPIO使能接口
 *
 * @param[in] gpio_num GPIO引脚编号，参见 @ref um_gpio_num_e
 * @param[in] ie      使能标志，参见 @ref um_gpio_cmd_e
 *
 * @return 操作结果，参见 @ref um_err_code_e
 */
EXTERN int32_t um_gpio_ie_set(um_gpio_num_e num, um_gpio_ie_t ie);

#undef EXTERN
#ifdef __cplusplus
}
#endif

#endif /* __UM_GPIO_H__ */

/**
 * @}
 */
