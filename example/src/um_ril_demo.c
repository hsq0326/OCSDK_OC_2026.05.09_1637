#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <errno.h>
#include "um_os.h"
#include "um_sys.h"
#include "um_log.h"
#include "um_ril.h"
#include "um_socket.h"
#include "um_errno.h"

#ifndef unused
#define unused(var) do { (void)(var); } while (0)
#endif

static osMessageQueueId_t s_um_ril_cereg_msg_queue = NULL;
static osThreadId_t s_um_ril_cereg_taskid = NULL;

void um_get_network_all_status(void)
{
    UM_LOG_DEBUG("-------------------------------------------\n");
    UM_LOG_DEBUG("=== Testing um_ril_get_radio_info start===\n");
    um_radio_info_t radio_info;
    int32_t ret;

    memset(&radio_info, 0, sizeof(um_radio_info_t));
    ret = um_ril_get_radio_info(&radio_info);
    if (ret == UM_ERR_OK) {
        UM_LOG_DEBUG("   Success - RSRQ: %d, SNR: %d, EARFCN: %d\n", 
                      radio_info.rsrq, radio_info.snr, radio_info.earfcn);
        UM_LOG_DEBUG("   PCI: %d, Band: %d, Cell ID: %d\n", 
                      radio_info.pci, radio_info.current_band, radio_info.cell_id);
    } else {
        UM_LOG_DEBUG("   Failed - Error code: %d\n", ret);
        if (ret == UM_OC_ERR(UM_ERR_CODE_RIL_RADIO_ERROR)) {
            UM_LOG_DEBUG("   Expected: Radio not ready or no signal\n");
        }
    }

    UM_LOG_DEBUG("=== Testing um_ril_get_radio_info end===\n");

    UM_LOG_DEBUG("-------------------------------------------\n");

    UM_LOG_DEBUG("=== Testing um_ril_get_csq start===\n");

    char rssi[16] = {0};
    char ber[16]  = {0};

    ret = um_ril_get_csq(rssi, ber);
    if (ret == UM_ERR_OK) {
        UM_LOG_DEBUG("   Success - RSSI: %s, BER: %s\n", rssi, ber);
    } else {
        UM_LOG_DEBUG("   Failed - Error code: %d\n", ret);
        if (ret == UM_OC_ERR(UM_ERR_CODE_RIL_RADIO_ERROR)) {
            UM_LOG_DEBUG("   Expected: No signal or radio not ready\n");
        }
    }

    UM_LOG_DEBUG("=== Testing um_ril_get_csq end===\n");

    UM_LOG_DEBUG("-------------------------------------------\n");

    UM_LOG_DEBUG("=== Testing um_ril_get_cell_info start===\n");

    um_cell_info_t cell_info[10];
    uint16_t cell_info_num = 0;

    memset(cell_info, 0, sizeof(cell_info));
    ret = um_ril_get_cell_info(cell_info, &cell_info_num);
    if (ret == UM_ERR_OK) {
        UM_LOG_DEBUG("   Success - Number of cells: %d\n", cell_info_num);
        for (int i = 0; i < cell_info_num && i < 10; i++) {
            UM_LOG_DEBUG("   Cell[%d]: RSRP=%d, RSRQ=%d, RSSI=%d, SNR=%d\n", 
                          i, cell_info[i].rsrp, cell_info[i].rsrq, 
                          cell_info[i].rssi, cell_info[i].snr);
            UM_LOG_DEBUG("   EARFCN=%d, PCI=%d, Primary=%d, Valid=%d, SRXLEV=%d\n",
                          cell_info[i].earfcn, cell_info[i].pci, 
                          cell_info[i].primary_cell, cell_info[i].valid, 
                          cell_info[i].srxlev);
        }
    } else {
        UM_LOG_DEBUG("   Failed - Error code: %d\n", ret);
        if (ret == UM_OC_ERR(UM_ERR_CODE_RIL_CELL_ERROR)) {
            UM_LOG_DEBUG("   Expected: No cell information available\n");
        }
    }
    UM_LOG_DEBUG("=== Testing um_ril_get_cell_info end===\n");

    UM_LOG_DEBUG("-------------------------------------------\n");

    UM_LOG_DEBUG("=== Testing um_ril_get_cfun start===\n");

    ret = um_ril_get_cfun();
    if (ret >= 0) {
        UM_LOG_DEBUG("   Success - Current function mode: %d\n", ret);
        switch (ret) {
            case 0:
                UM_LOG_DEBUG("   Mode 0: Minimum functionality\n");
                break;
            case 1:
                UM_LOG_DEBUG("   Mode 1: Full functionality\n");
                break;
            case 4:
                UM_LOG_DEBUG("   Mode 4: Disable phone and SIM functions\n");
                break;
            default:
                UM_LOG_DEBUG("   Unknown mode\n");
                break;
        }
    } else {
        UM_LOG_DEBUG("   Failed - Error code: %d\n", ret);
        if (ret == UM_OC_ERR(UM_ERR_CODE_RIL_CFUN_ERROR)) {
            UM_LOG_DEBUG("   Expected: Radio not ready or communication error\n");
        }
    }

    UM_LOG_DEBUG("=== Testing um_ril_get_cfun end ===\n");

    UM_LOG_DEBUG("-------------------------------------------\n");

    UM_LOG_DEBUG("=== Testing um_ril_get_cscon start ===\n");
    ret = um_ril_get_cscon();
    if (ret >= 0) {
        UM_LOG_DEBUG("   Success - Connection status: %d\n", ret);
        switch (ret) {
            case 0:
                UM_LOG_DEBUG("   Status 0: Not connected\n");
                break;
            case 1:
                UM_LOG_DEBUG("   Status 1: Connected\n");
                break;
            default:
                UM_LOG_DEBUG("   Unknown connection status\n");
                break;
        }
    } else {
        UM_LOG_DEBUG("   Failed - Error code: %d\n", ret);
        if (ret == UM_OC_ERR(UM_ERR_CODE_RIL_CEREG_ERROR)) {
            UM_LOG_DEBUG("   Expected: Connection status not available\n");
        }
    }
    UM_LOG_DEBUG("=== Testing um_ril_get_cscon end ===\n");

    UM_LOG_DEBUG("-------------------------------------------\n");
}

