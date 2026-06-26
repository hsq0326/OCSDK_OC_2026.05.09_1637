#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "um_sys.h"
#include "um_errno.h"
#include "um_sms.h"
#include "um_sms_pdu.h"
#include "um_os.h"

#define  EXT_SMS_MAX_TPDU_LEN           232

void um_sca_number_test(void)
{
    char sca_number[20] = {0};

    um_sms_get_sca_num(sca_number);
    UM_SMS_DEBUG("SCA %s", sca_number);
    osDelay(1000);
    
    um_sms_set_sca_num("+8613466587");
    memset(sca_number, 0, sizeof(sca_number));
    osDelay(1000);
    
    um_sms_get_sca_num(sca_number);
    UM_SMS_DEBUG("SCA changed %s", sca_number);
}

void um_free_pdu_decode_result(struct SMS_Struct *sms_p)
{
    int i = 0;
    if (NULL == sms_p) {
        return;
    }
    if (sms_p->SCA) {
        free(sms_p->SCA);
        sms_p->SCA = NULL;
    }
    if (sms_p->OA) {
        free(sms_p->OA);
        sms_p->OA = NULL;
    }
    if (sms_p->SCTS) {
        free(sms_p->SCTS);
        sms_p->SCTS = NULL;
    }
    if (sms_p->UDH) {
        if (sms_p->UDH->UDH) {
            for (i = 0; i < sms_p->UDH->count; i++) {
                if (sms_p->UDH->UDH[i].IED) {
                    free(sms_p->UDH->UDH[i].IED);
                    sms_p->UDH->UDH[i].IED = NULL;
                }
            }
            free(sms_p->UDH->UDH);
            sms_p->UDH->UDH = NULL;
        }
        free(sms_p->UDH);
        sms_p->UDH = NULL;
    }
    if (sms_p->UD) {
        free(sms_p->UD);
        sms_p->UD = NULL;
    }
    memset(sms_p, 0, sizeof(struct SMS_Struct));
    return;
}


void um_sms_pdu_decode_test(void)
{
    const uint8_t sms_data[] = {
        0x08,0x91,0x68,0x31,0x08,0x20,0x05,0x45,0xF8,0x24,0x0D,0xA0,0x01,0x46,0x98,0x19,
        0x05,0x10,0xF5,0x00,0x00,0x62,0x30,0x42,0x51,0x63,0x25,0x23,0x0A,0x31,0xD9,0x8C,
        0x56,0xB3,0xDD,0x70,0x39,0x18
    };
    struct SMS_Struct sms_info = {0x0};
    char *str_data = NULL;
    UM_SMS_DEBUG("=== um_sms_pdu_decode_test data_len %d ===", sizeof(sms_data));
    str_data = um_sms_bytes_to_hex_string(sms_data, sizeof(sms_data));
    if (NULL == str_data) {
        UM_SMS_DEBUG("um_sms_bytes_to_hex_string fail");
        return;
    }
    sms_info = PDUDecoding(str_data);
    UM_SMS_DEBUG("SCA: %s", (sms_info.SCA ? sms_info.SCA : "NULL"));
    UM_SMS_DEBUG("OA: %s", (sms_info.OA ? sms_info.OA : "NULL"));
    UM_SMS_DEBUG("SCTS: %s", (sms_info.SCTS ? sms_info.SCTS : "NULL"));
    UM_SMS_DEBUG("UD: %s", (sms_info.UD ? sms_info.UD : "NULL"));
    UM_SMS_DEBUG("RP: %d", sms_info.RP);
    UM_SMS_DEBUG("UDHI: %d", sms_info.UDHI);
    UM_SMS_DEBUG("SRI: %d", sms_info.SRI);
    UM_SMS_DEBUG("MMS: %d", sms_info.MMS);
    UM_SMS_DEBUG("MTI: %d", sms_info.MTI);
    UM_SMS_DEBUG("PID: %d", sms_info.PID);
    UM_SMS_DEBUG("DCS: %d", sms_info.DCS);
    UM_SMS_DEBUG("TC: %d", sms_info.TC);
    UM_SMS_DEBUG("MC: %d", sms_info.MC);

    um_free_pdu_decode_result(&sms_info);
    free(str_data);
    str_data = NULL;
}

