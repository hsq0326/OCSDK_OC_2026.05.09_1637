#include <stdio.h>
#include <string.h>
#include "um_mqtt.h"
#include "um_sys.h"
// #include "um_ril.h"
#include "lwip_adapter/lwip_public.h"
#include "lwip/lwip/ip_addr.h"

#include "connect_mqtt.h"
#include "comm.h"
#include "tinysyscfg.h"
#include "db.h"

extern bool g_restart_flag;
extern bool g_set_gprs_connect;
// static int lock = 0;
int g_mqtt_client;
// Callback function for MQTT events
void mqtt_event_handler(mqtt_event_type_t event_type, mqtt_event_msg_t* msg, void* user)
{
    (void)(user);
    switch(event_type) {
        case MQTT_EVENT_CONNECT:
            UM_DEBUG("[MQTT] Connected, rc=%d\n", msg->connect.rc);
            if(msg->connect.rc != 0)
            {
                g_status->g_mqtt_state = 0;
                if (msg->connect.rc == MQTT_CONN_STATE_SERVER_REJECED /*|| msg->connect.rc == MQTT_CONN_STATE_PING_TIMEOUT*/ 
                    || msg->connect.rc == MQTT_CONN_STATE_NET_ERR)
                    g_restart_flag = true;
                return;
            }
            {
                // MQTT_connect_flag = true;
                g_status->g_mqtt_state = 1;
                // g_status->comm_connect = DEFAULT_SETTING_MQTT_MAXCONNECTTIMEOUT;
                mqtt_subscribe(); 
            }
            break;
        case MQTT_EVENT_DISCONNECT:
            UM_DEBUG("[MQTT] Disconnected\n");
            // MQTT_connect_flag = false;
            g_status->g_mqtt_state = 0;
            if(g_status->comm_connect > 0)
                g_status->comm_connect--;
            break;
        case MQTT_EVENT_PUBLISH:
            UM_DEBUG("[MQTT] Published message\n");
            break;
        case MQTT_EVENT_MSG:
            // UM_DEBUG("[MQTT] Received message: topic=%s, payload=%s\n", msg->msg.topic, msg->msg.payload);
            // UM_DEBUG("[MQTT] Received message: topic[%d]=%.*s\n",msg->msg.topic_len,msg->msg.topic_len,msg->msg.topic);
            // UM_DEBUG("[MQTT] Received message: payload[%d]=%.*s\n", msg->msg.payload_len, msg->msg.payload_len, msg->msg.payload);
            UM_DEBUG("[MQTT] Received message: payload_len[%d]\n", msg->msg.payload_len);
            if(msg->msg.payload_len <= MQTT_BUFFER_SIZE_ENABLE)
                comm_queue_send((char *) msg->msg.payload);
            else
            {
                send_reply(NULL, "commands/result", -1, MQTT_ERROR_DATA_SIZE);
                #if(RECEIVE_DEBUG)
                    UM_DEBUG("MQTT_ERROR_INVAILD_CMD. command length more than max size.\r\n");
                #endif
            }
            // memset((char *)(msg->msg.payload),0,strlen((char *)(msg->msg.payload))); 
            break;
        case MQTT_EVENT_UNSUBACK:
            UM_DEBUG("[MQTT] UNSUBACK\n");
            break;
        case MQTT_EVENT_ERROR:
            UM_DEBUG("[MQTT] Error event\n");
            break;
        case MQTT_EVENT_SUBACK:
            UM_DEBUG("[MQTT] SUBACK\n");
            g_status->comm_heart_count = 20;//订阅主题后发送心跳信息
            g_status->g_mqtt_state = 1;
            break;
        default:
            UM_DEBUG("[MQTT] Event type: %d\n", event_type);
            break;
    }
    // lock = 0;
}
void um_mqtt_start(void)
{
    int ret;
    // int state;
    mqtt_option_t g_mqtt_cxt  = {0};
#if 0
    strcpy(g_syscfg.MqttAddr, DEFAULT_DEBUG_ADDR);
    UM_DEBUG("change ip addr to %s\r\n", g_syscfg.MqttAddr);
    UM_DEBUG("change ip addr to %s:%d\r\n", g_syscfg.MqttAddr, g_syscfg.MqttPort);
    UM_DEBUG("change ip ClientID to %s:%s:%s\r\n", g_syscfg.ClientID, g_syscfg.MqttAccount,g_syscfg.MqttPwd);
#endif
    // Open MQTT client
    UM_DEBUG("Open MQTT client\n");
    g_mqtt_client = um_mqtt_open(mqtt_event_handler, NULL, 0); // 0: disable SSL
    if (g_mqtt_client < 0) {
        UM_DEBUG("Failed to open MQTT client\n");
        return;
    }

    // Set MQTT connection options
    g_mqtt_cxt.version = MQTT_VERSION_3_1_1;
    g_mqtt_cxt.pdp_cid = 1;
    g_mqtt_cxt.ssl_enable = 0;
    g_mqtt_cxt.ssl_id = 1;
    g_mqtt_cxt.keepalive = 120;
    g_mqtt_cxt.clean_session = 0;
    g_mqtt_cxt.will_flag = 0;
    g_mqtt_cxt.will_qos = 1;
    g_mqtt_cxt.will_retain = 0;
    g_mqtt_cxt.ping_interval = 120;
    g_mqtt_cxt.reconn_mode = 0;     // 0:固定重连,
    g_mqtt_cxt.reconn_interval = 5; // 重连间隔
    g_mqtt_cxt.reconn_times = 0;  //重连次数，0：无限重连
    #if (ENABLE_NV_SAVE_CONFIGINFO)
    g_mqtt_cxt.hostname = g_status->MqttAddr;
    g_mqtt_cxt.hostport = g_status->MqttPort;
    g_mqtt_cxt.clientid = g_status->ClientID;
    g_mqtt_cxt.username = g_status->MqttAccount;
    g_mqtt_cxt.password = g_status->MqttPwd;
    #else
    g_mqtt_cxt.hostname = g_syscfg.MqttAddr;
    g_mqtt_cxt.hostport = g_syscfg.MqttPort;
    g_mqtt_cxt.clientid = g_syscfg.ClientID;
    g_mqtt_cxt.username = g_syscfg.MqttAccount;
    g_mqtt_cxt.password = g_syscfg.MqttPwd;

    #endif
    // Connect to MQTT server
    #if (DEBUG)
    UM_DEBUG("Connect to MQTT server\n");
    #endif
    ret = um_mqtt_connect(g_mqtt_client, &g_mqtt_cxt);
    osDelay(3000);
    if (ret != MQTT_ERR_OK) {
        UM_DEBUG("Failed to connect to MQTT server, err=%d\n", ret);
        um_mqtt_close(g_mqtt_client);
        return;
    }
    return ;
}
void um_mqtt_init(void)
{
    #if (DEBUG)
        UM_DEBUG("Use this setting:\r\n");
        UM_DEBUG("MqttPort=%d\r\n", g_syscfg.MqttPort);
        UM_DEBUG("MqttAddr=%s\r\n", g_syscfg.MqttAddr);
        UM_DEBUG("MqttAccount=%s\r\n", g_syscfg.MqttAccount);
        UM_DEBUG("MqttPwd=%s\r\n", g_syscfg.MqttPwd);
        UM_DEBUG("ClientID=%s\r\n", g_syscfg.ClientID);
        UM_DEBUG("SubscribeTopic=%s\r\n", g_syscfg.SubscribeTopic);
        UM_DEBUG("DataPublishTopic=%s\r\n", g_syscfg.DataPublishTopic);
        UM_DEBUG("RtDataPublishTopic=%s\r\n", g_syscfg.RtDataPublishTopic);
    #endif
    
    UM_DEBUG("um_mqtt_init......\r\n");
    if(g_mqtt_client < 0)
    {
        UM_DEBUG("mqtt_client_reconnec...... g_mqtt_client is null\r\n");
        um_mqtt_start();
    }
    else
    {
        UM_DEBUG("mqtt_client_reconnect......\r\n");
        um_mqtt_disconnect(g_mqtt_client);
        um_mqtt_close(g_mqtt_client);
        um_mqtt_start();
    }


}
int mqtt_subscribe(void)
{
    char sub_qos[1] = {0};
    int ret;
    #if (ENABLE_NV_SAVE_CONFIGINFO)
    const char* sub_topics[] = {g_status->SubscribeTopic};
    #else
    const char* sub_topics[] = {g_syscfg.SubscribeTopic};
    #endif
    // char topic[50] = {0};
    if (g_mqtt_client)
    {
        #if(MQTT_TEXT_ENBLE)
            strcpy(g_syscfg.RtDataPublishTopic, "rt_data_publish_topic_15");
            UM_DEBUG("g_syscfg.RtDataPublishTopic = %s \r\n",g_syscfg.RtDataPublishTopic);
        #endif
        // Subscribe to topic
        UM_DEBUG("Subscribe to topic\n");
        ret = um_mqtt_subscribe(g_mqtt_client, sub_topics, sub_qos, 1);
        // osDelay(3000);
        if (ret < MQTT_ERR_OK) {
            UM_DEBUG("Failed to subscribe topic, err=%d\n", ret);
            um_mqtt_disconnect(g_mqtt_client);
            um_mqtt_close(g_mqtt_client);
            return -1;
        }
        UM_DEBUG("sent subscribe successful, ret=%d", ret);
        return 0;
    }
    return -1;
}
int mqtt_rt_data_publish(char *data, size_t len)
{
    int ret;
    // const char pub_topics[] = {g_syscfg.RtDataPublishTopic};
    if (g_mqtt_client)
    {
        // Publish a message
        #if (ENABLE_NV_SAVE_CONFIGINFO)
        UM_DEBUG("Publish a message.RtDataPublishTopic:%s\n", g_status->RtDataPublishTopic);
        ret = um_mqtt_publish(g_mqtt_client, g_status->RtDataPublishTopic, data, len, 0);
        #else
        UM_DEBUG("Publish a message.RtDataPublishTopic:%s\n", g_syscfg.RtDataPublishTopic);
        ret = um_mqtt_publish(g_mqtt_client, g_syscfg.RtDataPublishTopic, data, len, 0);
        #endif
        // osDelay(3000);
        if (ret < MQTT_ERR_OK) {
            UM_DEBUG("Failed to publish message, err=%d\n", ret);
            // g_restart_flag = true;
            return -1;
        }
        #if (MQTT_CMD_TABLES)
        UM_DEBUG("sent RT publish successful, ret=%d", ret);
        #endif
        return 0;
    }
    return -1;
}
int mqtt_data_publish(char *data, size_t len)
{
    int ret;
    // const char pub_topics[] = {g_syscfg.DataPublishTopic};
    if (g_mqtt_client)
    {
        // Publish a message
        #if (ENABLE_NV_SAVE_CONFIGINFO)
        UM_DEBUG("Publish a message.DataPublishTopic:%s\n", g_status->DataPublishTopic);
        ret = um_mqtt_publish(g_mqtt_client, g_status->DataPublishTopic, data, len, 0);
        #else
        UM_DEBUG("Publish a message.DataPublishTopic:%s\n", g_syscfg.DataPublishTopic);
        ret = um_mqtt_publish(g_mqtt_client, g_syscfg.DataPublishTopic, data, len, 0);
        #endif
        // osDelay(3000);
        if (ret < MQTT_ERR_OK) {
            UM_DEBUG("Failed to publish message, err=%d\n", ret);
            // g_restart_flag = true;
            return -1;
        }
        #if (MQTT_CMD_TABLES)
        UM_DEBUG("sent publish successful, ret=%d", ret);
        #endif
        return 0;
    }
    return -1;
}