static int32_t um_ril_cereg_msg_queue_send(void *msg_ptr, uint32_t msg_size)
{
    um_cereg_state_t *cereg_info_p = NULL;
    if(!s_um_ril_cereg_msg_queue || !msg_ptr || msg_size != sizeof(um_cereg_state_t)) {
        return -1;
    }
    cereg_info_p = (um_cereg_state_t *)malloc(sizeof(um_cereg_state_t));
    if(!cereg_info_p) {
        return -1;
    }
    memcpy((void *)cereg_info_p, msg_ptr, sizeof(um_cereg_state_t));
    if(osMessageQueuePut(s_um_ril_cereg_msg_queue, (void*)&cereg_info_p, 0, 50) != osOK) {
        free(cereg_info_p);
        return -1;
    }

    return 0;
}

static void um_cereg_ind_result_handle(void * argv)
{
    unused(argv);
    um_cereg_state_t *msg = NULL;

    while(1)
    {
        if(!s_um_ril_cereg_msg_queue) {
            osDelay(1000);
            continue;
        }

        if (osMessageQueueGet(s_um_ril_cereg_msg_queue, (void*)&msg, NULL, osWaitForever) != osOK) {
            continue;
        }
        if(NULL == msg) {
            continue;
        }
        UM_LOG_DEBUG("recv um_cereg_ind state %d, tac 0x%X, ci 0x%X", msg->state, msg->tac, msg->ci);

        if(msg) {
            free(msg);
            msg = NULL;
        }
    }
}

static int32_t um_ril_cereg_report_task_init(void)
{
    if (!s_um_ril_cereg_msg_queue) {
        s_um_ril_cereg_msg_queue = osMessageQueueNew(6, sizeof(um_cereg_state_t*), NULL);
        if(!s_um_ril_cereg_msg_queue) {
            UM_LOG_DEBUG("creat s_um_ril_cereg_msg_queue failed!");
            return -1;
        }
    }

    if(!s_um_ril_cereg_taskid) {
        osThreadAttr_t attr = {"um_cereg_ind_task", 0, NULL, 0, NULL, 2048, osPriorityNormal, 0, 0};
        s_um_ril_cereg_taskid = osThreadNew(um_cereg_ind_result_handle, NULL, &attr);
        if(!s_um_ril_cereg_taskid) {
            UM_LOG_DEBUG("creat um_cereg_ind_task failed!");
            return -1;
        }
    }

    return 0;
}

