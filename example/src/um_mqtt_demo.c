#include <stdio.h>
#include <string.h>
#include "um_os.h"
#include "um_mqtt.h"
#include "um_sys.h"

#define P_ONENET 1

// MQTT server configuration
#if P_ONENET
#define MQTT_HOST      "mqtt.heclouds.com"
#define MQTT_PORT      6002
#define MQTT_CLIENTID  "628252343"
#define MQTT_USERNAME  "371161"
#define MQTT_PASSWORD  "1234"
#define MQTT_TOPIC     "test"
#define MQTT_PAYLOAD   "{\"temp\":25}"
#define MQTT_KEEPALIVE 120
#else
#define MQTT_HOST      "mqtt.ctwing.cn"
#define MQTT_PORT      1883
#define MQTT_CLIENTID  "10091110863531040005092"
#define MQTT_USERNAME  "10091110863531040005092"
#define MQTT_PASSWORD  "U9D7z8KcRsULXZjrNJAxQEhBJoQrFW3lTocCKl_Z0V0"
#define MQTT_TOPIC     "_8888"
#define MQTT_PAYLOAD   "28"
#define MQTT_KEEPALIVE 120
#endif

static int lock = 0;


// Callback function for MQTT events
void mqtt_event_callback(mqtt_event_type_t event_type, mqtt_event_msg_t* msg, void* user)
{
    (void)(user);
    switch(event_type) {
        case MQTT_EVENT_CONNECT:
            um_uart_printf("[MQTT] Connected, rc=%d\n", msg->connect.rc);
            break;
        case MQTT_EVENT_DISCONNECT:
            um_uart_printf("[MQTT] Disconnected\n");
            break;
        case MQTT_EVENT_PUBLISH:
            um_uart_printf("[MQTT] Published message\n");
            break;
        case MQTT_EVENT_MSG:
            um_uart_printf("[MQTT] Received message: topic=%s, payload=%s\n", msg->msg.topic, msg->msg.payload);
            break;
        case MQTT_EVENT_UNSUBACK:
            um_uart_printf("[MQTT] UNSUBACK\n");
            break;
        case MQTT_EVENT_ERROR:
            um_uart_printf("[MQTT] Error event\n");
            break;
        default:
            um_uart_printf("[MQTT] Event type: %d\n", event_type);
            break;
    }
    lock = 0;
}


void um_mqtt_demo(void)
{
    int handle;
    int ret;
    int state;
    mqtt_option_t g_mqtt_cxt  = {0};
    const char* sub_topics[1] = {MQTT_TOPIC};
    char sub_qos[1] = {0};

    // Open MQTT client
    um_uart_printf("Open MQTT client\n");
    handle = um_mqtt_open(mqtt_event_callback, NULL, 0); // 0: disable SSL
    if (handle < 0) {
        um_uart_printf("Failed to open MQTT client\n");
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
    g_mqtt_cxt.will_qos = 0;
    g_mqtt_cxt.will_retain = 0;
    g_mqtt_cxt.ping_interval = 120;
    g_mqtt_cxt.hostname = MQTT_HOST;
    g_mqtt_cxt.hostport = MQTT_PORT;
    g_mqtt_cxt.clientid = MQTT_CLIENTID;
    g_mqtt_cxt.username = MQTT_USERNAME;
    g_mqtt_cxt.password = MQTT_PASSWORD;

    // Connect to MQTT server
    um_uart_printf("Connect to MQTT server\n");
    ret = um_mqtt_connect(handle, &g_mqtt_cxt);
    osDelay(3000);
    if (ret != MQTT_ERR_OK) {
        um_uart_printf("Failed to connect to MQTT server, err=%d\n", ret);
        um_mqtt_close(handle);
        return;
    }

    // Subscribe to topic
    um_uart_printf("Subscribe to topic\n");
    ret = um_mqtt_subscribe(handle, sub_topics, sub_qos, 1);
    osDelay(3000);
    if (ret < MQTT_ERR_OK) {
        um_uart_printf("Failed to subscribe topic, err=%d\n", ret);
        um_mqtt_disconnect(handle);
        um_mqtt_close(handle);
        return;
    }

    // Publish a message
    um_uart_printf("Publish a message\n");
    ret = um_mqtt_publish(handle, MQTT_TOPIC, MQTT_PAYLOAD, strlen(MQTT_PAYLOAD), 0);
    osDelay(3000);
    if (ret < MQTT_ERR_OK) {
        um_uart_printf("Failed to publish message, err=%d\n", ret);
    }

    // Check connection state
    um_uart_printf("Check connection state\n");
    ret = um_mqtt_get_state(handle, &state);
    if (ret == MQTT_ERR_OK && state == MQTT_STATE_CONNECTED) {
        um_uart_printf("MQTT is connected\n");
    } else {
        um_uart_printf("MQTT is not connected, state=%d\n", state);
    }

    // Unsubscribe topic
    um_uart_printf("Unsubscribe topic\n");
    ret = um_mqtt_unsubscribe(handle, sub_topics, 1);
    osDelay(3000);
    if (ret < MQTT_ERR_OK) {
        um_uart_printf("Failed to unsubscribe topic, err=%d\n", ret);
    }

    // Disconnect and close MQTT client
    um_uart_printf("Disconnect and close MQTT client\n");
    um_mqtt_disconnect(handle);
    um_mqtt_close(handle);

    um_uart_printf("MQTT demo finished\n");
}
