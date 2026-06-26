/*
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Dynamic task/message queue interface.
 * Author: @CompanyNameTag
 * History:
 * 2025-02-03, Create file.
 */

/**
 * @file nqueue.h
 * @brief Dynamic queue
 *
 * In FreeRTOS you can sent messages on queues, for example between tasks.
 * These queues have their size set when the queues are created and therefore
 * have limited capacity or wasted space.  Getting the balance right is hard.
 *
 * These functions have most of the flexibility of FreeRTOS queues, but
 * without the limitation of having to size them when created.
 *
 * There are 2 types of queues defined:
 * - QUEUE
 * - TASK QUEUE
 *
 * A queue can be used almost anywhere a normal FreeRTOS queue can. Note that
 * the handle returned cannot be used in any FreeRTOS functions.
 *
 * Task Queues are an optimisation on these queues and have a lower runtime
 * and memory footprint.  They are used typically when a task is completely
 * driven by an input queue.  For example, the main loop in the task behaves
 * like
 *  MyTask
 *      forever loop
 *          Get Item From Queue
 *          Process Item
 *
 * This can be replaced with a call to this module, proving a callback.  The
 * callback is then called for every message received.  The main loop in the
 * task becomes
 *  MyCallback   Item
 *      Process Item
 *
 *  MyTask
 *      Initialisation if required
 *      ndynamic_task_queue_receive_processor   ...   MyCallback
 *
 * See much simpler.
 *
 */

#ifndef SRC_NQUEUE_NQUEUE_H_
#define SRC_NQUEUE_NQUEUE_H_

#include <stdbool.h>
#include "soc_types.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif /* __cplusplus */
#endif /* __cplusplus */

#ifndef USE_LITEOS
#define USE_LITEOS
#endif

#if !defined(ROBOT_TEST) && !defined(CXXTEST) && !defined(UT_TEST) && !defined(IT_TEST)
#define NORETURN  __attribute__ ((noreturn))
#else
#define NORETURN
#endif

typedef void *TaskHandle_t;
typedef struct tagNDYNAMIC_QUEUE* ndynamic_queue;
typedef struct tag_ndynamic_task_queue* ndynamic_task_queue;
typedef const struct tag_ndynamic_task_queue* ndynamic_task_queue_readonly;

/**
 * Header structure to include in messages sent via queues if they were created with payload_has_q_entry_header
 * set to true.
 */
typedef struct tag_ndynamic_queue_entry_header {
    struct tag_ndynamic_queue_entry_header* next;
} dynamic_queue_entry_header;

/**
 * Callback function for the dynamic queue.
 */
typedef void (*NDYNAMIC_QUEUE_CALLBACK)(void*, void*);

/**
 * Callback function for the Kernel Event.
 */
typedef void (*NDYNAMIC_KERNEL_CALLBACK)(void*);

/**
 * Callback function for the dynamic queue flush.
 * @return bool   Whether to keep flushing.
 */
typedef bool (*NDYNAMIC_QUEUE_FLUSH_CALLBACK)(void*, void*);

/**
 * Callback function for the dynamic queue decimation.
 * @param void*   Context
 * @param void*   Pointer to item
 * @param bool*   (Return) Pointer to boolean "keep" (true) or "discard" (false)
 * @return bool   Whether to keep decimating.
 */
typedef bool (*NDYNAMIC_QUEUE_DECIMATION_CALLBACK)(void*, void*, bool*);

/**
 * Create a task level queue.
 * @param payload_has_q_entry_header set to true of the payloads sent via the queue have dynamic_queue_entry_header
 *                                   at their start, false otherwise
 * @return handle to the created queue.
 */
extern ndynamic_task_queue ndynamic_task_queue_create(bool payload_has_q_entry_header);

/**
 * Set the task handle to notify when an entry is added to the queue.
 * @param tq handle to queue
 * @param task_to_notify task handle from xTaskCreate to set
 * @return true if successfully set, false otherwise
 */
extern bool ndynamic_task_queue_set_task_to_notify(ndynamic_task_queue tq, TaskHandle_t task_to_notify);

