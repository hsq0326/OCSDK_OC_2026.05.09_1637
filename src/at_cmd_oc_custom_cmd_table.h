/*
 * Copyright (c) CompanyNameMagicTag 2023-2023. All rights reserved.
 * Description: struction of AT command and public function
 */

#ifndef AT_CMD_OC_CUSTOM_CMD_TABLE_H
#define AT_CMD_OC_CUSTOM_CMD_TABLE_H

#include "at.h"

typedef struct {
    uint32_t                para_map;
    const uint8_t           *param1;
    int32_t                 param2; /* Range: 0..1 */
    const uint8_t           *param3; /*    Length: 20 */
} ocdemo_args_t;

typedef struct {
    uint32_t                para_map;
    int32_t                 test_id; /* Range 0 .. 10000 */
} octest_args_t;

typedef union {
    ocdemo_args_t        ocdemo;
    octest_args_t        octest;
} oc_custom_cmd_args_t;

/* AT OCDEMO Command */
at_ret_t at_handle_ocdemo_cmd_set(const ocdemo_args_t *args);
at_ret_t at_handle_ocdemo_cmd_read(void);
at_ret_t at_handle_ocdemo_cmd_test(void);

/* AT OCTEST Command */
at_ret_t at_handle_octest_cmd_exc(void);
at_ret_t at_handle_octest_cmd_set(const octest_args_t *args);
at_ret_t at_handle_octest_cmd_read(void);
at_ret_t at_handle_octest_cmd_test(void);

const uint8_t * const g_ocdemo_param1_values[] = {
    (uint8_t *)"TYPE1",
    (uint8_t *)"TYPE2"
};
const at_para_parse_syntax_t g_ocdemo_syntax[] = {
    {
        .type = AT_SYNTAX_TYPE_STRING,
        .last = false,
        .attribute = AT_SYNTAX_ATTR_LIST_VALUE | AT_SYNTAX_ATTR_QUOTATION_OMITTED,
        .offset = offsetof(ocdemo_args_t, param1),
        .entry = {
            .string_list = {
                .num = 2,
                .values = g_ocdemo_param1_values
            }
        }
    },
    {
        .type = AT_SYNTAX_TYPE_INT,
        .last = false,
        .attribute = AT_SYNTAX_ATTR_AT_MIN_VALUE | AT_SYNTAX_ATTR_AT_MAX_VALUE,
        .offset = offsetof(ocdemo_args_t, param2),
        .entry = {
            .int_range = {
                .min_val = 0,
                .max_val = 1
            }
        }
    },
    {
        .type = AT_SYNTAX_TYPE_STRING,
        .last = true,
        .attribute = AT_SYNTAX_ATTR_MAX_LENGTH | AT_SYNTAX_ATTR_QUOTATION_OMITTED,
        .offset = offsetof(ocdemo_args_t, param3),
        .entry = {
            .string = {
                .max_length = 20
            }
        }
    }
};

const at_para_parse_syntax_t g_octest_syntax[] = {
    {
        .type = AT_SYNTAX_TYPE_INT,
        .last = true,
        .attribute = AT_SYNTAX_ATTR_AT_MIN_VALUE | AT_SYNTAX_ATTR_AT_MAX_VALUE,
        .offset = offsetof(octest_args_t, test_id),
        .entry = {
            .int_range = {
                .min_val = 0,
                .max_val = 10000
            }
        }
    }
};

const at_cmd_entry_t g_oc_custom_cmd_parse_table[] = {
    {
        "OCDEMO",
        9900,
        0,
        g_ocdemo_syntax,
        NULL,
        (at_set_func_t)at_handle_ocdemo_cmd_set,
        at_handle_ocdemo_cmd_read,
        at_handle_ocdemo_cmd_test,
    },
    {
        "OCTEST",
        9901,
        0,
        g_octest_syntax,
        at_handle_octest_cmd_exc,
        (at_set_func_t)at_handle_octest_cmd_set,
        at_handle_octest_cmd_read,
        at_handle_octest_cmd_test,
    },
};


#endif  /* AT_CMD_OC_CUSTOM_CMD_TABLE_H */