static void um_ril_cereg_state_callback_test(um_cereg_state_t *cereg)
{
    um_ril_cereg_msg_queue_send(cereg, sizeof(um_cereg_state_t));
}

static void um_ril_pdp_context_callback_test(uint8_t cid, uint8_t state, uint8_t result)
{
    /* 复杂或耗时操作请参考  um_ril_cereg_msg_queue_send实现 */
    UM_LOG_DEBUG("um_ril_pdp_contect_callback_test cid %d state %d result %d", cid, state, result);
}

void um_ril_demo(void)
{
    um_cereg_state_t cereg;
    int32_t ret;
    uint8_t is_calibratio = 0;
    ret = um_ril_check_rf_calibration(&is_calibratio);
    UM_LOG_DEBUG("check_rf_calibration is_calibratio %d, ret %d\n", is_calibratio, ret);
    um_ril_cereg_report_task_init();
    um_ril_register_cereg_state_cb(um_ril_cereg_state_callback_test);
    um_ril_register_pdp_context_report_cb(um_ril_pdp_context_callback_test);
    while(1) {
        // 获取驻网状态
        ret = um_ril_get_cereg_state(&cereg);
        if(ret != UM_ERR_OK) {
            UM_LOG_DEBUG("um_ril_get_cereg_state failed, ret: %d\n", ret);
            osDelay(1000);
            continue;
        }

        // 判断是否已驻网(本地网络或漫游网络)
        if(cereg.state == UM_RIL_CEREG_REGISTERED_HOME || 
           cereg.state == UM_RIL_CEREG_REGISTERED_ROAMING) {
            UM_LOG_DEBUG("device is registered\n");
            um_get_network_all_status();
            break;
        } else {
            UM_LOG_DEBUG("device is not registered, state: %d\n", cereg.state);
        }

        // 延时1秒后继续检测
        osDelay(1000);
    }
    osDelay(1000);
    um_ril_ip_t ip_info = {0x0};
    char ip_buf[64] = {0x0};
    uint16_t cid = 0;
    for (cid = 0; cid < 16; cid++) {
        if (1 == um_ril_get_pdp_state(cid)) {
            break;
        }
    }
    if (cid >= 16) {
        return;
    }
    for (cid = 0; cid < 16; cid++) {
        ret = um_ril_get_ip_addr(cid, &ip_info, UM_RIL_IP_TYPE_ALL);
        if ((UM_ERR_OK == ret) && (ip_info.ipv4_effect || ip_info.ipv6_effect)) {
            break;
        }
    }
    if (cid >= 16) {
        UM_LOG_DEBUG("not get ip addr\n");
        return;
    }
    UM_LOG_DEBUG("um_ril_get_ip_addr cid %d ret %d\n", cid, ret);
    if (ip_info.ipv4_effect) {
        memset(ip_buf, 0x0, sizeof(ip_buf));
        inet_ntoa_r(ip_info.ipv4_addr, ip_buf, sizeof(ip_buf));
        UM_LOG_DEBUG("ipv4 addr is %s \n", ip_buf);
    }

    if (ip_info.ipv6_effect) {
        memset(ip_buf, 0x0, sizeof(ip_buf));
        inet6_ntoa_r(ip_info.ipv6_addr, ip_buf, sizeof(ip_buf));
        UM_LOG_DEBUG("ipv6 addr is %s \n", ip_buf);
    }
}

static int32_t um_set_and_wait_cfun_result(uint16_t set_cfun_value)
{
    int32_t ret = UM_ERR_OK;
    uint8_t query_count = 0;
    int32_t cur_cfun_val = -1;
    while(1){
        ret = um_ril_set_cfun(set_cfun_value);
        if (ret == UM_ERR_OK) {
            break;
        } else if (query_count >= 50) {
            return UM_OC_ERR(UM_ERR_CODE_INVALID_OPERATION);
        }
        osDelay(100);
        query_count++;
    }
    query_count = 0;
    while(1) {
        osDelay(500);
        cur_cfun_val = um_ril_get_cfun();
        if (cur_cfun_val == set_cfun_value)  {
            break;
        } else if (query_count >= 20) {
            return UM_OC_ERR(UM_ERR_CODE_TIMEOUT);
        }
        query_count++;
    }
    return ret;
}

