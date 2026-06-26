#include <stdio.h>
#include <string.h>
#include "um_at_cmd_utils.h"
#include "at_cmd_oc_custom_cmd_table.h"
#include "um_oc_test_entry.h"

#define AT_MAX_DEMO_INFO_LEN        64

void at_cmd_oc_custom_table_register(void)
{
    size_t size = sizeof(g_oc_custom_cmd_parse_table);
    size_t table_len = sizeof(g_oc_custom_cmd_parse_table) / sizeof(g_oc_custom_cmd_parse_table[0]);
    (void)uapi_at_cmd_table_register(g_oc_custom_cmd_parse_table, table_len, size);
}

at_ret_t at_handle_ocdemo_cmd_set(const ocdemo_args_t *args)
{
    uint32_t value1 = 0;
    uint32_t value2 = 0;
    char rsp_string[AT_MAX_DEMO_INFO_LEN] = {0};
    if (args->para_map != (AT_CMD_ARGS_1 | AT_CMD_ARGS_2 | AT_CMD_ARGS_3)) {
        return AT_RET_CMD_PARA_ERROR;
    }
    if (strcmp((const char*)args->param1, "TYPE1") == 0) {
        value1++;
    }

    if (args->param2 == 1) {
        value2 = value1 + value2;
    }

    if (snprintf_s(rsp_string, AT_MAX_DEMO_INFO_LEN, AT_MAX_DEMO_INFO_LEN - 1, "+OCDEMO: \"%s\",%u,%u",
        args->param3, value1, value2) > 0) {
        uapi_at_report_with_log_and_string_lines(rsp_string, true, true, 0);
    }

    return AT_RET_OK;
}

at_ret_t at_handle_ocdemo_cmd_read(void)
{
    uint32_t value = 0;
    char rsp_string[AT_MAX_DEMO_INFO_LEN] = {0};
    if (snprintf_s(rsp_string, AT_MAX_DEMO_INFO_LEN, AT_MAX_DEMO_INFO_LEN - 1, "+OCDEMO: %u", value) > 0) {
        uapi_at_report_with_log_and_string_lines(rsp_string, true, true, 0);
    }

    return AT_RET_OK;
}

at_ret_t at_handle_ocdemo_cmd_test(void)
{
    app_at_send_rsp_with_log_with_rn("+OCDEMO: (TYPE1,TYPE2),(0,1),(string)");
    return AT_RET_OK;
}

at_ret_t at_handle_octest_cmd_set(const octest_args_t *args)
{
    int32_t test_id = 0;
    int32_t ret = 0;

    if (args->para_map != AT_CMD_ARGS_1) {
        return AT_RET_CMD_PARA_ERROR;
    }
    test_id = args->test_id;
    ret = um_oc_test_entry(test_id);
    if (0 != ret) {
        return AT_RET_CMD_PARA_ERROR;
    }
    return AT_RET_OK;
}

at_ret_t at_handle_octest_cmd_exc(void)
{
    return AT_RET_OK;
}

at_ret_t at_handle_octest_cmd_read(void)
{
    return AT_RET_OK;
}

at_ret_t at_handle_octest_cmd_test(void)
{
    app_at_send_rsp_with_log_with_rn("+OCTEST: (test_id)");
    return AT_RET_OK;
}
