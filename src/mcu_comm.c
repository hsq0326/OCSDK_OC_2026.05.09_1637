#include "device_config.h"
#include "mcu_comm.h"
#include "crc16.h"
#include "db.h"
#include "um_uart.h"
#include "um_gpio.h"
#include "um_ril.h"

#include "string.h"

#include "tinydb_user.h"
#include "tinysyscfg.h"
#include "user.h"
#include "mcu_sync_cmd.h"
#include "event_log.h"
#include "pcf8563.h"
#include "wg_key.h"
#if (MQTT)
#include "connect_mqtt.h"
#endif

enum {
    ERROR_DECODE_OK = 0,
    ERROR_DECODE_FLAG = -127,
    ERROR_DECODE_ADDR ,
    ERROR_DECODE_CMD ,
    ERROR_DECODE_LENGTH,
    ERROR_DECODE_CRC16,
};
#if(CLOUD_PASSWORD)
extern uint16_t Key_WG_In_Oline_Time_cout;
extern uint8_t save_key_input[KEY_BUFFER_MAX];
#endif
extern bool g_save_syscfg_flag;
extern bool g_restart_flag;
#if (USER_TIME_DB_ENABLE)
extern uint16_t Real_Time_detection;
#endif

// volatile bool g_sn_received = false;
// char g_sn_buffer[16];
uint8_t s_i2c_buf[TX1_BUF_SIZE] = {0};
/**
  * @brief      None
  * @param
  *         @arg size[in/out]
  * @retval     protocol pointer
  * @note        the caller must be free the return pointer
  */
static uint8_t *main_protocol_encode(uint32_t slave_addr,const uint8_t *data, uint32_t *size,RETURN_STATE state)
{
    unused(state);
    if((*size < 0) || (size == NULL) || (data == NULL))
        return NULL;

    uint8_t *protocol = s_i2c_buf;
    if (protocol == NULL)
    {
        return NULL;
    }
    /*
        开始标记 目标地址   命令字         数据总长度 数据部分 CRC16
        内容 0xaa      STM32(0x32)         cmd=160        2 byte          x byte
        长度 1byte    1byte       1 byte          2 byte             xxxx byte       2byte
    */
    protocol[POS_START] = FRAME_START_FLAG;
    protocol[POS_ADDR]  = slave_addr;
    protocol[POS_CMD]   = FRAME_CMD_SEND;

    uint16_t len = *size + FRAME_BASE_LEN;
    memcpy(protocol+POS_LENGTH,(uint8_t*)&len,sizeof(len));
    memcpy(protocol+POS_DATA,data,*size);

    uint32_t pos_crc16 = len - 2;
    uint16_t crc16value = crc16(0,protocol,len-2);
    memcpy(protocol+pos_crc16,(uint8_t*)&crc16value,sizeof(crc16value));

    *size = protocol[POS_LENGTH];
    if(*size > sizeof(s_i2c_buf))
        return NULL;
    return protocol;
}
/**
  * @brief      None
  * @param
  *         @arg size[in/out]
  * @retval     protocol pointer
  * @note        the caller must be free the return pointer
  */
uint8_t *main_protocol_decode(uint32_t slave_addr,uint8_t *protocol, uint32_t *size)
{
    if((*size < 0) || (size == NULL) || (protocol == NULL))
        return NULL;

    int32_t err = ERROR_DECODE_OK;
    /*
        开始标记 目标地址   命令字         数据总长度 数据部分 CRC16
        内容 0xaa      STM32(0x32)         cmd=160        2 byte          x byte
        长度 1byte    1byte       1 byte          2 byte             xxxx byte       2byte
    */
    uint32_t pos = POS_START;
    uint16_t len = 0;
    uint16_t crc16value = 0;
    uint16_t crc16_local = 0;
    while (pos < *size)
    {
        switch (pos)
        {
        case POS_START:
            if (protocol[POS_START] == FRAME_START_FLAG)
            {
                pos = POS_ADDR;
            }
            else
            {
                err = ERROR_DECODE_FLAG;
            }
        break;
        case POS_ADDR:
            if (protocol[POS_ADDR] == slave_addr)
            {
                pos = POS_CMD;
            }
            else
            {
                err = ERROR_DECODE_ADDR;
            }
        break;
        case POS_CMD:
            if (protocol[POS_CMD] != FRAME_CMD_REC)
            {
                err = ERROR_DECODE_CMD;
            }
            else
            {
                pos = POS_LENGTH;
            }
        break;
        case POS_LENGTH:
            len = protocol[POS_LENGTH+1] << 8 | protocol[POS_LENGTH];
            if (len != *size)
            {
                err = ERROR_DECODE_LENGTH;
            }
            else
            {
                pos = POS_CRC16;
            }
        break;
        case POS_CRC16:
            crc16value = protocol[*size-1] << 8 | protocol[*size-2];
            crc16_local = crc16(0,protocol,*size-2);
            if (crc16value != crc16_local)
            {
                err = ERROR_DECODE_CRC16;
            }
            else
            {
                pos = *size;
            }
        break;
        default:
        break;
        }
        if (err != ERROR_DECODE_OK)
        {
            *size = err;
            return NULL;
        }
    }
    *size = len - FRAME_BASE_LEN;
    return protocol + POS_DATA;
}

