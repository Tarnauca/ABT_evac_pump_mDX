#ifndef __APP_CONFIG_H__
#define __APP_CONFIG_H__

#include <Arduino.h>


#define ABT_DEVICE_MANUFACTURER "ABT BeTa"
//#define ABT_DEVICE_MODEL "n.a."
//#define ABT_DEVICE_SW_VERSION "0.2.1"
//#define ABT_DEVICE_HW_VERSION "0.1.1"
//#define ABT_DEVICE_CONFIGURATION_URL "http://nnn.nnn.nnn.nnn/config";  //web interface for device, with discovery toggle
#define ABT_DEVICE_SW_VERSION "0.2.1"

#ifndef ABT_DEVICE_CONFIGURATION_URL
  #define ABT_DEVICE_CONFIGURATION_URL "http://nnn.nnn.nnn.nnn/config";  //web interface for device, with discovery toggle
#endif

//3 seconds WDT
#define WDT_TIMEOUT 10

//Enable the MQTT related part of the provisioning code
#define DEVICE_PROVISIONING_MQTT
#define DEVICE_PROVISIONING_SSID "ABT HA Device"
#define DEVICE_PROVISIONING_PASSWORD "password"
#define ABT_SERVER_ADDRESS "mesteresc.eu"

//MQTT and Home Assistant related config
#define DEVICE_NAME_PREFIX "ABT HA Device"
#define DEVICE_ID_PREFIX "abt_device"

#define WATER_PUMP_CTRL_PIN 4
#define WATER_PUMP_START_LEVEL 25.0f
#define WATER_PUMP_STOP_LEVEL 10.0f


//!!! Define only one board type.
//#define ESP32_C3_SUPERMINI_DEV_BOARD

#define ESP32_30P_EXP_BOARD

//#define ESP32_DEVKIIT_V4_CONF1
//#define ESP8266_LOLIN_D1_MINI_CONF1
//#define ESP32_RELAY_AC_X1       //Single relay board. AC powerered (Aliexpress)
//#define ESP32_RELAY_X2        //Dual relay board. DC powered (Aliexpress)
//#define ESP8266_DEVKITC_v2  //This board does not support Acceess Point mode, neither with the basic WiFiAP example from ARDUINO. DO NOT USE IT! 
//#define ESP8266_NODE_MCU_9_6_OLED

#define WATER_PUMP_CONTROL
#define SENS_AND_ACT_FREQUENCY_SENSOR
#define SENS_AND_ACT_ULTRASONIC_DISTANCE
#define SENS_AND_ACT_USING_DHT22
//#define SENS_AND_ACT_USING_TMP117 //TODO: Check alternative library for TMP117. If no sensor is connected the init code will generate a reset.
//#define SENS_AND_ACT_USING_ENS160
//#define SENS_AND_ACT_USING_AHT21
//#define SENS_AND_ACT_USING_CCS811
//#define DEMO_SELECT_OPTIONS
//#define DISPLAY_USING_OLED_SSD1306

#ifdef ESP32_RELAY_AC_X1
  #define BUTTON_PIN 0
  #define RELAY_1_CTRL_PIN 16    
  #define LED_PIN 23
  #define INVERTED_LED_LOGIC true //TODO: check on the board if the LED is active LOW or HIGH.
  #define DHTPIN 27     // Digital pin connected to the DHT sensor 
  #define ABT_DEVICE_MODEL "ESP32_RELAY_AC_X1"
  #define ABT_DEVICE_HW_VERSION "1.0.0"
#endif

#ifdef ESP32_RELAY_X2
  #define BUTTON_PIN 0
  #define RELAY_1_CTRL_PIN 16   
  #define RELAY_2_CTRL_PIN 17
  #define LED_PIN 23    
  #define INVERTED_LED_LOGIC true //TODO: check on the board if the LED is active LOW or HIGH.
  #define DHTPIN 27     // Digital pin connected to the DHT sensor 
  #define ABT_DEVICE_MODEL "ESP32_RELAY_AC_X2"
  #define ABT_DEVICE_HW_VERSION "1.0.0"
#endif


