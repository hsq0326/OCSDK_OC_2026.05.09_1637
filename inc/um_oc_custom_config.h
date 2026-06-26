#ifndef __UM_OC_CUSTOM_CONFIG_H__
#define __UM_OC_CUSTOM_CONFIG_H__
#include <stdint.h>

/* Number of threads added by the customer. */
#define UM_OC_CUSTOM_THREAD_NUM 16

/* Number of timers added by the customer. */
#define UM_OC_CUSTOM_SWTIMER_NUM 0

/* Number of semaphore added by the customer. */
#define UM_OC_CUSTOM_SEM_NUM 8

/* Number of mutex added by the customer. */
#define UM_OC_CUSTOM_MUX_NUM 12

/* Number of queue added by the customer. */
#define UM_OC_CUSTOM_QUEUE_NUM 8

uint32_t um_get_oc_custom_thread_num(void);

uint32_t um_get_oc_custom_swtimer_num(void);

uint32_t um_get_oc_custom_sem_num(void);

uint32_t um_get_oc_custom_mux_num(void);

uint32_t um_get_oc_queue_mux_num(void);

#endif