int32_t mitc_send(uint32_t slave_addr,uint8_t *data, uint32_t size)
{
    int32_t ret;
    (void)slave_addr;
    if((size == 0) || (data == NULL))
       return -1;
    ret = um_uart_write(UM_UART_DEV_2, data, size, 0);
    return ret;
}

int32_t mitc_send2mcu(uint32_t slave_addr,const uint8_t *data, uint32_t size,RETURN_STATE state)
{
    if((size == 0) || (data == NULL))
       return -1;
    uint8_t *protocol = main_protocol_encode(slave_addr,data,&size,state);

    if((size == 0) || (protocol == NULL))
       return -1;
    int32_t ret;
    ret = um_uart_write(UM_UART_DEV_2, protocol, size, 0);
    if (ret <= 0)
    {
        UM_DEBUG("uart write failed ret:%d\n",ret);
    }
    return ret;
}

void send2slave(uint8_t *data, uint32_t size, uint8_t dataType, uint8_t card_type)
{
    unused(card_type);
    uint8_t outdata[TX1_BUF_SIZE] = {0};
    uint32_t sendsize = 0;
    
    switch(dataType)
    {
        case SUB_CMD_VER:
        case SUB_CMD_DEV_INFO:
        case SUB_CMD_GET_DEV_KEY:
        outdata[0] = dataType;
        sendsize = 1 + size;
        break;
        case SUB_CMD_WATCH_DOG:
        case SUB_CMD_GET_MAIN_APN_INFO:
        case SUB_CMD_SET_MAIN_INFO_REPLY:
        outdata[0] = dataType;
        memcpy(outdata + 1, data, size);
        sendsize = 1 + size;            
        break;
        default:
        outdata[0] = dataType;
        memcpy(outdata + 1, data, size);
        sendsize = 1 + size;
        break;
    }
    mitc_send2mcu(0, (const uint8_t*)outdata, sendsize, RETURN_SUCCESS);
}

