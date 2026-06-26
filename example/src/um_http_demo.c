#include "um_http.h"
#include "um_os.h"
#include <stdio.h>
#include <string.h>
#include "um_sys.h"
#include "um_ril.h"
#include "um_ssl.h"

static void http_event_callback(http_id_t client_id, um_httpclient_callback_event_e event, void *param)
{
    (void)(client_id);
    um_httpclient_error_event_e error_code;
    switch (event) {
    case UM_HTTP_CALLBACK_EVENT_CONNECT_SUCCESS_IND:
        um_uart_printf("conn success\n");
        break;
    case UM_HTTP_CALLBACK_EVENT_REQ_START_SUCC_IND:
        um_uart_printf("request started\n");
        break;
    case UM_HTTP_CALLBACK_EVENT_RSP_HEADER_IND: {
        um_httpclient_callback_rsp_header_param_t *header = (um_httpclient_callback_rsp_header_param_t *)param;
        um_uart_printf("response header received, code: %d, len: %d\n", header->response_code, header->response_header_len);
        break;
    }
    case UM_HTTP_CALLBACK_EVENT_RSP_CONTENT_IND: {
        um_httpclient_callback_rsp_content_param_t *content = (um_httpclient_callback_rsp_content_param_t *)param;
        um_uart_printf("content received: current: %d, received: %d, total: %d\n", content->current_len, content->sum_len, content->total_len);
        break;
    }
    case UM_HTTP_CALLBACK_EVENT_RSP_END_IND:
        um_uart_printf("response end\n");
        break;
    case UM_HTTP_CALLBACK_EVENT_ERROR_IND:
         error_code = (um_httpclient_error_event_e)(intptr_t)param;
         um_uart_printf("request error error_code %d\n", error_code);
        break;
    case UM_HTTP_CALLBACK_EVENT_CONNECT_CLOSE_IND:
        um_uart_printf("connection closed\n");
        break;
    default:
        break;
    }
    if (UM_HTTP_CALLBACK_EVENT_RSP_END_IND == event || UM_HTTP_CALLBACK_EVENT_ERROR_IND == event || UM_HTTP_CALLBACK_EVENT_CONNECT_CLOSE_IND == event) {
        um_httpclient_delete(client_id);
    }
}

int um_http_demo(void)
{
    http_id_t client_id;
    um_httpclient_ret_code_e ret;
    um_cereg_state_t cereg_status = {0};

    while(1)
    {
        um_ril_get_cereg_state(&cereg_status);
        if(cereg_status.state == UM_RIL_CEREG_REGISTERED_HOME|| cereg_status.state == UM_RIL_CEREG_REGISTERED_ROAMING)
        {
            break;
        }
        osDelay(1000);
    }

    /* 1. Create HTTP client instance */
    ret = um_httpclient_create(http_event_callback, &client_id);
    if (ret != UM_HTTP_RET_CODE_OK) {
        um_uart_printf("create http client failed: %d\n", ret);
        return -1;
    }

    /* 2. Set client config (optional) */
    um_httpclient_cfg_t cfg = {0};
    cfg.ssl_enable = 1; // HTTP
    cfg.ssl_id = -1;
    cfg.conn_timeout = 10;
    cfg.rsp_timeout = 10;
	cfg.cid = 1;
    um_httpclient_config_set(client_id, &cfg);

    if(cfg.ssl_enable == 1)
    {
        um_ssl_config_register();
    }
    /* 3. Connect to server */
    const char *url = "https://api.openweathermap.org";
    ret = um_httpclient_connect(client_id, url);
    if (ret != UM_HTTP_RET_CODE_OK) {
        um_uart_printf("connect server failed: %d\n", ret);
        um_httpclient_delete(client_id);
        return -1;
    }
    um_http_status_e tmp_status = UM_HTTPSTAT_INVALID;
    int32_t time_out_count = 0;
    while(1) {
        osDelay(100);
        tmp_status = um_httpclient_get_status(client_id);
        if (UM_HTTPSTAT_CONNECTED == tmp_status) {
            break;
        } else if (UM_HTTPSTAT_CLOSED == tmp_status || UM_HTTPSTAT_INVALID == tmp_status) {
            um_uart_printf("connect server, connect closed \n");
            um_httpclient_delete(client_id);
            return -1;
        }
        time_out_count++;
        if (time_out_count > cfg.conn_timeout * 10) {
            um_uart_printf("connect server timeout \n");
            um_httpclient_delete(client_id);
            return -1;
        }
    }

    /* 4. Start GET request */
    ret = um_httpclient_request_start(client_id, HTTPCLIENT_REQUEST_GET, (const uint8_t *)"/data/2.5/weather?q=shanghai&appid=c592e14137c3471fa9627b44f6649db4&mode=xml&units=metric");
    if (ret != UM_HTTP_RET_CODE_OK) {
        um_uart_printf("start GET request failed: %d\n", ret);
        um_httpclient_delete(client_id);
        return -1;
    }

    /* 5. Wait for response (use event/message mechanism or polling in real project) */
    while(1) {
        osDelay(100);
        tmp_status = um_httpclient_get_status(client_id);
        if (UM_HTTPSTAT_CLOSED == tmp_status || UM_HTTPSTAT_INVALID == tmp_status) {
            break;
        }
    }

    um_uart_printf("Demo finished\n");
    return 0;
}
