/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: logging mechanism with knowledge of the layers in the stack
 */
#ifndef STACK_MESSAGE_H
#define STACK_MESSAGE_H

#include "securec.h"
#include "stdint.h"
#include "stdlib.h"
#include "stdbool.h"
#include "soc_types.h"
#include "nqueue.h"

#ifdef BUILD_WITH_ARMV9
#define LOG_MSG_ID_DATA_SHIFT   16
#define LOG_MSG_ID_BYTE_MASK    0xFFFF

/**
 * This header is used for the log with customized structure.
 */
typedef struct {
    uint8_t     frame_start;        // OM_FRAME_DELIMITER
    uint8_t     func_type;          // determine how to parse msg_id
    uint16_t    msg_id_high;        // high 16bit of msg_id
    uint16_t    frame_len;          // sizeof(om_msg_adapt_header_stru_t) + msg_len
    uint16_t    msg_id_low;         // low 16bit of msg_id
} __attribute__((packed)) om_msg_custom_header_t;
#endif

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif
/* Define the sources and destinations between all layers of each module. */
typedef enum {
    LAYER_INVALID = 0,
    LAYER_CBB,
    LAYER_CBB_TPU,
    LAYER_PHY,
    LAYER_MAC_UL,
    LAYER_MAC_DL,
    LAYER_RLC_UL,
    LAYER_RLC_DL,
    LAYER_L2_UL,
    LAYER_L2_DL,
    LAYER_PDCP,
    LAYER_RRC,
    LAYER_EMM,
    LAYER_ESM,
    LAYER_MMC,
    LAYER_TAF,
    LAYER_LWIP,
    LAYER_USIM,
    LAYER_LPP,
    LAYER_SMS,
    LAYER_AT,
    LAYER_IMS,
    LAYER_IMSA,
    LAYER_LOG,
    LAYER_PROTO,
    LAYER_NAS,
    LAYER_APP,
    LAYER_UICC,
    LAYER_ROHC,
    LAYER_UE,
    LAYER_MONITOR,
    LAYER_MEM_TRANS,
    LAYER_RATE_ADAPT,
    NUM_STACK_LAYER = 64        /* Available layer ID must less than the butt value, limited by log filter. */
} stack_layer;
typedef stack_layer stack_layer_t;

typedef enum {
    PHY_WARNING_MSG_ID = 0,
    PHY_INFO_MSG_ID,
    PHY_ERROR_MSG_ID,
    PHY_NOTICE_MSG_ID,
    MAC_WARNING_MSG_ID,
    MAC_INFO_MSG_ID,
    MAC_ERROR_MSG_ID,
    MAC_NOTICE_MSG_ID,
    PDCP_WARNING_MSG_ID,
    PDCP_INFO_MSG_ID,
    PDCP_ERROR_MSG_ID,
    PDCP_NOTICE_MSG_ID,
    RLC_WARNING_MSG_ID,
    RLC_INFO_MSG_ID,
    RLC_ERROR_MSG_ID,
    RLC_NOTICE_MSG_ID,
    RRC_WARNING_MSG_ID,
    RRC_INFO_MSG_ID,
    RRC_ERROR_MSG_ID,
    RRC_NOTICE_MSG_ID,
    NAS_WARNING_MSG_ID,
    NAS_INFO_MSG_ID,
    NAS_ERROR_MSG_ID,
    NAS_NOTICE_MSG_ID,
    TAF_WARNING_MSG_ID,
    TAF_INFO_MSG_ID,
    TAF_ERROR_MSG_ID,
    TAF_NOTICE_MSG_ID,
    USIM_WARNING_MSG_ID,
    USIM_INFO_MSG_ID,
    USIM_ERROR_MSG_ID,
    USIM_NOTICE_MSG_ID,
    IMS_WARNING_MSG_ID,
    IMS_INFO_MSG_ID,
    IMS_ERROR_MSG_ID,
    IMS_NOTICE_MSG_ID,
    IMSA_WARNING_MSG_ID,
    IMSA_INFO_MSG_ID,
    IMSA_ERROR_MSG_ID,
    IMSA_NOTICE_MSG_ID
} msg_id_t;