void host_uart_data_para(unsigned char *commdata, uint16_t datalen)
{
    uint8_t reply_data[256] = {0};
    if ((commdata[POS_START] != FRAME_START_FLAG) || (datalen < 7))
    {
        return ;
    }
    uint16_t len = 0;
    if((datalen > 6) && (commdata[POS_START] == FRAME_START_FLAG))
    {
        len = (commdata[POS_LENGTH + 1] << 8 | commdata[POS_LENGTH]) & 0x3FF;
    }
    uint8_t cmdid = commdata[6];
    #if (DEBUG)
    UM_DEBUG("%s----> cmdid:%x,len:%d\n", __func__, cmdid, len);
    #endif
    switch (cmdid)
    {
    case DATA_CARD:
    case DATA_WG:
    {
        uint32_t card =0;
        uint8_t card_wg[4] = {0};
        // reply_data[0] = 200;
        // send2slave(reply_data, 1, SUB_CMD_SET_MAIN_INFO_REPLY, 0);
        memcpy(&card, commdata+9, 4);
        // UM_DEBUG("%s----> card:%u\n", __func__, card);
        #if (CARD_DB_ENABLE)
            db_card_t card_tmp;
            memset(&card_tmp, 0x0, sizeof(db_card_t));
            #if (CARDS_CACHE_INDEX) 
            extern cache_card_t *cards;
            if (db_find_card(card, &card_tmp, cards))
            #else
            extern db_card_t *cards_buf;
            um_set_cfun(0);
            if (db_find_card(card, &card_tmp, cards_buf))
            #endif
            {  
            #if (USER_DB_ENABLE) && (USER_TIME_DB_ENABLE)
                check_time_passage(card, card_tmp.user_id,true);
            #else
                Open_allow();
                relay_open(db_dev_info_get()->open_lock_time);
                #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                    fdb_event_log_append(EVENT_OK,card, card_tmp.user_id);
                #endif
            #endif
            }
            else
            {
                #if (RFID_DEBUG)
                UM_DEBUG("db_find_card:not。\r\n");
                #endif
                if(db_dev_info_get()->card_check_method == CARD_NUMBER_ONLINE)
                {
                    uint8_t cardno[11]={0};
                    sprintf((char *)cardno,"%u",card);
                    upload_Online_password(cardno, TYPE_CARDNO, 0);                    //此处需添加上报密码事件,在线验证
                    g_status->online_verify_type = TYPE_CARDNO;
                    memcpy(save_key_input, cardno, sizeof(cardno));
                    Key_WG_In_Oline_Time_cout = 50;
                }
                else
                {
                   beep_serial(2, 100);
                #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                    fdb_event_log_append(EVENT_VF_ILLEGAL,card, card_tmp.user_id);
                #endif 
                } 
            }
            if(db_dev_info_get()->card_order == ORDER)
                memcpy_with_netorder(card_wg, (uint8_t *)&card, sizeof(card));
            else
                memcpy(card_wg, (uint8_t *)&card, 4);
            wg_encode(card_wg, 4);
            um_set_cfun(1);   
        #endif
    }
        break;
    case DATA_SN:
    {
        uint8_t dev_sn[11]={0};
        // memcpy(g_sn_buffer, commdata+7,10);
        // g_sn_received = true;
        memcpy(dev_sn, commdata+7,10);
        sync_cmd_notify_response(DATA_SN, dev_sn, 10);
    }
    break;
    case DATA_PHONE:
    {
        uint8_t card_wg[4] = {0};
        Open_allow();
        relay_open(db_dev_info_get()->open_lock_time);
        uint32_t card = 0;
        memcpy_with_netorder(&card, commdata+8, 4);//memcpy(&card, commdata+8, 4);
        if(db_dev_info_get()->card_order == ORDER)
            memcpy_with_netorder(card_wg, (uint8_t *)&card, sizeof(card));
        else
            memcpy(card_wg, (uint8_t *)&card, 4);
        #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
            um_set_cfun(0);
            fdb_event_log_append(EVENT_PHONE_OPEN,card, card);
            um_set_cfun(1);
        #endif
        wg_encode(card_wg, 4);
    }
    break;
    case DATA_REPLY:
    len = len -7;
    g_status->mcu_heartbeat_count = 10*OPEN_LOCK_TIMER;
    break;
    case DATA_TIME:
    {
        uint8_t sync_time[7]={0};
        memcpy(sync_time, commdata+8, 7);
        rtc_set_time_pcf8563(sync_time,true);
        reply_data[0] = 200;
        send2slave(reply_data, 1, SUB_CMD_SET_MAIN_INFO_REPLY, 0);
    }
    break;
    case DATA_DEV_INFO:
    {
        /* 设备信息响应 - 透传给同步命令模块 */
        uint16_t data_len = len - 7 -2; /* 减去帧头长度 */
        if (data_len > 0) {
            sync_cmd_notify_response(DATA_DEV_INFO, commdata + 7, data_len);
        }
    }
    break;
    case DATA_LINKIP:
    {
        reply_data[0] = 200;
        send2slave(reply_data, 1, SUB_CMD_SET_MAIN_INFO_REPLY, 0); 
        memset(g_syscfg.YunServer, 0, sizeof(g_syscfg.YunServer));
        uint16_t server_port = (commdata[11] << 8) + commdata[12];
        sprintf(g_syscfg.YunServer, "%u.%u.%u.%u:%u", 	commdata[7],
                                                        commdata[8],
                                                        commdata[9],
                                                        commdata[10],
                                                        server_port);
        #if (ENABLE_NV_SAVE_CONFIGINFO)
        g_status->MqttPort = server_port;
        #else
        g_syscfg.MqttPort = server_port;
        #endif

        g_save_syscfg_flag = true;
        mqtt_disconnect();
    }
    break;
    case DATA_RESTORE_FACTORY:
        reply_data[0] = 200;
        send2slave(reply_data, 1, SUB_CMD_SET_MAIN_INFO_REPLY, 0); 
        db_dev_cfg_reinit();
        #if (USER_TIME_DB_ENABLE)
        Real_Time_detection = 10;
        #endif
    break;
    case DATA_COPY_PROTECTION:
    {
        uint32_t card =0;
        memcpy(&card, commdata+7, 4);
        beep_serial(2, 100);
        #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
            um_set_cfun(0);
            fdb_event_log_append(EVENT_CARD_CLONE_ERR,card, 0);
            um_set_cfun(1);
        #endif
    }
    break;
    case DATA_SET_APN:
    {
        memset(db_dev_info_get()->sim_apn, 0x00, sizeof(db_dev_info_get()->sim_apn));
        memset(db_dev_info_get()->sim_apn_username, 0x00, sizeof(db_dev_info_get()->sim_apn_username));
        memset(db_dev_info_get()->sim_apn_passwd, 0x00, sizeof(db_dev_info_get()->sim_apn));
        memcpy(db_dev_info_get()->sim_apn, &commdata[7], sizeof(db_dev_info_get()->sim_apn));
        memcpy(db_dev_info_get()->sim_apn_username, &commdata[7+32], sizeof(db_dev_info_get()->sim_apn_username));
        memcpy(db_dev_info_get()->sim_apn_passwd, &commdata[7+32+32], sizeof(db_dev_info_get()->sim_apn));
        reply_data[0] = 200;
        send2slave(reply_data, 1, SUB_CMD_SET_MAIN_INFO_REPLY, 0); 

        g_save_syscfg_flag = true;  
        mqtt_disconnect();
        test_set_pdp_and_dial((char *)db_dev_info_get()->sim_apn, (char *)db_dev_info_get()->sim_apn_username, (char *)db_dev_info_get()->sim_apn_passwd);   
    }
    break;
    case DATA_HGJ_CARD_SECTOR_DATA:
    {
        uint32_t card =0;
        uint8_t card_wg[4]={0};
        uint8_t sector_data[64] = {0};
        memcpy(&card, commdata+7, 4);
        if(db_dev_info_get()->card_order == ORDER)
            memcpy_with_netorder(card_wg, (uint8_t *)&card, sizeof(card));
        else
            memcpy(card_wg,(uint8_t *)&card, 4);
        memcpy(sector_data, commdata+7+4, 48);
        // UM_DEBUG("sector_data:");
        // for(uint8_t i = 0; i < 48; i++)
        // {
        //     UM_DEBUG(" %02x",sector_data[i]);
        // }
        // UM_DEBUG("\n");
        #if (RFID_DEBUG)
            UM_DEBUG("card_check_method:%d,DeviceID:%d\r\n", db_dev_info_get()->card_check_method, db_dev_info_get()->DeviceID);
        #endif
        if(db_dev_info_get()->card_check_method == CARD_NUMBER_OR_SECTOR || db_dev_info_get()->card_check_method == CARD_NUMBER_AND_SECTOR)
        {
            if(checkCardLevel(sector_data, db_dev_info_get()->DeviceID) == 0)
            {
                if(db_dev_info_get()->card_check_method == CARD_NUMBER_OR_SECTOR)
                {
                    Open_allow();
                    relay_open(db_dev_info_get()->open_lock_time);
                    #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                        um_set_cfun(0);
                        fdb_event_log_append(EVENT_OK,card,0);
                        um_set_cfun(1);
                    #endif
                    wg_encode(card_wg, 4);
                    break; 
                } 
            }
        }
        #if (CARD_DB_ENABLE)
            db_card_t card_tmp;
            memset(&card_tmp, 0x0, sizeof(db_card_t));
            #if (CARDS_CACHE_INDEX) 
            extern cache_card_t *cards;
            if (db_find_card(card, &card_tmp, cards))
            #else
            extern db_card_t *cards_buf;
            um_set_cfun(0);
            if (db_find_card(card, &card_tmp, cards_buf))
            #endif
            {  
            #if (USER_DB_ENABLE) && (USER_TIME_DB_ENABLE)
                check_time_passage(card, card_tmp.user_id,true);
            #else
                Open_allow();
                relay_open(db_dev_info_get()->open_lock_time);
                #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                    fdb_event_log_append(EVENT_OK,card, card_tmp.user_id);
                #endif
            #endif
            }
            else
            {
                #if (RFID_DEBUG)
                UM_DEBUG("db_find_card:not。\r\n");
                #endif
                if(db_dev_info_get()->card_check_method == CARD_NUMBER_ONLINE)
                {
                    uint8_t cardno[11]={0};
                    sprintf((char *)cardno,"%u",card);
                    upload_Online_password(cardno, TYPE_CARDNO, 0);                    //此处需添加上报密码事件,在线验证
                    g_status->online_verify_type = TYPE_CARDNO;
                    memcpy(save_key_input, cardno, sizeof(cardno));
                    Key_WG_In_Oline_Time_cout = 50;
                }
                else
                {
                    beep_serial(2, 100);
                #if(ENBALE_EVENT_LOG || ENBALE_EVENT_LOG_T)
                    fdb_event_log_append(EVENT_VF_ILLEGAL,card, card_tmp.user_id);
                #endif
                }   
            }
            wg_encode(card_wg, 4);
            um_set_cfun(1);
        #endif
    }
    break;
    case DATA_SET_PWD:
    {
        int32_t new_password = 0;
        #if (0)//不校验旧密码
        if (!check_admin_password(&commdata[8]))
        {
            reply_data[0] = 100;
        }
        else
        #endif
            reply_data[0] = 200;
        send2slave(reply_data, 1, SUB_CMD_ADMIN_PWD_REPLY, 0); 
        memcpy_with_netorder((uint8_t *)&new_password, commdata + 8 + 3, 3);
        db_dev_info_get()->admin_password = new_password;
        g_save_syscfg_flag = true;
    }
    break;
    case DATA_GET_MAIN_INFO:
    {
        _MAIN_INFO info_t;
        struct tm time;
	    rtc_get_time_pcf8563(&time);
        time_tm_to_string(info_t.time, sizeof(info_t.time), &time);
        memcpy(info_t.version, MAINVERSION, strlen(MAINVERSION));
        memcpy(info_t.server, db_dev_info_get()->YunServer, strlen(db_dev_info_get()->YunServer));
        memcpy(info_t.ip, g_status->ipaddr, strlen(g_status->ipaddr));
        info_t.dhcp_mode = 0;
        info_t.user_count = g_status->phone_count;
        info_t.card_count = g_status->card_count;
        info_t.face_count = 0;
        memcpy(reply_data, (uint8_t *)&info_t, sizeof(_MAIN_INFO));
        send2slave(reply_data, sizeof(_MAIN_INFO), SUB_CMD_GET_MAIN_INFO, 0);
    }
    break;
    case DATA_GET_MAIN_APN_INFO:
    {

        memcpy(reply_data, db_dev_info_get()->sim_apn, sizeof(db_dev_info_get()->sim_apn));
        memcpy(reply_data+32, db_dev_info_get()->sim_apn_username, sizeof(db_dev_info_get()->sim_apn_username));
        memcpy(reply_data+32+32, db_dev_info_get()->sim_apn_passwd, sizeof(db_dev_info_get()->sim_apn));
        send2slave(reply_data, 96, SUB_CMD_GET_MAIN_APN_INFO, 0); 
    }
    break;
    case DATA_OPEN_TIME:
    {
        reply_data[0] = 200;
        send2slave(reply_data, 1, SUB_CMD_SET_MAIN_INFO_REPLY, 0); 
        db_dev_info_get()->wg_format = commdata[8];
        db_dev_info_get()->open_lock_time = commdata[9];
        db_dev_info_get()->lock_or_switch = commdata[10];
        g_save_syscfg_flag = true;
    }
    break;
    case DATA_GET_CARD_TYPE_INFO:
    {
        reply_data[0] = 200;
        send2slave(reply_data, 1, SUB_CMD_SET_MAIN_INFO_REPLY, 0);
        db_dev_info_get()->card_type = commdata[8];
        db_dev_info_get()->card_check_method = commdata[9];
        db_dev_info_get()->copy_protection = commdata[10];

        g_save_syscfg_flag = true;
    }
    break;
    case DATA_GET_DEV_KEY:
    {
        /* 设备Key响应 - 透传给同步命令模块 */
        uint16_t data_len = len - 7 -2;
        if (data_len > 0) {
            sync_cmd_notify_response(DATA_GET_DEV_KEY, commdata + 7, data_len);
        }
    }
    break;
    case DATA_GET_DEV_ID:
    {
        reply_data[0] = 200;
        send2slave(reply_data, 1, SUB_CMD_SET_MAIN_INFO_REPLY, 0);
        db_dev_info_get()->DeviceID = commdata[8];
        db_dev_info_get()->mfsectoraddr = commdata[9];
        memcpy(db_dev_info_get()->mfkey, &commdata[10], 6);
        g_save_syscfg_flag = true;
    }
    break;
    case DATA_CFG_MAIN_NORMOALLY_MODE:
    {
        if(commdata[7] == 1)
        {
            db_dev_info_get()->normally_op_or_cl = Open_Instruction;
            Mode_Led_lock(Open_Instruction);
        }
        else if(commdata[7] == 2)
        {
            db_dev_info_get()->normally_op_or_cl = Emergency_close_Instruction;
            Mode_Led_lock(Emergency_close_Instruction);
        }
        else
        {
            db_dev_info_get()->normally_op_or_cl = Open_Instruction;
            #if (USER_TIME_DB_ENABLE)
                Real_time_event(true);
            #endif
        }
        g_save_syscfg_flag = true;
    }
    break;
    case DATA_GET_MAIN_NORMOALLY_MODE:
    {
        reply_data[0] = g_syscfg.normally_op_or_cl;
        send2slave(reply_data, 1, SUB_CMD_SET_MAIN_INFO_REPLY, 0);
    }
    break;
    case DATA_CFG_MAIN_WIFI:
    break;
    case DATA_SET_DEV_READER_MODE:
    {
        if(db_dev_info_get()->host_Or_reader_Mode !=  commdata[8])
        {
        um_set_cfun(0);
        tinysyscfg_savecfg(&g_syscfg);
        um_set_cfun(1);
        g_restart_flag = true;
        }
    }
    break;
    case DATA_GET_DEV_READER_MODE:
        reply_data[0] = db_dev_info_get()->host_Or_reader_Mode;
        send2slave(reply_data, 1, SUB_CMD_GET_MAIN_DEV_READER_MODE, 0);
    break;
    
    default:
        reply_data[0] = 100;
        send2slave(reply_data, 1, SUB_CMD_SET_MAIN_INFO_REPLY, 0);
        break;
    }
    return;
}

