#include "app_config.h"
#include "app_global.h"
#include "app_utils.h"
#include <abt_utils.h>
#include <fs_utils.h>
#include <watchdog_utils.h>
#include <esp_provisioning.h>
#include <ha_mqtt_com.h>
#include <ha_discovery.h>
#include "app_ha_registration.h"
#include "sensors_and_actuators.h"
#include "ota.h"
#include "app_mqtt_callbacks.h"
#include "app_data_handling.h"


#include <Arduino.h>

#include <U8g2lib.h>

#ifdef U8X8_HAVE_HW_SPI
#include <SPI.h>
#endif
#ifdef U8X8_HAVE_HW_I2C
#include <Wire.h>
#endif

String unique_id_suffix;

U8G2_SSD1306_128X32_UNIVISION_1_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);   // Adafruit ESP8266/32u4/ARM Boards + FeatherWing OLED

int32_t last_status_update_millis = 0; // Last time the status was updated on the display
int32_t last_pump_control_millis = 0; // Last time the status was updated on the display

int update_counter = 0; // Counter to show the screen update for test purposes

//This will be called whenever the web portal is closed and the new parameters are saved
//The device should recofigure itself with the new parameters (e.g. new MQTT connection, HA registration on the new MQTT connection)
void new_prov_param_available_callback() {
  //update the device name to the value read or set during the provisioning
  device_name = String(prov_device_name);
  device_id = String(prov_device_id);
  device_location = String(prov_device_location);

  ha_mqtt_conn_config.device_id = device_id;
  ha_mqtt_conn_config.unique_id_suffix = unique_id_suffix;
  ha_mqtt_conn_config.device_name = device_name;
  ha_mqtt_conn_config.mqtt_server_address = prov_server_address;
  ha_mqtt_conn_config.mqtt_server_port = String(prov_mqtt_port).toInt();
  ha_mqtt_conn_config.mqtt_user = prov_mqtt_user;
  ha_mqtt_conn_config.mqtt_pass = prov_mqtt_pass;
  ha_mqtt_conn_config.app_specific_on_connect_fun = NULL;
  ha_mqtt_conn_config.app_specific_on_connect_fun = mqtt_on_connect_callback;

  Serial.println("\nStart MQTT setup...");
  mqtt_setup(&wifi_client, &ha_mqtt_conn_config);
  
  //DO NOT CALL THIS DIRECLTY HERE. IT WILL BE CALLED IN THE MQTT ON CONNECT CALLBACK FUNCTION
  //app_ha_device_registration(device_id, availability_topic, ha_mqtt_conn_config.unique_id_suffix);

  Serial.println("\nDevice configuration complete. Exiting setup.\n\n");
}

void setup() {
  Serial.begin(115200);
    while (!Serial) {
      ;  // wait for serial port to connect. Needed for native USB port only
    }

  Serial.println("\n\n\n#################################################################################");
  Serial.println("ABT_irrigation_mDX booting...");

  Serial.println("\nBlinking that lovely led...\n");
  //boot_blink_led(LED_PIN, INVERTED_LED_LOGIC, "*");

  #ifdef DISPLAY_USING_OLED_SSD1306
  init_display(0x3c, SDA_PIN, SCL_PIN);
  #endif

  Serial.println("\nEnable watchdog...");
  enable_watchdog();

  Serial.println("\nPrint reset reason...");
  print_reset_reason();

  unique_id_suffix = get_esp_unique_id();
  Serial.println("\nESP Unique ID: " + unique_id_suffix);

  //Create the default device_name and device_id. If not already set (we were able to read them form early configuration 
  //we will use these values as the default ones in the provisioning portal)
  //these values will be overwritten bellow with the values set in the provisioning funtion.
  device_name = DEVICE_NAME_PREFIX + String(" [") + unique_id_suffix + String("]");
  device_id = DEVICE_ID_PREFIX + String("-") + unique_id_suffix;

  Serial.println("Auto-generated device name: " + device_name);
  Serial.println("Auto-generated device ID: " + device_id);

  //Wait for a while for the button to be pressed if you want to trigger the WiFi provisioning portal launch (on 192.168.4.1)
  //If started as AP, the boad SSID is the one defined in DEVICE_PROVISIONING_SSID in app_config.h
  int initProvDelayCycles = 10;
  bool btnReading = digitalRead(BUTTON_PIN);  
  bool requestConfigPortalLaunch = false;
  Serial.println("Press the config button within the next 5 seconds to trigger a device proivisionig with portal launch...\n");

  do{
    delay(500);
    Serial.print(".");
    initProvDelayCycles--;
    reset_watchdog();
    //if a button state change is detected (works with pull-up or pull-down setups)
    if(btnReading != digitalRead(BUTTON_PIN)){
      requestConfigPortalLaunch = true;
      break;
    }
  }  while(initProvDelayCycles);

  Serial.println("\n\nMounting File System...");
  fs_mount();

  //Serial.println("\nInit sensors...");
  init_sensors();

  //Serial.println("\nInit actuators...");
  init_actuators();

  pinMode(PULSE_INPUT_PIN, INPUT_PULLUP);                      // Configures GPIO 4 as input
      
  Serial.println("\nConfigure pulse counter...");
  init_frequency_measurement(PULSE_INPUT_PIN); // Initializes the Pulse Counter
  Serial.println("Counter initialized");

  init_ultrasonic_distance(ULTRASONIC_DISTANCE_TRIGGER_PIN, ULTRASONIC_DISTANCE_ECHO_PIN); // Initializes the Ultrasonic Distance Sensor

  init_water_pump(RELAY_1_CTRL_PIN, sa_water_pumping_started, WATER_LEVEL_PUMP_START_THRESHOLD, WATER_LEVEL_PUMP_STOP_THRESHOLD, WATER_LEVEL_SENSOR_HEIGHT);

  Serial.println("\nInit display...");
  u8g2.begin(); 
  Serial.println("Display initialized");
   
  Serial.println("\nStart provisionning...");
  //if requestConfigPortalLaunch is not set. the provisioning function will try to read config params and connect.
  //if connection fails it will launch the Portal Launch
  //if requestConfigPortalLaunch is set, the portal will started directly
  disable_watchdog();
  start_provisioning(requestConfigPortalLaunch, device_name, device_id, new_prov_param_available_callback);
  requestConfigPortalLaunch = false; //reset the flag

  //Serial.println("\nInit OTA...");
  init_ota();

  enable_watchdog();
}