#ifdef ESP32_30P_EXP_BOARD
  #define BUTTON_PIN 0
  #define KEY_1_UP 32
  #define KEY_2_DOWN 33
  #define KEY_3_HASH 25
  #define KEY_4_ASTERISK 26
  #define RELAY_1_CTRL_PIN 2    //This is also connected to the onboard LED on the ESP8266_LOLIN_D1_MINI board
  #define LED_PIN RELAY_1_CTRL_PIN ///!!!!! Same pin. 
  #define INVERTED_LED_LOGIC true //TODO: check on the board if the LED is active LOW or HIGH.
  #define DHTPIN 27     // Digital pin connected to the DHT sensor
  #define PULSE_INPUT_PIN 23 //Input pin 
  #define ABT_DEVICE_MODEL "ESP32_DEVKIIT_V4_CONF1"
  #define ABT_DEVICE_HW_VERSION "4.0.0"
  #define ULTRASONIC_DISTANCE_TRIGGER_PIN 5
  #define ULTRASONIC_DISTANCE_ECHO_PIN 18
#endif

#ifdef ESP32_DEVKIIT_V4_CONF1
  #define BUTTON_PIN 0
  #define RELAY_1_CTRL_PIN 2    //This is also connected to the onboard LED on the ESP8266_LOLIN_D1_MINI board
  #define LED_PIN RELAY_1_CTRL_PIN ///!!!!! Same pin. 
  #define INVERTED_LED_LOGIC true //TODO: check on the board if the LED is active LOW or HIGH.
  #define DHTPIN 27     // Digital pin connected to the DHT sensor 
  #define ABT_DEVICE_MODEL "ESP32_DEVKIIT_V4_CONF1"
  #define ABT_DEVICE_HW_VERSION "4.0.0"
  #define ULTRASONIC_DISTANCE_TRIGGER_PIN 5
  #define ULTRASONIC_DISTANCE_ECHO_PIN 18
#endif  

#ifdef ESP32_C3_SUPERMINI_DEV_BOARD
  #define BUTTON_PIN 9
  #define RELAY_1_CTRL_PIN 8    //This is also connected to the onboard LED on the board and I2C SDA
  #define LED_PIN RELAY_1_CTRL_PIN ///!!!!! Same pin. 
  #define INVERTED_LED_LOGIC true //TODO: check on the board if the LED is active LOW or HIGH.
  #define DHTPIN 3     // Digital pin connected to the DHT sensor 
  #define ABT_DEVICE_MODEL "ESP32_C3_SUPERMINI_DEV_BOARD"
  #define ABT_DEVICE_HW_VERSION "1.0.0"
#endif  

#ifdef ESP8266_LOLIN_D1_MINI_CONF1
  #define BUTTON_PIN D3
  #define RELAY_1_CTRL_PIN 2    //This is also connected to the onboard LED on the ESP8266_LOLIN_D1_MINI board
  #define LED_PIN RELAY_1_CTRL_PIN ///!!!!! Same pin. 
  #define INVERTED_LED_LOGIC true //TODO: check on the board if the LED is active LOW or HIGH.
  #define DHTPIN D7     // Digital pin connected to the DHT sensor
  #define ABT_DEVICE_MODEL "ESP8266_LOLIN_D1_MINI_CONF1"
  #define ABT_DEVICE_HW_VERSION "1.0.0" 
#endif

#ifdef ESP8266_NODE_MCU_9_6_OLED
  #define BUTTON_PIN D3 //????
  #define RELAY_1_CTRL_PIN D0    //This is also connected to the onboard LED on the ESP8266_LOLIN_D1_MINI board
  #define LED_PIN RELAY_1_CTRL_PIN ///!!!!! Same pin. 
  #define INVERTED_LED_LOGIC true //TODO: check on the board if the LED is active LOW or HIGH.
  #define DHTPIN D7     // Digital pin connected to the DHT sensor
  #define ABT_DEVICE_MODEL "ESP8266_NODE_MCU_9_6_OLED"
  #define ABT_DEVICE_HW_VERSION "1.0.0"
  #define SDA_PIN 14
  #define SCL_PIN 12 
#endif


#endif // __APP_CONFIG_H__