static osEventFlagsId_t s_um_uart_dev2_event = NULL;
uint8_t *s_mcu_uart_dev2_rx_buffer = NULL;

void mcu_uart_dev2_create_queue(void)
{
    s_um_uart_dev2_event = osEventFlagsNew(NULL);
}

static void mcu_uart_dev_callback(um_uart_dev_e dev, void *param, uint32_t evt)
{
    unused(param);
    if ((evt & UM_UART_EVENT_TYPE_RX_ARRIVED) || (evt & UM_UART_EVENT_TYPE_RX_OVERFLOW)) {
        if (UM_UART_DEV_2 == dev) {
            osEventFlagsSet(s_um_uart_dev2_event, 0x1);
        }
    }
    return;
}

static void mcu_uart_dev2_callback(void *param, uint32_t evt)
{
    mcu_uart_dev_callback(UM_UART_DEV_2, param, evt);
    return;
}

static void mcu_lp_uart_dev_recv_data(um_uart_dev_e dev, uint8_t* buf, uint32_t len)
{
    int32_t length = 0;
    length = um_uart_read(dev, buf, len, 0);
    if ((length == 0) || (length < 0)) {
        return ;
    }
    #if (DEBUG)
    UM_DEBUG("L----%d, uart%d recv len %d ,data is\n", __LINE__,dev, length);
    // um_uart_write(dev, buf, length, 0);
    #endif
    host_uart_data_para(buf, length);
}

