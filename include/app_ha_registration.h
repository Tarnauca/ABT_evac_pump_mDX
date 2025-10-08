#ifndef __APP_HA_REGISTRATION_H__
  #define __APP_HA_REGISTRATION_H__

#include "app_config.h"
#include "ha_discovery.h"  


extern String obj_id_relay_switch_1;
extern String obj_id_select_options;

#ifdef ESP32_RELAY_X2    
extern String obj_id_relay_switch_2;
#endif

#ifdef SENS_AND_ACT_USING_DHT22   
extern String obj_id_dht22_temp;
extern String obj_id_dht22_humidity;
#endif

#ifdef SENS_AND_ACT_USING_TMP117
extern String obj_id_tmp117_temp;
#endif

#ifdef SENS_AND_ACT_USING_AHT21 
extern String obj_id_aht21_temp;
extern String obj_id_aht21_humidity;
#endif

#ifdef SENS_AND_ACT_USING_ENS160
extern String obj_id_ens160_temp;
extern String obj_id_ens160_tvoc;
extern String obj_id_ens160_eco2;
#endif

#ifdef SENS_AND_ACT_USING_CCS811
extern String obj_id_ccs811_tvoc;
extern String obj_id_ccs811_eco2;
#endif

#ifdef SENS_AND_ACT_FREQUENCY_SENSOR
extern String obj_id_frequency_sensor; 
#endif //SENS_AND_ACT_FREQUENCY_SENSOR

#ifdef SENS_AND_ACT_ULTRASONIC_DISTANCE
extern String obj_id_ultrasonic_distance;
#endif //SENS_AND_ACT_ULTRASONIC_DISTANCE


void app_ha_device_registration(String device_id, String availability_topic, String uid_suffix);

#endif // __APP_HA_REGISTRATION_H__