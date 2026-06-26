#ifndef __CONNECT_MQTT_H__
#define __CONNECT_MQTT_H__
#ifdef __cplusplus
extern "C" {
#endif
#include "stdint.h"
#include <stdio.h>

#define MQTT                1

void um_mqtt_init(void);
int mqtt_subscribe(void);

int mqtt_rt_data_publish(char *data, size_t len);
int mqtt_data_publish(char *data, size_t len);

void mqtt_disconnect(void);

void get_ipaddr(void);

#ifdef __cplusplus
}
#endif

#endif