void mqtt_disconnect(void)
{
    // Disconnect and close MQTT client
    UM_DEBUG("Disconnect and close MQTT client\n");
    um_mqtt_disconnect(g_mqtt_client);
    um_mqtt_close(g_mqtt_client);
    // MQTT_connect_flag = false;
    g_status->g_mqtt_state = 0;
    g_status->comm_connect = 0;
    g_status->network = 0;
    g_set_gprs_connect = true;
    // um_ril_deactivate_pdp(1);
}
/*获取模组的IP地址 并转换*/
void get_ipaddr(void)
{
    int cid = 1;
    ip_addr_t ip_addr;
    char *ip_str = NULL;
    int ret = uapi_get_ip_addr(cid, SOC_PDN_TYPE_IPV4, &ip_addr);
    if(ret == 0)
    {
        /* 使用简单方法将IPv4地址转换为字符串并打印 */
        /* 直接调用函数处理地址转换,避免复杂的结构体操作 */
        #if (DEBUG)
        UM_DEBUG("IPv4 ADDR: %d.%d.%d.%d\n", 
                    ((uint8_t*)&ip_addr)[0], 
                    ((uint8_t*)&ip_addr)[1], 
                    ((uint8_t*)&ip_addr)[2], 
                    ((uint8_t*)&ip_addr)[3]);
        #endif
        ip_str = ipaddr_ntoa(&ip_addr);
        UM_DEBUG("ip_str: %s\n", ip_str);
        memcpy(g_status->ipaddr, ip_str, strlen(ip_str));
    }
}
