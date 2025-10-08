#include "app_utils.h"
#include "abt_utils.h"
#include "esp_provisioning.h"
#include <ArduinoJson.h>


void boot_blink_led(int led_pin, bool inverted_led_logic, String console_msg) {
  bool led_on;
  bool led_off;

  if (inverted_led_logic) {
    led_on = LOW;
    led_off = HIGH;
  } else {
    led_on = HIGH;
    led_off = LOW;
  }

  pinMode(led_pin, OUTPUT); // Set the LED pin as output

  digitalWrite(led_pin, led_off); 
  delay(1000); 

  //short blink 1
  digitalWrite(led_pin, led_off); 
  delay(250); 
  digitalWrite(led_pin, led_on);
  if(console_msg != ""){
    Serial.print(console_msg);
  }  
  delay(250); 

  //short blink 2
  digitalWrite(led_pin, led_off); 
  delay(250); 
  digitalWrite(led_pin, led_on);
  if(console_msg != ""){
    Serial.print(console_msg);
  }  
  delay(250); 

  //short blink 3
  digitalWrite(led_pin, led_off); 
  delay(250); 
  digitalWrite(led_pin, led_on);
  if(console_msg != ""){
    Serial.print(console_msg);
  }  
  delay(250); 

  //long blink 1
  digitalWrite(led_pin, led_off); 
  delay(500); 
  digitalWrite(led_pin, led_on);
  if(console_msg != ""){
    Serial.print(console_msg);
  }  
  delay(500); 

  //long blink 2
  digitalWrite(led_pin, led_off); 
  delay(500); 
  digitalWrite(led_pin, led_on);
  if(console_msg != ""){
    Serial.print(console_msg);
  }  
  delay(500); 

  //long blink 3
  digitalWrite(led_pin, led_off); 
  delay(500); 
  digitalWrite(led_pin, led_on);
  if(console_msg != ""){
    Serial.print(console_msg);
  }  
  delay(500); 

  //back to closed 
  digitalWrite(led_pin, led_off); 
  delay(1000); 
}

void blink_mqtt_status(int led_pin, unsigned long blink_delay_ms, String console_msg) {
  static unsigned long last_blink_time = 0;
  last_blink_time = blink_led(led_pin, blink_delay_ms, last_blink_time, console_msg);
}

void blink_wifi_status(int led_pin, unsigned long blink_delay_ms, String console_msg) {
  static unsigned long last_blink_time = 0;
  last_blink_time = blink_led(led_pin, blink_delay_ms, last_blink_time, console_msg);
}

void heart_bit(int led_pin, unsigned long blink_delay_ms, String console_msg) {
  static unsigned long last_blink_time = 0;
  last_blink_time = blink_led(led_pin, blink_delay_ms, last_blink_time, console_msg);
}
 
String get_app_status() {
  /*String device_name; 
  String device_id; 
  String device_type, String location, String ip_address, String reboot_cause, String reboot_timestamp, String alive_duration*/

  // Create a JSON document
  StaticJsonDocument<256> doc;

  // Add the fields to the JSON document
  doc["device_name"] = device_name ;
  doc["device_id"] = device_id;
  doc["device_model"] = ABT_DEVICE_MODEL;
  doc["location"] = device_location; // Replace with actual location from the provisioning process
  doc["ip_address"] = get_device_ip();
  doc["reboot_cause_core_0"] = reset_reason_to_string(get_reset_reason(0));
  doc["reboot_cause_core_1"] = reset_reason_to_string(get_reset_reason(1));
  doc["reboot_timestamp"] = "n.a.";
  doc["device_up_tinme"] = seconds_to_readable_duration(get_device_uptime());
  doc["connection_duration"] = seconds_to_readable_duration(get_connection_duration());
  doc["connect_times"] = get_connect_times();

  
  // Serialize the JSON document to a string
  String jsonString;
  serializeJson(doc, jsonString);

  // Return the JSON string
  return jsonString;
}


