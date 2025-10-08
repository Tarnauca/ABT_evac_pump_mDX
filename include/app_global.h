#ifndef __APP_GLOBAL_H__
#define __APP_GLOBAL_H__

#include "app_config.h"
#include <Arduino.h>

extern String device_id;
extern String device_name;
extern String device_location;
extern int reset_reason;

//TODO: why useing the typedef dows not work?
//extern ha_mqtt_configuration_t ha_mqtt_conn_config;
extern struct ha_mqtt_configuration ha_mqtt_conn_config;


#endif // __APP_GLOBAL_H__