void loop() {

  if(millis() - last_status_update_millis  > 1000){
    read_frequency(sa_frequency); //return the last computet frequency value in Hz
    Serial.println("\nFrequency: " + String(sa_frequency) + " Hz.");    

    /*read_ultrasonic_distance(app_distance);
    Serial.println("\nDistance: " + String(app_distance) + " cm. Update counter: " + String(update_counter));
    
    int status;
    status = read_water_level(app_water_level, app_distance,  WATER_LEVEL_SENSOR_HEIGHT); // Read the water level from the ultrasonic sensor
*/
    last_status_update_millis = millis();
    update_counter++;
  }


  if(millis() - last_pump_control_millis > 1000){
    //Control the water pump based on the water level
    int status;
    status = determine_water_level(sa_water_level, sa_distance); // Read the water level from the ultrasonic sensor
    
    water_pump_control(sa_water_level, sa_water_pumping_started);
    last_pump_control_millis = millis();
  }

    
  u8g2.firstPage();
  do {
  //u8g2.setFontMode(1); // Transparent
    u8g2.setFontMode(0); // Non-transparent
    u8g2.setFont(u8g2_font_ncenB10_tf);

    char text[128];

    String("D=" + String(int(sa_distance)) + " H=" + String(sa_water_level)).toCharArray(text, 128);
    u8g2.drawStr(0,16, text);


    //String(app_water_pumping_started?"ON":"OFF" + String(" F=") + String(int(sa_frequency)) + " " + String(update_counter)).toCharArray(text, 128);
    String((sa_water_pumping_started?"ON":"OFF") + String(" F=") + String(int(sa_frequency))).toCharArray(text, 128);
    u8g2.drawStr(0,32, text);


  } while ( u8g2.nextPage() );

  reset_watchdog();

  process_provisioning();

  int wifi_connection_status;
  wifi_connection_status = check_wifi_connection();
  if(wifi_connection_status != ESP_PROVISIONING_CONNECTED){
    switch (wifi_connection_status) {
      case ESP_PROVISIONING_NOT_CONNECTED:
        blink_wifi_status(LED_PIN, 1000, "\nNot connected to WiFi AP. Attempting reconnect for " + String(ESP_PROVISIONING_CONNECT_TIMEOUT) + " seconds.");
        #ifdef DISPLAY_USING_OLED_SSD1306
        display_board_name(device_name);
        display_board_ip("WiFi connecting...");
        #endif
        break;
      case ESP_PROVISIONING_CONF_PORTAL_LAUNCHED:
        blink_wifi_status(LED_PIN, 1000, "\nNot connecte to WiFi AP, Configuration portal launched. Connect to the AP and configure the device.");
        #ifdef DISPLAY_USING_OLED_SSD1306
        display_board_name(device_name);
        display_board_ip("WiFi portal launched");
        #endif
        break;
      default:
        blink_wifi_status(LED_PIN, 1000, "\nUnknown WiFi error. ");
        #ifdef DISPLAY_USING_OLED_SSD1306
        display_board_name(device_name);
        display_board_ip("WiFi error");
        #endif
        break;
    }
  }
  else {
    handle_ota();
    mqtt_client_periodic_processor();

    blink_wifi_status(LED_PIN, 1000, "\nWiFi connected");
    #ifdef DISPLAY_USING_OLED_SSD1306
    display_board_name(device_name);
    display_board_ip(WiFi.localIP().toString());
    #endif
  }

  #ifdef DISPLAY_USING_OLED_SSD1306
  update_display();
  #endif

  #ifdef DISPLAY_USING_OLED_SSD1306
  display_heart_beat("*", 1000); 
  #endif

  int mqtt_connection_status;
  mqtt_connection_status = mqtt_manage_connection();
  if(mqtt_connection_status != MQTT_CONNECT_SUCCESS){
    switch(mqtt_connection_status) {
      case MQTT_CONNECT_NO_SETUP:
        blink_mqtt_status(LED_PIN, 500, "\nMQTT Not setup");
        break;
      case MQTT_CONNECT_NO_CONNECTION:
        blink_mqtt_status(LED_PIN, 500, "\nMQTT Could not connect");
        break; 
      default:
        blink_mqtt_status(LED_PIN, 500, "\nMQTT unknown error"); 
    }
  }
  else {
    blink_mqtt_status(LED_PIN, 500, "\nMQTT connected");
  }

  if(mqtt_client_is_connected()){
    app_data_handling();
  }
}
