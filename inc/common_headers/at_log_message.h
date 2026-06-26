/*
 * Copyright (c) CompanyNameMagicTag 2024-2024. All rights reserved.
 */

#ifndef AT_LOG_MESSAGE_H
#define AT_LOG_MESSAGE_H
#include "stack_message.h"


#define AT_LOG_MAX_LEN 3000

#define AT_LOG_LEVEL_VERBOSE  0
#define AT_LOG_LEVEL_NORMAL   1
#define AT_LOG_LEVEL_WARNING  2
#define AT_LOG_LEVEL_ERROR    3

typedef enum {
    AT_LOG_VERBOSE = msg_base(AT) | MSG_LOG | msg_verbosity(VERBOSE),
    AT_LOG_NORMAL = msg_base(AT) | MSG_LOG | msg_verbosity(NORMAL),
    AT_LOG_WARNING = msg_base(AT) | MSG_LOG | msg_verbosity(WARNING),
    AT_LOG_ERROR = msg_base(AT) | MSG_LOG | msg_verbosity(ERROR),
} at_log_id_t;

typedef struct {
    stack_message_header_t   header;
    char message_data[AT_LOG_MAX_LEN];
} at_log_normal_t;

typedef at_log_normal_t at_log_verbose_t;
typedef at_log_normal_t at_log_warning_t;
typedef at_log_normal_t at_log_error_t;

#endif