void um_sms_recv_cb(uint8_t* data, int32_t data_len)
{
    int i = 0;
    int len = 0;
    struct SMS_Struct sms_info = {0x0};
    char *str_data = NULL;
    char printf_buf[180] = {0x0};
    if (data == NULL || data_len <= 0) {
        UM_SMS_DEBUG("um_sms_recv_cb invalid param");
        return;
    }
    // print recv data
    UM_SMS_DEBUG("=== um_sms_recv_cb data_len %d ===", data_len);
    for(i = 0; i < data_len; i++) {
        len += snprintf(printf_buf + len, sizeof(printf_buf) - len, "0x%02X,", data[i]);
        if ((i % 16 == 15) && (len > 0)) {
            UM_SMS_DEBUG("%s", printf_buf);
            memset(printf_buf, 0x0, sizeof(printf_buf));
            len = 0;
        }
    }
    if (len > 0) {
        UM_SMS_DEBUG("%s", printf_buf);
    }
    // decode
    UM_SMS_DEBUG("pdu sms decode begin");
    str_data = um_sms_bytes_to_hex_string(data, data_len);
    if (NULL == str_data) {
        UM_SMS_DEBUG("um_sms_bytes_to_hex_string fail");
        return;
    }
    sms_info = PDUDecoding(str_data);
    UM_SMS_DEBUG("SCA: %s", (sms_info.SCA ? sms_info.SCA : "NULL"));
    UM_SMS_DEBUG("OA: %s", (sms_info.OA ? sms_info.OA : "NULL"));
    UM_SMS_DEBUG("SCTS: %s", (sms_info.SCTS ? sms_info.SCTS : "NULL"));
    UM_SMS_DEBUG("UD: %s", (sms_info.UD ? sms_info.UD : "NULL"));
    UM_SMS_DEBUG("RP: %d", sms_info.RP);
    UM_SMS_DEBUG("UDHI: %d", sms_info.UDHI);
    UM_SMS_DEBUG("SRI: %d", sms_info.SRI);
    UM_SMS_DEBUG("MMS: %d", sms_info.MMS);
    UM_SMS_DEBUG("MTI: %d", sms_info.MTI);
    UM_SMS_DEBUG("PID: %d", sms_info.PID);
    UM_SMS_DEBUG("DCS: %d", sms_info.DCS);
    UM_SMS_DEBUG("TC: %d", sms_info.TC);
    UM_SMS_DEBUG("MC: %d", sms_info.MC);
    UM_SMS_DEBUG("pdu sms decode end");
    um_free_pdu_decode_result(&sms_info);
    free(str_data);
    str_data = NULL;
}

void um_sms_recv_test(void)
{
    um_sms_register_notify(um_sms_recv_cb);
    UM_SMS_DEBUG("um_sms_recv_test register callback ok");
}

void um_sms_demo(void)
{

    UM_SMS_DEBUG("=== UM SMS API Demo ===");
    
    char* sms_content = "测试阿斯达的确 hello #@!$^& ？！《》";
    char* phone_number = "+8618026664595";
    int32_t ret = UM_ERR_OK;

    uint8_t pdu[EXT_SMS_MAX_TPDU_LEN] = {0};
    int32_t pdu_len = um_sms_encode(phone_number, sms_content, pdu, EXT_SMS_MAX_TPDU_LEN);
    if(pdu_len <= 0) {
        UM_SMS_DEBUG("um_sms_encode failed");
        return;
    }

    char* hex_str = um_sms_bytes_to_hex_string(pdu, pdu_len);
    if (hex_str == NULL) {
        UM_SMS_DEBUG("um_sms_bytes_to_hex_string failed");
    }else{
        UM_SMS_DEBUG("hex_str: %s", hex_str);
        free(hex_str);
        hex_str = NULL;
    }

    ret = um_sms_direct_send(pdu, pdu_len);
    if(ret != UM_ERR_OK) {
        UM_SMS_DEBUG("um_sms_direct_send failed");
    }else{
        UM_SMS_DEBUG("um_sms_direct_send success");
    }

    UM_SMS_DEBUG("=== UM SMS API Demo end ===\n");
}
