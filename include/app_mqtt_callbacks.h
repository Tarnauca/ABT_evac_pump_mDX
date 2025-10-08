#ifndef __MQTT_CALLBACKS_H__
#define __MQTT_CALLBACKS_H__

#include "app_config.h"
#include "app_utils.h"
#include <Arduino.h>

#define ABT_HA_MDX_MQTT_CMD_REBOOT "reboot"
#define ABT_HA_MDX_MQTT_CMD_GET_STATUS "status"

void mqtt_on_connect_callback();

void mqtt_subcriptions_setup();

void mqtt_client_on_message_callback(String &topic, String &payload);

void device_command_handler(String &sub_topic, String &payload);

void relay_1_cmd_callback(String &sub_topic, String &payload);

#ifdef ESP32_RELAY_X2
void relay_2_cmd_callback(String &sub_topic, String &payload);
#endif //ESP32_RELAY_X2


#endif //__APP_MQTT_CALLBACKS_H__