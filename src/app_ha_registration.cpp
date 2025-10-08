#include "app_ha_registration.h"


String obj_id_relay_switch_1;
String obj_id_select_options;

#ifdef ESP32_RELAY_X2    
  String obj_id_relay_switch_2;
#endif

#ifdef SENS_AND_ACT_USING_DHT22   
  String obj_id_dht22_temp;
  String obj_id_dht22_humidity;
#endif

#ifdef SENS_AND_ACT_USING_TMP117
  String obj_id_tmp117_temp;
#endif

#ifdef SENS_AND_ACT_USING_AHT21 
  String obj_id_aht21_temp;
  String obj_id_aht21_humidity;
#endif

#ifdef SENS_AND_ACT_USING_ENS160
  String obj_id_ens160_temp;
  String obj_id_ens160_tvoc;
  String obj_id_ens160_eco2;
#endif

#ifdef SENS_AND_ACT_USING_CCS811
  String obj_id_ccs811_tvoc;
  String obj_id_ccs811_eco2;
#endif

#ifdef SENS_AND_ACT_FREQUENCY_SENSOR
  String obj_id_frequency_sensor; 
#endif //SENS_AND_ACT_FREQUENCY_SENSOR

#ifdef SENS_AND_ACT_ULTRASONIC_DISTANCE
  String obj_id_ultrasonic_distance;
#endif //SENS_AND_ACT_ULTRASONIC_DISTANCE


/*
IMPORTANT: app_ha_device_registration must be called only after MQTT connection is established 
It should be executed either on the on_connect callback or in the main loop after the connection is established.
*/
void app_ha_device_registration(String device_id, String availability_topic, String uid_suffix) {
  
//reset the autogeneration ID counters otherwise they will increase with each reconnect.
reset_ha_discovery_counters();


  obj_id_relay_switch_1 = mqtt_register_switch(device_id, "Relay =Switch #1", "", availability_topic, uid_suffix);


#ifdef DEMO_SELECT_OPTIONS
  String select_options[20] = { "Option1", "Option2", "Option3" };
  obj_id_select_options = mqtt_register_select(device_id, "Options", "", availability_topic, uid_suffix, select_options, 3);
#endif

#ifdef ESP32_RELAY_X2  
  obj_id_relay_switch_2 = mqtt_register_switch(device_id, "Relay Switch #2", "", availability_topic, uid_suffix);
#endif


#ifdef SENS_AND_ACT_USING_DHT22 
  obj_id_dht22_temp = mqtt_register_sensor(device_id, "DHT22 Temperature", "", availability_topic, uid_suffix, "temperature", "°C", 1, 10);
  obj_id_dht22_humidity = mqtt_register_sensor(device_id, "DHT22 Humidity", "", availability_topic, uid_suffix, "humidity", "RH", 1, 10);
#endif

#ifdef SENS_AND_ACT_USING_TMP117
  obj_id_tmp117_temp = mqtt_register_sensor(device_id, "TMP117 Temperature", "", availability_topic, uid_suffix, "temperature", "°C", 1, 10);
#endif

#ifdef SENS_AND_ACT_USING_AHT21 
  obj_id_aht21_temp = mqtt_register_sensor(device_id, "AHT21 Temperature", "", availability_topic, uid_suffix, "temperature", "°C", 1, 10);
  obj_id_aht21_humidity = mqtt_register_sensor(device_id, "AHT21 Humidity", "", availability_topic, uid_suffix, "humidity", "RH", 1, 10);
#endif

#ifdef SENS_AND_ACT_USING_ENS160
  obj_id_ens160_temp = mqtt_register_sensor(device_id, "ENS160 Temperature", "", availability_topic, uid_suffix, "temperature", "°C", 1, 10);
  obj_id_ens160_tvoc = mqtt_register_sensor(device_id, "ENS160 TVOC", "", availability_topic, uid_suffix, "volatile_organic_compounds_parts", "ppb", 1, 10);
  obj_id_ens160_eco2 = mqtt_register_sensor(device_id, "ENS160 eCO2", "", availability_topic, uid_suffix, "carbon_dioxide", "ppm", 1, 10);
#endif

#ifdef SENS_AND_ACT_USING_CCS811
  obj_id_ccs811_tvoc = mqtt_register_sensor(device_id, "CCS811 TVOC", "", availability_topic, uid_suffix, "volatile_organic_compounds_parts", "ppb", 1, 10);
  obj_id_ccs811_eco2 = mqtt_register_sensor(device_id, "CCS811 eCO2", "", availability_topic, uid_suffix, "carbon_dioxide", "ppm", 1, 10);
#endif

#ifdef SENS_AND_ACT_FREQUENCY_SENSOR
  obj_id_frequency_sensor = mqtt_register_sensor(device_id, "Frequency", "", availability_topic, uid_suffix, "frequency", "Hz", 1, 10);
#endif //SENS_AND_ACT_FREQUENCY_SENSOR

#ifdef SENS_AND_ACT_ULTRASONIC_DISTANCE
  obj_id_ultrasonic_distance = mqtt_register_sensor(device_id, "Distance", "", availability_topic, uid_suffix, "distance", "cm", 1, 10);
#endif //SENS_AND_ACT_ULTRASONIC_DISTANCE

  

    //TODO: implement add and remove function for enitities and eliminate HA_AUTO_DISCOVERY
    //remove all entities by publishing empty payloads
    /*
    ha_platform = "switch";
    object_id = "vc_relay";
    mqtt_publish_ha_disco(ha_platform, device_id, object_id, "");

    ha_platform = "sensor";
    object_id = "vc_temperature_dht22";
    mqtt_publish_ha_disco(ha_platform, device_id, object_id, "");

    ha_platform = "sensor";
    object_id = "vc_humidity";
    mqtt_publish_ha_disco(ha_platform, device_id, object_id, "");

    ha_platform = "sensor";
    object_id = "vc_temperature_tmp117";
    mqtt_publish_ha_disco(ha_platform, device_id, object_id, "");
    */
}