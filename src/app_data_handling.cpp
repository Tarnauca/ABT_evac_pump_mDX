#include "app_data_handling.h"

#include "app_global.h"
#include "app_ha_registration.h"
#include "sensors_and_actuators.h"

void app_data_handling(){ 

  //TODO:add improved scheduling mechanism
  if(millis() - last_sensor_read_time > APP_DATA_SENSOR_READING_PERIOD) {
    process_sensor_data();
    last_sensor_read_time = millis();
  }

  btnReading = digitalRead(BUTTON_PIN);

  if(btnReading != btnPreviousState){
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    // whatever the reading is at, it's been there for longer than the debounce
    // delay, so take it as the actual configuration_urlrrent state:

    // if the button state has changed. change the state onlz of relay #1 (if multiple are present on the board).
    if(btnReading != btnConfigurationState){
        btnConfigurationState = btnReading;

      // only toggle the LED if the new button state is LOW
      if (btnConfigurationState == LOW) {
        relayCtrl1 = !relayCtrl1;
        digitalWrite(RELAY_1_CTRL_PIN, relayCtrl1); 
        Serial.println("Relay #1 ctrl is: " + String(relayCtrl1));
        mqtt_publish(device_id + "/" + obj_id_relay_switch_1 +"/state", relayCtrl1?"ON":"OFF", true); // You can activate the retain flag by setting the third parameter to true
      }
    }

  }
  // save the reading. Next time through the loop, it'll be the lastButtonState:
  btnPreviousState = btnReading;
}