/**
 * Put a message on a task queue
 * @param tq the task queue to put message on
 * @param msg the message to send.
 * @return true if message was added to queue, false otherwise
 */
extern bool ndynamic_task_queue_send(ndynamic_task_queue tq, void* payload);

/**
 * Put a message at the front of a task queue
 * @param tq the task queue to put message on
 * @param msg the message to send.
 * @return true if message was added to queue, false otherwise
 */
extern bool ndynamic_task_queue_send_to_front(ndynamic_task_queue tq, void* payload);

/**
 * Put a message on a task queue
 * @param tq the task queue to put message on
 * @param msg the message to send.
 * @param x_higher_priority_task_woken indicates whether a higher priority task was awoken by the OS
 * @return true if message was added to queue, false otherwise
 */
extern bool ndynamic_task_queue_send_from_isr(ndynamic_task_queue tq, void* payload,
    uint32_t *x_higher_priority_task_woken);

/**
 * Check whether messages are waiting on a task queue
 * @param tq the task queue to check
 * @return true if messages are waiting in the queue, false otherwise
 */
extern bool ndynamic_task_queue_messages_waiting(ndynamic_task_queue_readonly tq);

/**
 * Get number of messages waiting on a task queue
 * @param tq the task queue to check
 * @return number of messages waiting in the queue
 */
extern uint32_t ndynamic_task_queue_num_messages_waiting(ndynamic_task_queue_readonly tq);

/**
 * Flush messages from a task queue by calling the callback with each queued message
 * @param tq the task queue to receive messages on
 * @param task_param parameter to pass to the callback function
 * @param cb callback "flush" function to call with the received message
 */
extern void ndynamic_task_queue_flush(ndynamic_task_queue tq, void* context, NDYNAMIC_QUEUE_FLUSH_CALLBACK cb);

/**
 * Decimate messages from a task queue by calling the callback with each queued message
 * @param tq the task queue to receive messages on
 * @param task_param parameter to pass to the callback function
 * @param cb callback "decimate" function to call with the received message, and decide whether to keep it
 */
extern void ndynamic_task_queue_decimate(ndynamic_task_queue tq, void* context,
    NDYNAMIC_QUEUE_DECIMATION_CALLBACK cb);

/**
 * Receive messages from a task queue and call the relevant callback with the received message
 * @param tq the task queue to receive messages on
 * @param task_param parameter to pass to the callback function
 * @param cb callback function to call with the received message
 * @return NOTE IT DOES NOT RETURN
 */
extern void ndynamic_task_queue_receive_processor(ndynamic_task_queue tq, void* context,
    void(*cb)(void* context, void* msg)) NORETURN;

/**
 * Receive messages from a group of task queues and call the relevant callbacks with the received message
 * @param num_queues the number of task queues
 * @param tqs pointer to array of task queues to receive messages on
 * @param contexts pointer to array of "context" parameters (indexed per task queue),
 *                 to pass to each respective callback function
 * @param callbacks pointer to array of callback functions (indexed per task queue), to call with the received message
 * @return NOTE IT DOES NOT RETURN
 */
extern void ndynamic_task_queue_group_receive_processor(uint32_t num_queues, const ndynamic_task_queue *tqs,
    void * const *contexts, const NDYNAMIC_QUEUE_CALLBACK *callbacks) NORETURN;
/**
 * Receive messages from a group of task queues and call the relevant callbacks with the received message
 * @param tq the task queue to receive messages on
 * @return NOTE IT DOES NOT RETURN
 */
extern void ndynamic_task_queue_destory(ndynamic_task_queue *tq);
extern void ndynamic_task_queue_group_destory(uint32_t num_queues, ndynamic_task_queue *tqs);
extern bool ndynamic_task_queue_message_flush_handle(void* context, void* msg_wrapper);

#ifdef __cplusplus
#if __cplusplus
}

#endif /* __cplusplus */
#endif /* __cplusplus */

#endif /* SRC_NQUEUE_NQUEUE_H_ */
