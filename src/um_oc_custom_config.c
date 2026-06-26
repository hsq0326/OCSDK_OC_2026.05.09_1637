#include "um_oc_custom_config.h"

/* Number of threads added by the customer. */
uint32_t um_get_oc_custom_thread_num(void)
{
    return UM_OC_CUSTOM_THREAD_NUM;
}

/* Number of timers added by the customer. */
uint32_t um_get_oc_custom_swtimer_num(void)
{
    return UM_OC_CUSTOM_SWTIMER_NUM;
}

/* Number of semaphore added by the customer. */
uint32_t um_get_oc_custom_sem_num(void)
{
    return UM_OC_CUSTOM_SEM_NUM;
}

/* Number of mutex added by the customer. */
uint32_t um_get_oc_custom_mux_num(void)
{
    return UM_OC_CUSTOM_MUX_NUM;
}

/* Number of queue added by the customer. */
uint32_t um_get_oc_queue_mux_num(void)
{
    return UM_OC_CUSTOM_QUEUE_NUM;
}