//Read sensor data and publish it to MQTT broker
void process_sensor_data(){ 
  sensors_event_t event;
  
#ifdef SENS_AND_ACT_USING_DHT22
    Serial.println(F("Reading DHT22 sensor data..."));
    dht.temperature().getEvent(&event);
    if (isnan(event.temperature)) {
      Serial.println(F("Error reading temperature!"));
      sa_temperature = NAN;
    }
    else {
      Serial.print(F("Temperature: "));
      sa_temperature = event.temperature; 
      Serial.print(sa_temperature);
      Serial.println(F("°C"));
      mqtt_publish(device_id + "/" + obj_id_dht22_temp, String(sa_temperature), true); // You can activate the retain flag by setting the third parameter to true
    }

    
    // Get humidity event and print its value.
    dht.humidity().getEvent(&event);
    if (isnan(event.relative_humidity)) {
      Serial.println(F("Error reading humidity!"));
      sa_relative_humidity = NAN;
    }
    else {
      Serial.print(F("Humidity: "));
      sa_relative_humidity = event.relative_humidity;
      Serial.print(sa_relative_humidity);
      Serial.println(F("%"));
      mqtt_publish(device_id + "/" + obj_id_dht22_humidity, String(sa_relative_humidity), true); // You can activate the retain flag by setting the third parameter to true
    }

    //TODO Add the availability periodin message sending in a separate "task" once every 10-15s
    //mqtt_publish(availability_topic, "online"); 
#endif //SENS_AND_ACT_USING_TMP117

    //TODO add to deidcated "timer" for TMP117 reading
#ifdef SENS_AND_ACT_USING_TMP117
    Serial.println(F("Reading TMP117 sensor data..."));
    tmp117.getEvent(&event);// get temperature
    if (isnan(event.temperature)) {
      Serial.println(F("Error reading temperature!"));
      temperature = NAN;
    }
    else {
      Serial.print(F("Temperature (TMP117): "));
      temperature = event.temperature; 
      Serial.print(temperature);
      Serial.println(F("°C"));
      mqtt_publish(device_id + "/" + obj_id_tmp117_temp, String(temperature), true); // You can activate the retain flag by setting the third parameter to true
    }
#endif //SENS_AND_ACT_USING_TMP117

#ifdef SENS_AND_ACT_USING_AHT21
    Serial.println("Reading AHT21 sensor data...");
    sensors_event_t humidity1, temp; //Tim had to change to  humidity1
    aht.getEvent(&humidity1, &temp);// populate temp and humidity objects with fresh data
    ahtx0_tempC = (temp.temperature);
    //ahtx0_tempF = (temp.temperature)*1.8+32;
    ahtx0_humidity = (humidity1.relative_humidity);
    Serial.print("Temperature: "); 
    Serial.print(ahtx0_tempC); 
    Serial.println(" degrees C");
    //Serial.print("Temperature: "); 
    //Serial.print(ahtx0_tempF); 
    //Serial.println(" degrees F");
    Serial.print("Humidity: "); 
    Serial.print(ahtx0_humidity); 
    Serial.println("% rH");

    mqtt_publish(device_id + "/" + obj_id_aht21_temp, String(ahtx0_tempC), true); // You can activate the retain flag by setting the third parameter to true
    mqtt_publish(device_id + "/" + obj_id_aht21_humidity, String(ahtx0_humidity), true); // You can activate the retain flag by setting the third parameter to true
#endif //SENS_AND_ACT_USING_AHT21

#ifdef SENS_AND_ACT_USING_ENS160
    Serial.println("Reading ENS160 sensor data...");
    //TODO clean-ul
    ens160.begin(true);
    ens160.setMode(ENS160_OPMODE_STD);
    if (ens160.available()) {

        Serial.println("ENS160 sensor available.");
        //Note that you need temperature and RH data to improve sensor readouts
        // Give values to Air Quality Sensor.
        if(ens160.set_envdata(ahtx0_tempC, ahtx0_humidity)){
          Serial.println("ENS160 env data transmission failed.");
        }
        else{
          Serial.println("ENS160 env data transmission successful.");
        }

        Serial.println("ENS160 measure start.");

        ens160.measure(true);
        int ens160_aqi;
        int ens160_tvoc;
        int ens160_eco2;
        
        ens160_aqi = ens160.getAQI();
        ens160_tvoc = ens160.getTVOC();
        ens160_eco2 = ens160.geteCO2();

        Serial.print("AQI: ");Serial.print(ens160_aqi);Serial.print("\t");
        Serial.print("TVOC: ");Serial.print(ens160_tvoc);Serial.print("ppb\t");
        Serial.print("eCO2: ");Serial.print(ens160_eco2);Serial.println("ppm\t");
        //Serial.print("R HP0: ");Serial.print(ens160.getHP0());Serial.print("Ohm\t");
        //Serial.print("R HP1: ");Serial.print(ens160.getHP1());Serial.print("Ohm\t");
        //Serial.print("R HP2: ");Serial.print(ens160.getHP2());Serial.print("Ohm\t");
        //Serial.print("R HP3: ");Serial.print(ens160.getHP3());Serial.println("Ohm");
        mqtt_publish(device_id + "/" + obj_id_ens160_temp, String(ens160_aqi), true); // You can activate the retain flag by setting the third parameter to true
        mqtt_publish(device_id + "/" + obj_id_ens160_tvoc, String(ens160_tvoc), true); // You can activate the retain flag by setting the third parameter to true
        mqtt_publish(device_id + "/" + obj_id_ens160_eco2, String(ens160_eco2), true); // You can activate the retain flag by setting the third parameter to true

      }
      else{
        Serial.println("ENS160 sensor not available.");
      }
#endif //SENS_AND_ACT_USING_ENS160

#ifdef SENS_AND_ACT_USING_CCS811
  if (ccs811Sensor.dataAvailable())
    {
      //Calling this function updates the global tVOC and eCO2 variables
      ccs811Sensor.readAlgorithmResults();
      //printInfoSerial fetches the values of tVOC and eCO2
      //getCO2() gets the previously read data from the library

        int css811_tvoc;
        int css811_eco2;

        css811_tvoc = ccs811Sensor.getTVOC();
        css811_eco2 = ccs811Sensor.getCO2();

        Serial.println("CCS811 data:");
        Serial.print(" CO2 concentration : ");
        Serial.print(css811_eco2);
        Serial.println(" ppm");

        //getTVOC() gets the previously read data from the library
        Serial.print(" TVOC concentration : ");
        Serial.print(css811_tvoc);
        Serial.println(" ppb");

        mqtt_publish(device_id + "/" + obj_id_ccs811_tvoc, String(css811_tvoc), true); // You can activate the retain flag by setting the third parameter to true
        mqtt_publish(device_id + "/" + obj_id_ccs811_eco2, String(css811_eco2), true); // You can activate the retain flag by setting the third parameter to true


      //This sends the temperature data to the CCS811
      ccs811Sensor.setEnvironmentalData(relative_humidity, temperature);
    }
    else if (ccs811Sensor.checkForStatusError())
    {
      //If the CCS811 found an internal error, print it.
      uint8_t error = ccs811Sensor.getErrorRegister();

      if (error == 0xFF) //comm error
      {
        Serial.println("Failed to get ERROR_ID register.");
      }
      else
      {
        Serial.print("Error: ");
        if (error & 1 << 5)
          Serial.print("HeaterSupply");
        if (error & 1 << 4)
          Serial.print("HeaterFault");
        if (error & 1 << 3)
          Serial.print("MaxResistance");
        if (error & 1 << 2)
          Serial.print("MeasModeInvalid");
        if (error & 1 << 1)
          Serial.print("ReadRegInvalid");
        if (error & 1 << 0)
          Serial.print("MsgInvalid");
        Serial.println();
      }
    }
#endif  //SENS_AND_ACT_USING_CCS811    


#ifdef SENS_AND_ACT_FREQUENCY_SENSOR
    Serial.println("Reading Frequency Sensor data...");
    if(read_frequency(sa_frequency) != SENS_AND_ACT_OK){
      Serial.println("Error reading frequency sensor data!");
      sa_frequency = NAN;
    }
    else {
      Serial.println("\nFrequency: " + String(sa_frequency) + " Hz");
      mqtt_publish(device_id + "/" + obj_id_frequency_sensor, String(sa_frequency), true); // You can activate the retain flag by setting the third parameter to true
    }
#endif //SENS_AND_ACT_FREQUENCY_SENSOR


#ifdef SENS_AND_ACT_ULTRASONIC_DISTANCE
    Serial.println("Reading Ultrasonic Distance Sensor data...");
    if(read_ultrasonic_distance(sa_distance) != SENS_AND_ACT_OK){
      Serial.println("Error reading ultrasonic distance sensor data!");
      sa_distance = NAN;
    }
    else {
      //read_ultrasonic_distance(distance) returns the distance in cm
      Serial.print("Distance: " + String(sa_distance) + " cm");
      mqtt_publish(device_id + "/" + obj_id_ultrasonic_distance, String(sa_distance), true); // You can activate the retain flag by setting the third parameter to true
    }
  }
#endif //SENS_AND_ACT_ULTRASONIC_DISTANCE

void process_actuator_data(){
}
