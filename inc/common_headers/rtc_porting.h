/**
 * Copyright (c) @CompanyNameMagicTag 2023-2023. All rights reserved. \n
 *
 * Description: Provides rtc port \n
 * Author: @CompanyNameTag \n
 * History: \n
 * 2023-03-02, Create file. \n
 */
#ifndef RTC_PORTING_H
#define RTC_PORTING_H


#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif /* __cplusplus */
#endif /* __cplusplus */

/**
 * @defgroup drivers_port_rtc RTC
 * @ingroup  drivers_port
 * @{
 */

#define RTC_CLOCK_MAX_NUM    4
#define MS_PER_S                    1000
#define US_PER_MS                   1000
#define MAX_UINT32                  0xFFFFFFFF
#define MAX_UINT64                  0xFFFFFFFFFFFFFFFFULL
#define RTC_BASE_ADDR                         0x30060000
#define RTC_0_BASE_ADDR                       (RTC_BASE_ADDR + 0x0)
#define RTC_1_BASE_ADDR                       (RTC_BASE_ADDR + 0x100)
#define RTC_2_BASE_ADDR                       (RTC_BASE_ADDR + 0x200)
#define RTC_3_BASE_ADDR                       (RTC_BASE_ADDR + 0x300)

/**
 * @if Eng
 * @brief  Definiton of the index of rtcs.
 * @else
 * @brief  rtc索引的定义.
 * @endif
 */
typedef enum {
    RTC_0,                            /*!< RTC0 index. */
    RTC_1,                            /*!< RTC1 index. */
    RTC_2,                            /*!< RTC2 index. */
    RTC_3,                            /*!< RTC3 index. */
    RTC_MAX_NUM = RTC_CLOCK_MAX_NUM
} rtc_index_t;

/**
 * @if Eng
 * @brief  Get the address of the rtc common regs.
 * @return The address of the rtc common regs.
 * @else
 * @brief  获取硬件定时器公共寄存器的基地址。
 * @return 硬件定时器公共寄存器的基地址。
 * @endif
 */
uintptr_t rtc_porting_comm_addr_get(void);

/**
 * @if Eng
 * @brief  Register irq for rtc.
 * @param  [in]  id rtc interrupt id.
 * @param  [in]  priority rtc interrupt priority.
 * @else
 * @brief  rtc注册中断。
 * @param  [in]  id 定时器中断ID。
 * @param  [in]  priority 定时器中断优先级。
 * @endif
 */
void rtc_port_register_irq(uint32_t id, uint16_t priority);

/**
 * @if Eng
 * @brief  Unregister irq for rtc.
 * @param  [in]  id rtc interrupt id.
 * @else
 * @brief  rtc去注册中断。
 * @param  [in]  id 定时器中断ID。
 * @endif
 */
void rtc_port_unregister_irq(uint32_t id);


/**
 * @}
 */

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif