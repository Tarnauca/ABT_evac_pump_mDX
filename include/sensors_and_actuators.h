#ifndef __SENSORS_AND_ACTUATORS__
#define __SENSORS_AND_ACTUATORS__

#include <arduino.h>
//Board, and corresponfing peripheral definition
#include "app_config.h"
#include <Wire.h>
#include <Adafruit_TMP117.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_AHTX0.h>
#include <SparkFunCCS811.h> //Click here to get the library: http://librarymanager/All#SparkFun_CCS811
#include "ScioSense_ENS160.h"  // ENS160 library
#include <DHT.h>
#include <DHT_U.h>
#include <math.h>
#include "driver/pcnt.h"  // Pulse count library

#define SENS_AND_ACT_OK 0
#define SENS_AND_ACT_ERROR -1

///Define default peripheral allocation but proper setup should be done in "app_config.h" 
#ifndef BUTTON_PIN 
  #define BUTTON_PIN 0
#endif  

#ifdef SENS_AND_ACT_USING_AHT21
  extern Adafruit_AHTX0 aht;
  //Variables  Tim, reused same names so I did not have to change much.
  extern int ahtx0_tempC;        //To store the temperature in C
  //int ahtx0_tempF;        //temp in F
  extern int ahtx0_humidity;     //To store the humidity
#endif  //SENS_AND_ACT_USING_AHT21

#ifdef SENS_AND_ACT_USING_ENS160
  //ScioSense_ENS160      ens160(ENS160_I2CADDR_0); //0x52
  extern ScioSense_ENS160 ens160; //0x53..ENS160+AHT21
#endif //SENS_AND_ACT_USING_ENS160

#ifdef SENS_AND_ACT_USING_DHT22
  // Feather HUZZAH ESP8266 note: use pins 3, 4, 5, 12, 13 or 14 --
  // Pin 15 can work but DHT must be disconnected during program upload.
  //#define DHTTYPE    DHT11     // DHT 11
  #define DHTTYPE      DHT22     // DHT 22 (AM2302)
  //#define DHTTYPE    DHT21     // DHT 21 (AM2301)

#ifndef DHTPIN
    #define DHTPIN D7
#endif  //DHTPIN

  // See guide for details on sensor wiring and usage:
  //   https://learn.adafruit.com/dht/overview
  extern DHT_Unified dht;
#endif //SENS_AND_ACT_USING_DHT22


#ifdef SENS_AND_ACT_USING_TMP117
extern Adafruit_TMP117  tmp117;
#endif  //SENS_AND_ACT_USING_TMP117

#ifdef SENS_AND_ACT_USING_CCS811
  #ifndef CCS811_ADDR
    #define CCS811_ADDR 0x5B //Default I2C Address
    //#define CCS811_ADDR 0x5A //Alternate I2C Address
    extern CCS811 ccs811Sensor;
  #endif //CCS811_ADDR
#endif  //SENS_AND_ACT_USING_CCS811

#ifdef SENS_AND_ACT_FREQUENCY_SENSOR
  #ifndef FREQUENCY_UPDATE_INTERVAL
    #define FREQUENCY_UPDATE_INTERVAL 1000 // Update frequency every 1000 ms (1 second)
  #endif //FREQUENCY_UPDATE_INTERVAL
  #ifndef PULSE_COUNTER_UNIT
    #define PULSE_COUNTER_UNIT      PCNT_UNIT_0                     // Pulse Count Unit 0
  #endif //PULSE_COUNTER_UNIT
  #ifndef PULSE_INPUT_PIN
    #define PULSE_INPUT_PIN   23                                     // Pulse Input GPIO 4      
  #endif //PULSE_INPUT_PIN                                     // Pulse Input GPIO 4
  #define COUNTER_HIGH_LIMIT      10000                     // Upper count limit 32767
  void init_frequency_measurement(int pulse_input_pin); // Initializes the Pulse Counter
  int read_frequency(float& frequency);
#endif //FREQUENCY_SENSOR

#ifndef WATER_LEVEL_PUMP_START_THRESHOLD
  #define WATER_LEVEL_PUMP_START_THRESHOLD 10.0f //in cm
#endif //WATER_LEVEL_PUMP_START_THRESHOLD

#ifndef WATER_LEVEL_PUMP_STOP_THRESHOLD
  #define WATER_LEVEL_PUMP_STOP_THRESHOLD 5.0f //in cm
#endif //WATER_LEVEL_PUMP_STOP_THRESHOLD

#ifndef WATER_LEVEL_SENSOR_HEIGHT
  #define WATER_LEVEL_SENSOR_HEIGHT 30.0f //in cm
#endif //WATER_LEVEL_SENSOR_HEIGHT


#ifdef SENS_AND_ACT_ULTRASONIC_DISTANCE
  void init_ultrasonic_distance(int trigger_pin, int echo_pin);
  int read_ultrasonic_distance(float& distance);
  extern float sa_distance; //Used for distance sensor
#endif //SENS_AND_ACT_ULTRASONIC_DISTANCE

#ifdef SENS_AND_ACT_FREQUENCY_SENSOR
  extern float sa_frequency;
#endif //SENS_AND_ACT_FREQUENCY_SENSOR


#ifdef SENS_AND_ACT_USING_WATER_PUMP
  extern float sa_water_level_start_threshold; // Threshold to start the water pump
  extern float sa_water_level_stop_threshold; // Threshold to stop the water pump
  extern int sa_water_pump_pin; // Pin for the water pump control
  extern float sa_water_level_sensor_height; // Height of the water level sensor in cm
  extern bool sa_water_pumping_started;
  extern float sa_water_level; // Current water level in cm

  int init_water_pump(int water_pump_pin, bool& water_pumping_started, float water_level_start_threshold, float water_level_stop_threshold, float water_level_sensor_height);
  void start_water_pump();
  void stop_water_pump();
  int determine_water_level(float& water_level, float& distance);
  int water_pump_control(float water_level, bool& water_pumping_started);
#endif //SENS_AND_ACT_USING_WATER_PUMP

extern uint32_t last_sensor_read_time;

extern float sa_temperature;
extern float sa_relative_humidity;


extern int btnPreviousState;
extern int btnConfigurationState;
extern int btnReading;
extern unsigned long lastDebounceTime;  // the last time the output pin was toggled
extern unsigned long debounceDelay;    // the debounce time; increase if the output flickers

extern int relayCtrl1;
#ifdef ESP32_RELAY_X2
extern int relayCtrl2 = HIGH;
#endif

int init_sensors();
int init_actuators();

#endif //__SENSORS_AND_ACTUATORS__