void mcu_lp_uart_dev_recv_process(void *args)
{
    unused(args);
    if (s_mcu_uart_dev2_rx_buffer == NULL) {
        s_mcu_uart_dev2_rx_buffer = (uint8_t *)malloc(UM_UART_DEV2_DATA_BUFFER_SIZE);
        if (s_mcu_uart_dev2_rx_buffer == NULL) {
            return;
        }
    }
    for (;;) {
        uint32_t flags = (uint32_t)osEventFlagsWait(s_um_uart_dev2_event, 0x1, osFlagsWaitAny, osWaitForever);
        if (flags > 0) {
            mcu_lp_uart_dev_recv_data(UM_UART_DEV_2, s_mcu_uart_dev2_rx_buffer, UM_UART_DEV2_DATA_BUFFER_SIZE);
        }
    }
}

void mcu_creat_lp_uart_dev_task(void)
{
    osThreadAttr_t attr;
    memset(&attr, 0, sizeof(osThreadAttr_t));
    attr.name ="lpuart_recv";
    attr.stack_size = 2048*4;
    attr.priority = 27;
    osThreadNew(mcu_lp_uart_dev_recv_process, 0, &attr);
    return;
}
void mcu_uart_init(void)
{
    int32_t ret = 0;
    um_uart_dev_e lp_uart_dev = UM_UART_DEV_2; // 只有uart2 支持低功耗串口，最大波特率是230400
    um_uart_cfg_t cfg = {
        .byte_size = UM_UART_BYTE_SIZE_8,
        .parity = UM_UART_PARITY_NONE,
        .stop_bit = UM_UART_STOP_BIT_ONE,
        .flow_ctrl = UM_UART_FLOW_CTRL_NONE,
        .baudrate = UM_UART_BAUDRATE_115200,
        .is_lpuart = 1, // 配置 is_lpuart 为1 后，进入低功耗后，可以正常接收到数据,不会丢失数据 , 只有uart2 支持
        .rxrb_buf_size = UM_UART_DEV2_DATA_BUFFER_SIZE
    };
    mcu_uart_dev2_create_queue();
    mcu_creat_lp_uart_dev_task();
    // osDelay(2000);
    um_uart_close(lp_uart_dev);
    ret = um_uart_register_event(lp_uart_dev, mcu_uart_dev2_callback);
    ret = um_uart_open(lp_uart_dev, &cfg);
    if (ret != UM_ERR_OK) {
        UM_DEBUG("lp uart open fial %d", ret);
        return;
    }
    ret = uapi_uart_set_rx_timeout(lp_uart_dev, 20);
    UM_DEBUG("uapi_uart_set_rx_timeout ret: %d\n", ret);
}
void mcu_send_heartbeat(void)
{
    uint8_t send_data = 0x3c;
    send2slave(&send_data, 1, SUB_CMD_WATCH_DOG, 0);
    g_status->mcu_heartbeat_count = 10*OPEN_LOCK_TIMER;
}
#if 0
#define UM_UART_DEV1_DATA_BUFFER_SIZE 1024
void um_uart1_init_log(void)
{
    int32_t ret = 0;
    um_uart_dev_e uart_dev = UM_UART_DEV_1;
    um_uart_cfg_t cfg = {
        .byte_size = UM_UART_BYTE_SIZE_8,
        .parity = UM_UART_PARITY_NONE,
        .stop_bit = UM_UART_STOP_BIT_ONE,
        .flow_ctrl = UM_UART_FLOW_CTRL_NONE,
        .baudrate = UM_UART_BAUDRATE_115200,
        .is_lpuart = 0,
        .rxrb_buf_size = UM_UART_DEV1_DATA_BUFFER_SIZE
    };
    // um_uart_dev1_create_queue();
    // um_creat_uart_dev_1_task();
    // osDelay(2000);
    um_uart_close(uart_dev);
    /* uart1 需要配置管脚复用，uart0和uart2 配过了,不用再次配置；
    *  uart0 默认是debug口，可以通过debugkits 工具抓log。
    *  uart2 是lp_uart ,默认是物理AT串口。
    */
    um_gpio_cfg_t gpio_cfg = {0x0};
    gpio_cfg.direction = UM_GPIO_DIRECTION_OUTPUT;
    gpio_cfg.pull = UM_GPIO_PULL_NONE;
    gpio_cfg.mode = UM_GPIO_MODE_ALTERNATE_1;
    um_gpio_init(UM_GPIO_NUM_46, &gpio_cfg);
    um_gpio_init(UM_GPIO_NUM_47, &gpio_cfg);
    // ret = um_uart_register_event(uart_dev, um_uart_dev1_callback);
    ret = um_uart_open(uart_dev, &cfg);
    if (ret != UM_ERR_OK) {
        UM_DEBUG("uart1 open fial %d", ret);
        return;
    }
}
#endif