/** This enum defines the logging level at which a given primitive is logged for tracing and debug. */
typedef enum {
    VERBOSITY_VERBOSE,
    VERBOSITY_NORMAL,
    VERBOSITY_WARNING,
    VERBOSITY_ERROR,
    NUM_VERBOSITY,
    VERBOSITY_CUSTOM /* Used to report back to the APPS core only, if not all layers use the same level! */
} message_verbosity_t;

/** Generic container for message id */
typedef uint32_t stack_msg_id;
typedef uint32_t nb_iot_earfcn;

/** Generic header used at the beginning of all inter-thread and logging primitives. */
typedef struct stack_message_header_t {
    stack_msg_id    message_id;     /*!< Globally unique ID. */
    stack_layer_t   src;            /*!< Sending layer. Only used in logging to draw MSCs. */
    stack_layer_t   dest;           /*!< Receiving layer. May be used by top level task to dispatch to layers. */
    uint16_t        length;         /*!< Length in octets of following data. */
}
stack_message_header_t;

/** Wrapper used to encapsulate an inter-task stack_message. */
typedef struct stack_message_wrapper_t {
    dynamic_queue_entry_header      queue_header;    /*!< Dynamic queue header (i.e. a pointer to next message) */
    uint32_t                          reference_count; /*!< Current number of users of / references to this wrapper */
    uint32_t                          time_us;         /*!< Timestamp message was generated (microseconds) */
    stack_message_header_t          msg;             /*!< Dummy stack message header */
}
stack_message_wrapper_t;

/** Generic 'empty' message type, i.e. an inter-thread primitive that contains only the generic header. */
typedef struct {
    stack_message_header_t  header; /*!< Generic message header. */
} stack_empty_message_t;

// Message ID bits:
#define MSG_LAYER_SHIFT 24
#define MSG_LAYER_MASK  0xff
#define msg_base(layer)     ((LAYER_ ## layer) << MSG_LAYER_SHIFT)   /* The top 8 bits of a message ID determine
                                                                        which layer owns the message. In practise,
                                                                        7 bits are available due to potential
                                                                        signed/unsigned issues. */
#define msg_get_base(id)    (((id) >> MSG_LAYER_SHIFT) & MSG_LAYER_MASK)


/* pull out a message id that is unique when taken with layer */
#define MSG_ID_MASK                0x3ff  /* 10 bits */
#define MSG_LOG_LOG_SHIFT          10
#define MSG_LOG_VERBOSITY_ID_SHIFT 14     /* top 2 bits. Used to make the log_id unique for messages
                                             that only differ by the verbosity bits */
#define msg_get_id(id) (((id) & MSG_ID_MASK) | \
                        (msg_get_verbosity(id) << MSG_LOG_VERBOSITY_ID_SHIFT) | \
                        (msg_get_log(id) << MSG_LOG_LOG_SHIFT))

/* Values below 2^24 are used for local events in an individual state machine */
#define is_external_fsm_event(x) ((x) >= (1 << MSG_LAYER_SHIFT))

#define MSG_VERBOSITY_SHIFT 22
#define MSG_VERBOSITY_MASK 0x3
#define msg_verbosity(v)    ((VERBOSITY_ ## v) << MSG_VERBOSITY_SHIFT)   /* The next 2 bits determine a verbosity
                                                                            for logging purposes. */
#define msg_get_verbosity(id) (((id) >> MSG_VERBOSITY_SHIFT) & MSG_VERBOSITY_MASK)

#define MSG_LOG_SHIFT 21
#define MSG_LOG_MASK 0x1
/* The next bit indicates whether this is an debug logging message (1) or an inter-layer message (0). */
#define MSG_LOG             (1 << MSG_LOG_SHIFT)
#define msg_get_log(id)     (((id) >> MSG_LOG_SHIFT) & MSG_LOG_MASK)

