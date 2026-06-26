#pragma once

struct mg_connection;
typedef void (*mg_event_handler_t)(struct mg_connection *, int ev,
                                   void *ev_data);
void mg_call(struct mg_connection *c, int ev, void *ev_data);
void mg_error(struct mg_connection *c, const char *fmt, ...);

enum {
  MG_EV_ERROR,      // Error                        char *error_message
  MG_EV_OPEN,       // Connection created           NULL
  MG_EV_POLL,       // mg_mgr_poll iteration        uint64_t *uptime_millis
  MG_EV_RESOLVE,    // Host name is resolved        NULL
  MG_EV_CONNECT,    // Connection established       NULL
  MG_EV_ACCEPT,     // Connection accepted          NULL
  MG_EV_TLS_HS,     // TLS handshake succeeded      NULL
  MG_EV_READ,       // Data received from socket    long *bytes_read
  MG_EV_WRITE,      // Data written to socket       long *bytes_written
  MG_EV_CLOSE,      // Connection closed            NULL
  MG_EV_HTTP_HDRS,  // HTTP headers                 struct mg_http_message *
  MG_EV_HTTP_MSG,   // Full HTTP request/response   struct mg_http_message *
  MG_EV_WS_OPEN,    // Websocket handshake done     struct mg_http_message *
  MG_EV_WS_MSG,     // Websocket msg, text or bin   struct mg_ws_message *
  MG_EV_WS_CTL,     // Websocket control msg        struct mg_ws_message *
  MG_EV_MQTT_CMD,   // MQTT low-level command       struct mg_mqtt_message *
  MG_EV_MQTT_MSG,   // MQTT PUBLISH received        struct mg_mqtt_message *
  MG_EV_MQTT_OPEN,  // MQTT CONNACK received        int *connack_status_code
  MG_EV_SNTP_TIME,  // SNTP time received           uint64_t *epoch_millis
  MG_EV_WAKEUP,     // mg_wakeup() data received    struct mg_str *data
  MG_EV_USER        // Starting ID for user events
};

typedef enum
{
  MG_ERROR_NONE = 0,
  MG_ERROR_MEM_ALLOC_FAIL = 10,

  MG_ERROR_TIMEOUT = 50,

  MG_ERROR_TCPIP_RECV_OVERFLOW = 100,
  MG_ERROR_TCPIP_SOCKET_CREATE_FAIL,
  MG_ERROR_TCPIP_SOCKET_BIND_FAIL,
  MG_ERROR_TCPIP_SOCKET_REJECTED,
  MG_ERROR_TCPIP_SOCKET_CONN_FAIL,
  MG_ERROR_TCPIP_SOCKET_SEND_FAIL,

  MG_ERROR_DNS_TIMEOUT = 201,
  MG_ERROR_DNS_LOOKUP_FAILED,
  MG_ERROR_DNS_SERVER_URL_NULL,
  MG_ERROR_DNS_RESOLVER_ERROR,
  MG_ERROR_DNS_SEND_FAILED,
  MG_ERROR_DNS_ERROR,

  MG_ERROR_HTTP_INVALID_TRANSFER_ENCODE = 301,        //Invalid Transfer-Encoding
  MG_ERROR_HTTP_INVALID_CHUNK,                        //Invalid chunk
  MG_ERROR_HTTP_CONNECT_TIMEOUT,
  MG_ERROR_HTTP_RESPONSE_TIMEOUT,
  MG_ERROR_HTTP_SSL_CERT_ERROR,
  MG_ERROR_HTTP_DATA_PARSE_FAIL,
  MG_ERROR_HTTP_REDIRECT_FAILED,

  MG_ERROR_TLS_NOT_ENABLED = 401,
  MG_ERROR_TLS_CONFIG_FAILED,
  MG_ERROR_TLS_HANDSHAKE_FAILED,

  MG_ERROR_TCPIP_SOCKET_CLOSED_NORMAL,

}MG_ERROR_TYPE;