static int32_t um_wait_get_pdp_context(uint16_t cid, um_ril_soc_pdp_context_t *context)
{
    int32_t ret = UM_ERR_OK;
    uint8_t query_count = 0;
    while(1){
        osDelay(100);
        ret = um_ril_get_pdp_context(cid, context);
        if (UM_ERR_OK == ret) {
            break;
        } else if (query_count > 20) {
            return UM_OC_ERR(UM_ERR_CODE_TIMEOUT);
        }
        query_count++;
    }
    return ret;
}


static void test_config_default_pdp_cb(um_ril_esm_pdn_cntx_t *context)
{
    if (NULL == context) {
        return;
    }
    context->pdn_type = UM_RIL_PDN_IPV4;
    return;
}

void test_set_default_pdp_context(void)
{
    um_ril_register_config_default_pdp_callback(test_config_default_pdp_cb);
}

void test_set_pdp_and_dial(char *test_apn, char *username, char *password)
{
    int32_t ret = 0;
    uint16_t cid = 1;
    um_ril_esm_pdn_cntx_t context = {0x0};
    um_ril_soc_cgauth_param cgauth_param = {0x0};
    um_ril_soc_pdp_context_t pdp_context = {0x0};
    // const char *test_apn = "lte.ktfwing.com";
    // const char *username = "user";
    // const char *password = "123456";
    context.pdn_type = UM_RIL_PDN_IPV4;
    context.apn.len = strlen(test_apn);
    memcpy(context.apn.apn, test_apn, context.apn.len);
    ret = um_set_and_wait_cfun_result(0); // set cfun0
    if (UM_ERR_OK != ret) {
        return;
    }

    ret = um_set_and_wait_cfun_result(1); // set cfun1
    if (UM_ERR_OK != ret) {
        return;
    }

    ret = um_ril_set_pdp_context(cid, &context);  // set apn
    UM_LOG_DEBUG("um_ril_set_pdp_context, ret: %d\n", ret);
    if (UM_ERR_OK != ret) {
        return;
    }

    ret = um_wait_get_pdp_context(cid, &pdp_context);
    UM_LOG_DEBUG("um_wait_get_pdp_context, ret: %d\n", ret);
    if (UM_ERR_OK != ret) {
        return;
    }

    if (pdp_context.req_apn_len > 0) {
        UM_LOG_DEBUG("req_apn_len %d, %s\n",pdp_context.req_apn_len, pdp_context.req_apn);
        cgauth_param.auth_prot = UM_RIL_SOC_PDP_AUTH_PROTO_PAP;
        cgauth_param.login_len = strlen(username);
        memcpy(cgauth_param.login, username, cgauth_param.login_len);
        cgauth_param.password_len = strlen(password);
        memcpy(cgauth_param.password, password, cgauth_param.password_len);
        ret = um_ril_set_pdp_context_auth_param(cid, &cgauth_param);  // set auth
        UM_LOG_DEBUG("um_ril_set_pdp_context_auth_param, ret: %d\n", ret);
        if (UM_ERR_OK != ret) {
            return;
        }
    }
    osDelay(1000);
    um_ril_auto_dial_imp();
}

void test_get_pdp_context(void)
{
    int32_t ret = 0;
    uint16_t cid = 1;
    um_ril_soc_cgauth_param cgauth_param = {0x0};
    um_ril_soc_pdp_context_t pdp_context = {0x0};
    ret = um_ril_get_pdp_context(cid, &pdp_context);
    UM_LOG_DEBUG("um_ril_get_pdp_context, ret: %d\n", ret);
    if (pdp_context.req_apn_len > 0) {
        UM_LOG_DEBUG("req_apn_len %d, %s\n",pdp_context.req_apn_len, pdp_context.req_apn);
    }
    if (pdp_context.apn_nw_len > 0) {
        UM_LOG_DEBUG("apn_nw_len %d, %s\n",pdp_context.apn_nw_len, pdp_context.apn_nw);
    }
    ret = um_ril_get_pdp_context_auth_param(cid, &cgauth_param);
    UM_LOG_DEBUG("um_ril_get_pdp_context_auth_param, ret: %d\n", ret);
    if (cgauth_param.login_len > 0) {
        UM_LOG_DEBUG("login %d,%s\n", cgauth_param.login_len, cgauth_param.login);
    }
    if (cgauth_param.password_len > 0) {
        UM_LOG_DEBUG("password %d,%s\n", cgauth_param.password_len, cgauth_param.password);
    }
}