/** Fill in the header for a log or stack message */
#define msg_fill_header(name, type, id, source, destination) \
    msg_fill_header_explicit_size(name, id, source, destination, sizeof(type) - sizeof(stack_message_header_t))

/** Create a new FSM event (or message) on the stack, and initialise header.  Do not initialise non-header memory.
 */
#define new_fsm_event(name, type, id, source, destination) \
    new_msg_optional_init(name, type, id, source, destination, EXT_FALSE)

#define new_msg_optional_init(name, type, id, source, destination, init) \
    type name; \
    if (init) {if (memset_s(&(name), sizeof(type), 0, sizeof(type)) != 0) {}} \
    msg_fill_header((&(name)), type, id, source, destination)

/** Create a new FSM event (or message) on the stack.  Initialise entire message.
 */
#define new_init_fsm_event(name, type, id, source, destination) \
    new_msg_optional_init(name, type, id, source, destination, EXT_TRUE)

#define msg_fill_header_explicit_size(name, id, source, destination, payload_length) do { \
    (name)->header.src = source; \
    (name)->header.dest = destination; \
    (name)->header.message_id = id; \
    (name)->header.length = (uint16_t) (payload_length); \
} while (0)

#define new_stack_msg(wrapper, name, type, id, source, destination) \
    stack_message_wrapper_t * (wrapper) = \
        new_stack_msg_helper(id, source, destination, sizeof(type) - sizeof(stack_message_header_t)); \
    type * (name) = (type*)((uintptr_t)(&(wrapper)->msg)); \
    ext_unused(name)

#define new_stack_msg_no_panicking(wrapper, name, type, id, source, destination) \
    stack_message_wrapper_t * (wrapper) = \
        new_stack_msg_helper_no_panicking(id, source, destination, sizeof(type) - sizeof(stack_message_header_t)); \
    type * (name) = ((wrapper) != NULL) ? ((type*)((uintptr_t)(&(wrapper)->msg))) : NULL; \
    ext_unused(name)

#define wrap_stack_msg(wrapper, original_msg) \
        stack_message_wrapper_t * wrapper = wrap_stack_msg_helper((stack_message_header_t *)((uintptr_t)(original_msg)))

/** Create and initialise a new stack message on the heap.  Initialise entire message.
 */
#define new_init_stack_msg(wrapper, name, type, id, source, destination) \
    stack_message_wrapper_t *(wrapper) = \
        new_init_stack_msg_helper((stack_msg_id)(id), source, destination, \
            (sizeof(type) - sizeof(stack_message_header_t))); \
    type* (name) = (type*)((uintptr_t)(&(wrapper)->msg)); \
    ext_unused(name)

/** Duplicate an existing (wrapped) stack message on the heap.
 */
#define dup_stack_msg(wrapper, name, original_wrapper) \
    stack_message_wrapper_t * (wrapper) = dup_stack_msg_helper(original_wrapper); \
    stack_message_header_t * (name) = &(wrapper)->msg; \
    ext_unused(name)

#define new_stack_msg_explicit_size(wrapper, name, type, id, source, destination, message_size) \
    stack_message_wrapper_t * (wrapper) = new_stack_msg_helper(id, source, destination, message_size); \
    type * (name) = (type*)((uintptr_t)(&(wrapper)->msg)); \
    ext_unused(name)

/** Create and initialise a new stack message on the heap.  Initialise entire message.
 */
#define new_init_stack_msg_explicit_size(wrapper, name, type, id, source, destination, message_size) \
    stack_message_wrapper_t * wrapper = new_init_stack_msg_helper(id, source, destination, message_size); \
    type * (name) = (type*)((uintptr_t)(&(wrapper)->msg)); \
    ext_unused(name)

/** Duplicate an existing (wrapper-less) log message on the heap, adding a stack_message_wrapper_t.
 */
