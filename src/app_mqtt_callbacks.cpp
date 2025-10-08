#include "app_mqtt_callbacks.h"

#include "abt_utils.h"
#include "app_utils.h"
#include "app_global.h"
#include "ha_mqtt_com.h"
#include "app_ha_registration.h"
#include "sensors_and_actuators.h"


void mqtt_on_connect_callback(){
  //IMPORTAN!!! Subscription calls as well as the onMessage callback have to be set in Arduino MQTT lib 
  //ONLY AFTER the connection to the MQTT done

  //initiate Home Assistant auto discovery
  //has to be called before any subscriptions are made so that the object_id's are already generated
  app_ha_device_registration(device_id, availability_topic, ha_mqtt_conn_config.unique_id_suffix);

  mqtt_subcriptions_setup();

  mqtt_register_on_message_callback(mqtt_client_on_message_callback);
}

void mqtt_subcriptions_setup(){
  //Generic device command topic
  String topic = device_id + "/device_command";
  Serial.println("Subscribing to: '"  + topic + "'");
  mqtt_subscribe(topic);

  //First relauy commnand topic
  topic = device_id + "/" + obj_id_relay_switch_1 + "/command";
  Serial.println("_______Subscribing to: '"  + topic + "'");
  mqtt_subscribe(topic);

#ifdef ESP32_RELAY_X2
  //Second relay command topic
  topic = device_id + "/" + obj_id_relay_switch_2 + "/command";
  mqtt_subscribe(topic);
#endif //ESP32_RELAY_X2
}

void mqtt_client_on_message_callback(String &topic, String &payload){
  String topic_item;
  //TODO: Add a mechanism to associate topics with call backs so that this functions is generic.

  Serial.println("_______mqtt_client_on_message_callback for topic: '" + topic + "' with payload '" + payload + "'");


  topic_item = device_id + "/device_command";
  if(topic.equals(topic_item)){
    device_command_handler(topic, payload);
  }
  
  Serial.println("_______mqtt_client_on_message_callback for topic: '" + topic + "' with payload '" + payload + "'");

  topic_item = device_id + "/"+ obj_id_relay_switch_1 + "/command";
  if(topic.equals(topic_item)){
    relay_1_cmd_callback(topic, payload);
  }

#ifdef ESP32_RELAY_X2
  topic_item = device_id + "/" + obj_id_relay_switch_2 + "/command";
  if(topic.equals(topic_item)){
    relay_2_cmd_callback(topic, payload);
  }
#endif //ESP32_RELAY_X2  

}

void device_command_handler(String &sub_topic, String &payload){

  Serial.println("device_command_handler command: " + payload);

  if(payload==String(ABT_HA_MDX_MQTT_CMD_REBOOT)){
    Serial.println("Device Reset command received. Restarting device...");
    mqtt_publish(device_id + "/device_command_response", "Device Reboot command received. Restarting device...", true);
    delay(1000);
    reboot_device();
  } 
  else if(payload==String(ABT_HA_MDX_MQTT_CMD_GET_STATUS)){
    Serial.println("Device Status command received. Sending status...");
    mqtt_publish(device_id + "/device_command_response", get_app_status(), true);

  } else {
    Serial.println("Invalid device command: " + payload);
    mqtt_publish(device_id + "/device_command_response", "Invalid device command \"" + payload + "\"", true);
  } 

}



void relay_1_cmd_callback(String &sub_topic, String &payload){

  Serial.println("relay_1_cmd_callback: " + payload);

  String topic = device_id + "/" + obj_id_relay_switch_1 + "/state";  

  if(payload=="ON"){
    Serial.println("Relay ON");
    relayCtrl1 = 1;
    digitalWrite(RELAY_1_CTRL_PIN, relayCtrl1);
    //Confirm new state
    mqtt_publish(topic, "ON", true);

  } else
  {
    if(payload=="OFF"){
    Serial.println("Relay OFF");
    relayCtrl1 = 0;
    digitalWrite(RELAY_1_CTRL_PIN, relayCtrl1);
    //Confirm new state
    mqtt_publish(topic, "OFF", true);
    }
    else{
      Serial.println("Invalid Relay Command: " + payload);
    }
  }
}


#ifdef ESP32_RELAY_X2
void relay_2_cmd_callback(String &sub_topic, String &payload){

  Serial.println("relay_2_cmd_callback: " + payload);

  String topic = device_id + "/" + obj_id_relay_switch_2 + "/state";  

  if(payload=="ON"){
    Serial.println("Relay ON");
    relayCtrl2 = 1;
    digitalWrite(RELAY_2_CTRL_PIN, relayCtrl2);
    //Confirm new state
    mqtt_publish(topic, "ON", true);

  } else
  {
    if(payload=="OFF"){
    Serial.println("Relay OFF");
    relayCtrl2 = 0;
    digitalWrite(RELAY_2_CTRL_PIN, relayCtrl2);
    //Confirm new state
    mqtt_publish(topic, "OFF", true);
    }
    else{
      Serial.println("Invalid Relay Command: " + payload);
    }
  }
}
  
#endif //ESP32_RELAY_X2