#define wrap_log_msg(wrapper, original_msg) \
    stack_message_wrapper_t * wrapper = wrap_log_msg_helper(&((original_msg)->header))

/** Create a new log message on the heap, and initialise header.  Do not initialise non-header memory.
 */
#define new_log_msg(wrapper, name, type, id, source, destination) \
    stack_message_wrapper_t * wrapper = \
        new_log_msg_helper(id, source, destination, sizeof(type) - sizeof(stack_message_header_t)); \
    type * (name) = (wrapper) ? (type*)((uintptr_t)(&(wrapper)->msg)) : NULL; \
    ext_unused(name)

/** Create and initialise a new log message on the heap.  Initialise entire message.
 */
#define new_init_log_msg(wrapper, name, type, id, source, destination) \
    stack_message_wrapper_t * wrapper = \
        new_init_log_msg_helper(id, source, destination, sizeof(type) - sizeof(stack_message_header_t)); \
    type * (name) = (wrapper) ? (type*)((uintptr_t)(&(wrapper)->msg)) : NULL; \
    ext_unused(name)

/** Create a new log message on the heap, and initialise header.  Do not initialise non-header memory.
 */
#define new_log_msg_explicit_size(wrapper, name, type, id, source, destination, message_size) \
    stack_message_wrapper_t * (wrapper) = new_log_msg_helper(id, source, destination, message_size); \
    type * (name) = (wrapper) ? (type*)((uintptr_t)(&(wrapper)->msg)) : NULL; \
    ext_unused(name)

/** Create and initialise a new log message on the heap.  Initialise entire message.
 */
#define new_init_log_msg_explicit_size(wrapper, name, type, id, source, destination, message_size) \
    stack_message_wrapper_t * wrapper = new_init_log_msg_helper(id, source, destination, message_size); \
    type * (name) = (wrapper) ? (type*)((uintptr_t)(&(wrapper)->msg)) : NULL; \
    ext_unused(name)

/** Send a message with parameters in a manner optimised for code space, at the cost of copying the message data at run
 * time.
 */
#define log_msg_compact(id, data) log_msg_compact_helper(id, (uint8_t*)&(data), sizeof(data))

stack_message_wrapper_t *new_init_stack_msg_helper(stack_msg_id id, stack_layer_t source, stack_layer_t destination,
                                                   uint16_t msg_length);
stack_message_wrapper_t *new_init_stack_msg_helper_no_panicking(stack_msg_id id, stack_layer_t source,
    stack_layer_t destination, uint16_t msg_length);
stack_message_wrapper_t *new_stack_msg_helper(stack_msg_id id, stack_layer_t source, stack_layer_t destination,
                                              uint16_t msg_length);
stack_message_wrapper_t *new_stack_msg_helper_no_panicking(stack_msg_id id, stack_layer_t source,
    stack_layer_t destination, uint16_t msg_length);
stack_message_wrapper_t *new_log_msg_helper(stack_msg_id id, stack_layer_t source, stack_layer_t destination,
                                            uint16_t msg_length);


stack_message_wrapper_t *new_init_log_msg_helper(stack_msg_id id, stack_layer_t source, stack_layer_t destination,
                                                 uint16_t msg_length);

stack_message_wrapper_t *wrap_stack_msg_helper(const stack_message_header_t *original_msg);
stack_message_wrapper_t *dup_stack_msg_helper(const stack_message_wrapper_t *original_wrapper);
stack_message_wrapper_t *wrap_log_msg_helper(const stack_message_header_t *original_msg);

void log_msg_compact_helper(stack_msg_id id, const uint8_t *data, uint16_t len);

void log_message(stack_message_wrapper_t *wrapper);
void log_message_id(stack_msg_id id);

void wrapper_inc_refcount(stack_message_wrapper_t *wrapper);
void wrapper_dec_refcount(stack_message_wrapper_t *wrapper);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif
