#include "sensors_and_actuators.h"

#include "watchdog_utils.h"

#ifdef SENS_AND_ACT_USING_AHT21
  Adafruit_AHTX0 aht;
  //Variables  Tim, reused same names so I did not have to change much.
  int ahtx0_tempC;        //To store the temperature in C
  //int ahtx0_tempF;        //temp in F
  int ahtx0_humidity;     //To store the humidity
#endif  //SENS_AND_ACT_USING_AHT21

#ifdef SENS_AND_ACT_USING_ENS160
  //ScioSense_ENS160      ens160(ENS160_I2CADDR_0); //0x52
  ScioSense_ENS160      ens160(ENS160_I2CADDR_1); //0x53..ENS160+AHT21
#endif //SENS_AND_ACT_USING_ENS160


#ifdef SENS_AND_ACT_USING_DHT22
/*
  // Feather HUZZAH ESP8266 note: use pins 3, 4, 5, 12, 13 or 14 --
  // Pin 15 can work but DHT must be disconnected during program upload.
  //#define DHTTYPE    DHT11     // DHT 11
  //#define DHTTYPE    DHT22     // DHT 22 (AM2302)

#ifndef DHTPIN
    #define DHTPIN D7
#endif  //DHTPIN
*/


  // See guide for details on sensor wiring and usage:
  //   https://learn.adafruit.com/dht/overview
  DHT_Unified dht(DHTPIN, DHTTYPE);
#endif //SENS_AND_ACT_USING_DHT22


#ifdef SENS_AND_ACT_USING_TMP117
  Adafruit_TMP117  tmp117;
#endif  //SENS_AND_ACT_USING_TMP117

#ifdef SENS_AND_ACT_USING_CCS811
  #ifndef CCS811_ADDR
    #define CCS811_ADDR 0x5B //Default I2C Address
    //#define CCS811_ADDR 0x5A //Alternate I2C Address
  #endif //CCS811_ADDR
  CCS811 ccs811Sensor(CCS811_ADDR);
#endif  //SENS_AND_ACT_USING_CCS811


uint32_t last_sensor_read_time = 0;

float sa_temperature = NAN;
float sa_relative_humidity = NAN;

#ifdef SENS_AND_ACT_FREQUENCY_SENSOR
  float sa_frequency = NAN;
#endif //SENS_AND_ACT_FREQUENCY_SENSOR

#ifdef SENS_AND_ACT_ULTRASONIC_DISTANCE
  #define SOUND_SPEED 0.034
  #define CM_TO_INCH 0.393701
  #define ULTRASONIC_DITANCE_TIMEOUT_US 50000 // Timeout in microseconds (50 ms), aprox 8,5m

  int sa_trigger_pin = 5;
  int sa_echo_pin = 18;
  float sa_distance = NAN; //Used for distance sensor
#endif //SENS_AND_ACT_ULTRASONIC_DISTANCE

#ifdef SENS_AND_ACT_USING_WATER_PUMP
  float sa_water_level_start_threshold;
  float sa_water_level_stop_threshold;
  int sa_water_pump_pin;
  float sa_water_level_sensor_height;
  bool sa_water_pumping_started = false;
  float sa_water_level = NAN;
#endif //SENS_AND_ACT_USING_WATER_PUMP

int btnPreviousState;
int btnConfigurationState;
int btnReading;
unsigned long lastDebounceTime = 0;  // the last time the output pin was toggled
unsigned long debounceDelay = 50;    // the debounce time; increase if the output flickers

int relayCtrl1 = HIGH;
#ifdef ESP32_RELAY_X2
int relayCtrl2 = HIGH;
#endif

long previous_millis; //store timestamp to implement an basic scheduler

int init_sensors(){
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  //Just read the button. The relay state is toggled whenever the button is pressed
  btnPreviousState = digitalRead(BUTTON_PIN);

  Serial.println("Buton state is: " + String(btnPreviousState) );

#ifdef SENS_AND_ACT_USING_DHT22
  Serial.println(F("DHTxx Unified Sensor Init..."));
  dht.begin();
  // Print temperature sensor details.
  sensor_t sensor;
  dht.temperature().getSensor(&sensor);
  Serial.println(F("------------------------------------"));
  Serial.println(F("Temperature Sensor"));
  Serial.print  (F("Sensor Type: ")); Serial.println(sensor.name);
  Serial.print  (F("Driver Ver:  ")); Serial.println(sensor.version);
  Serial.print  (F("Unique ID:   ")); Serial.println(sensor.sensor_id);
  Serial.print  (F("Max Value:   ")); Serial.print(sensor.max_value); Serial.println(F("°C"));
  Serial.print  (F("Min Value:   ")); Serial.print(sensor.min_value); Serial.println(F("°C"));
  Serial.print  (F("Resolution:  ")); Serial.print(sensor.resolution); Serial.println(F("°C"));
  Serial.println(F("------------------------------------"));
  // Print humidity sensor details.
  dht.humidity().getSensor(&sensor);
  Serial.println(F("Humidity Sensor"));
  Serial.print  (F("Sensor Type: ")); Serial.println(sensor.name);
  Serial.print  (F("Driver Ver:  ")); Serial.println(sensor.version);
  Serial.print  (F("Unique ID:   ")); Serial.println(sensor.sensor_id);
  Serial.print  (F("Max Value:   ")); Serial.print(sensor.max_value); Serial.println(F("%"));
  Serial.print  (F("Min Value:   ")); Serial.print(sensor.min_value); Serial.println(F("%"));
  Serial.print  (F("Resolution:  ")); Serial.print(sensor.resolution); Serial.println(F("%"));
  Serial.println(F("------------------------------------"));
  // Set delay between sensor readings based on sensor details.
#endif //SENS_AND_ACT_USING_DHT22

#ifdef SENS_AND_ACT_USING_TMP117
  Serial.println("Looking for TMP117...");

  //int tryout = 5;
   // Try to initialize!
   
  if (!tmp117.begin()) {
    Serial.println("Failed to find TMP117 chip");    
  }
  else {
    Serial.println("TMP117 Found!");
    // Raising the number of averaged temperature samples (individual measurements) will make
    // measurements take longer but will make them less sensitive to quick, temporary changes.

    // tmp117.setAveragedSampleCount(TMP117_AVERAGE_32X);
    Serial.print("Temperature averaged from ");
    switch(tmp117.getAveragedSampleCount()){
      case TMP117_AVERAGE_1X: Serial.print(" 1");break;
      case TMP117_AVERAGE_8X: Serial.print(" 8");break;
      case TMP117_AVERAGE_32X: Serial.print(" 32");break;
      case TMP117_AVERAGE_64X: Serial.print(" 64");break;
    }
    Serial.println(" samples");

    // Adjusting the read delay will allow you to change the sensor's behavior to fir your needs.
    // In normal circumstances temperature doesn't change quickly, however other situations such as
    // when the temperature is being changed by a heater or cooler, less time between readings  will
    // allow you to know more accurately when the temperature is at a given value.

    // tmp117.setReadDelay(TMP117_DELAY_125_MS);
    Serial.print("Interval between reads is at least ");
    switch(tmp117.getReadDelay()){
      case TMP117_DELAY_0_MS: Serial.print(0); break;
      case TMP117_DELAY_125_MS: Serial.print(125); break;
      case TMP117_DELAY_250_MS: Serial.print(250); break;
      case TMP117_DELAY_500_MS: Serial.print(500); break;
      case TMP117_DELAY_1000_MS: Serial.print(1000); break;
      case TMP117_DELAY_4000_MS: Serial.print(4000); break;
      case TMP117_DELAY_8000_MS: Serial.print(8000); break;
      case TMP117_DELAY_16000_MS: Serial.print(16000); break;
    }
    Serial.println(" milliseconds");

    // Changing the measurement mode will have a large impact on the power usage of the sensor,
    // Since you can turn it off when not used!

    // Set a mode; other options are below (TMP117_MODE...) or can be found in the documentation
    // tmp117.setMeasurementMode(TMP117_MODE_SHUTDOWN);
    Serial.print("Measurement mode: ");
    switch(tmp117.getMeasurementMode()){
      case TMP117_MODE_SHUTDOWN: Serial.println("Shut down"); break;
      // This will almost never be read because of the switch to SHUTDOWN after the measurement is
      // taken.
      case TMP117_MODE_ONE_SHOT: Serial.println("One shot"); break;
      case TMP117_MODE_CONTINUOUS: Serial.println("Continuous"); break;
    }

    // Set a positive or negative offset here to see how it changes the measured values.
    // A temperature offset can be used to adjust for a static bias in measuremets

    // tmp117.setOffset(10.4f);
    float temp_offset = tmp117.getOffset();
    if (temp_offset != 0){
      sensors_event_t temp;
      tmp117.getEvent(&temp);// get temperature
      Serial.print("Temperature without offset:"); Serial.print(temp.temperature);Serial.println(" C");
      Serial.println("");
      Serial.print("Temperatures with offset of "); Serial.print(temp_offset, 1); Serial.println(" C:");
    }

    Serial.println("");
  }
#endif //SENS_AND_ACT_USING_TMP117

#ifdef SENS_AND_ACT_USING_ENS160
  Serial.println("------------------------------------------------------------");
  Serial.println("ENS160 - Digital air quality sensor");
  Serial.println();
  Serial.println("Sensor readout in standard mode");
  Serial.println();
  Serial.println("------------------------------------------------------------");
  reset_watchdog(); //Reset watchdog timer to avoid reset during sensor initialization
  delay(1000);
  reset_watchdog(); //Reset watchdog timer to avoid reset during sensor initialization
  reset

  Serial.print("ENS160...");
  ens160.begin();
  Serial.println(ens160.available() ? "done." : "failed!");
  if (ens160.available()) {
    // Print ENS160 versions
    Serial.print("\tRev: "); Serial.print(ens160.getMajorRev());
    Serial.print("."); Serial.print(ens160.getMinorRev());
    Serial.print("."); Serial.println(ens160.getBuild());
  
    Serial.print("\tStandard mode ");
    Serial.println(ens160.setMode(ENS160_OPMODE_STD) ? "done." : "failed!");
  }
#endif  //SENS_AND_ACT_USING_ENS160


#ifdef SENS_AND_ACT_USING_AHT21
  // AHT20 start
  Serial.println("Adafruit AHT10/AHT20 demo!");
  
  if (! aht.begin()) {
    Serial.println("Could not find AHT? Check wiring");
  }
  Serial.println("AHT10 or AHT20 found");
  //AHT20 end
#endif //SENS_AND_ACT_USING_AHT21

#ifdef SENS_AND_ACT_USING_CCS811
  Wire.begin(); //Inialize I2C Hardware
  //This begins the CCS811 sensor and prints error status of .beginWithStatus()
  CCS811Core::CCS811_Status_e returnCode = ccs811Sensor.beginWithStatus();
  Serial.print("CCS811 begin exited with: ");
  Serial.println(ccs811Sensor.statusString(returnCode));
#endif  // SENS_AND_ACT_USING_CCS811

#ifdef SENS_AND_ACT_FREQUENCY_SENSOR

#endif //FREQUENCY_SENSOR

  return SENS_AND_ACT_OK;
}

int init_actuators(){
  pinMode(RELAY_1_CTRL_PIN, OUTPUT);
  digitalWrite(RELAY_1_CTRL_PIN, relayCtrl1);

  #ifdef ESP32_RELAY_X2
  pinMode(RELAY_2_CTRL_PIN, OUTPUT);
  digitalWrite(RELAY_2_CTRL_PIN, relayCtrl1);
  #endif


  #ifdef LED_PIN
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, 1);
  #endif

  return SENS_AND_ACT_OK;
}

#ifdef SENS_AND_ACT_FREQUENCY_SENSOR
  volatile int16_t pulses_count = 0;
  volatile int16_t counter_overflow=0;                                     // Overflow counter for the Pulse Counter
  pcnt_unit_t counter_unit = PULSE_COUNTER_UNIT;                     // Pulse Counter Unit
  portMUX_TYPE counter_mux = portMUX_INITIALIZER_UNLOCKED;
  pcnt_isr_handle_t counter_of_isr_handle = NULL;                 // Interrupt handler - not used

  unsigned long last_millis_freq = 0;
  unsigned long current_millis_freq = 0;
  float frequency_measurement;

  int32_t get_extended_pulses_counter() {
    int16_t pulses = 0;
    pcnt_get_counter_value(PULSE_COUNTER_UNIT, &pulses);
    long int extended_pulses;
    int16_t counter_overflow_safe;

    portENTER_CRITICAL_ISR(&counter_mux);
    counter_overflow_safe = counter_overflow; // Calculate the extended pulses counter
    portEXIT_CRITICAL_ISR(&counter_mux);

    extended_pulses = counter_overflow_safe * COUNTER_HIGH_LIMIT + pulses; // Calculate the extended pulses counter

    return extended_pulses;
  }

  //------------------------------------------------------------------------------------
  void IRAM_ATTR  isr_counter_overflow(void *arg)
  {
    portENTER_CRITICAL_ISR(&counter_mux);
    counter_overflow++;
    portEXIT_CRITICAL_ISR(&counter_mux);
    pcnt_counter_clear(counter_unit);                      // Clears and resets the Pulse Counter
  }

  //------------------------------------------------------------
  void pulse_counter_init (int input_pin, pcnt_unit_t counter_unit, int16_t counter_high_limit, void (*isr_counter_high_limit)(void *), pcnt_isr_handle_t *isr_handle ) // Initializes the pulse counter
  {
    pcnt_config_t counter_config = { };                    // Instance of the Pulse Counter configuration structure
    counter_config.pulse_gpio_num = input_pin;             
    counter_config.pos_mode = PCNT_COUNT_INC;              // Count on pulse rising edge
    counter_config.counter_h_lim = counter_high_limit;     // Maximum count limit
    counter_config.unit = counter_unit;                        
    counter_config.channel = PCNT_CHANNEL_0;               // Channel 0 of the selected unit of the Pulse Counter
    pcnt_unit_config(&counter_config);                     // Configures the registers of the Pulse Counter

    // pcnt_set_filter_value(counter_unit, 1000);                     // Configures the input filter value
    //pcnt_filter_enable(counter_unit);                              // Enables the input filter
    //The filter will reduce the noise on the input signal. The filter value is in APB_CLK cycles. BUT it will also reduce the maximum frequency that can be measured. 
    
    pcnt_counter_pause(counter_unit);                              // Pauses the Pulse Counter
    pcnt_counter_clear(counter_unit);                              // Clears and resets the Pulse Counter

    pcnt_event_enable(counter_unit, PCNT_EVT_H_LIM);               // Enables event - interrupt on maximum count limit
    //pcnt_isr_register(isr_counter_high_limit, NULL, 0, isr_handle);  // Configures the interrupt handler
    //ESP_ERROR_CHECK(pcnt_isr_register(isr_counter_high_limit, NULL, 0, &counter_of_isr_handle));  // Configures the interrupt handler

    pcnt_isr_service_install(0);                                   // Installs the Pulse Counter ISR service
    pcnt_isr_handler_add(counter_unit, isr_counter_high_limit, NULL);
    
    pcnt_intr_enable(counter_unit);                                // Enables the Pulse Counter interrupts

    pcnt_counter_resume(counter_unit);                             // Resumes the Pulse Counter
  }

  void init_frequency_measurement(int pulse_input_pin){
    pulse_counter_init(pulse_input_pin, PULSE_COUNTER_UNIT, COUNTER_HIGH_LIMIT, isr_counter_overflow, &counter_of_isr_handle);  // Initializes the Pulse Counter
  } 

  int read_frequency(float& frequency){//compute the frequency of the pulses
    if(millis() - last_millis_freq > FREQUENCY_UPDATE_INTERVAL) {
      current_millis_freq = millis(); // Get the current millis value
      frequency = float(get_extended_pulses_counter()) / (current_millis_freq - last_millis_freq)  * 1000; // Calculate frequency   
      pcnt_counter_clear(counter_unit);
      last_millis_freq = current_millis_freq; // Update the last millis value
      
      portENTER_CRITICAL_ISR(&counter_mux);
      counter_overflow = 0;
      portEXIT_CRITICAL_ISR(&counter_mux);
    }

    return SENS_AND_ACT_OK; // Return the frequency value
  }
#endif //SENS_AND_ACT_FREQUENCY_SENSOR

#ifdef SENS_AND_ACT_ULTRASONIC_DISTANCE
  void init_ultrasonic_distance(int trigger_pin, int echo_pin) {
    sa_trigger_pin = trigger_pin;
    sa_echo_pin = echo_pin;  
    pinMode(sa_trigger_pin, OUTPUT); // Sets the trigPin as an Output
    pinMode(sa_echo_pin, INPUT); // Sets the echoPin as an Input
  }

  int read_ultrasonic_distance(float& distance) {
    float duration;
    // Clears the trigPin
    digitalWrite(sa_trigger_pin, LOW);
    delayMicroseconds(2);
    // Sets the trigPin on HIGH state for 10 micro seconds
    digitalWrite(sa_trigger_pin, HIGH);
    delayMicroseconds(10);
    digitalWrite(sa_trigger_pin, LOW);
    
    // Reads the echoPin, returns the sound wave travel time in microseconds
    duration = pulseIn(sa_echo_pin, HIGH, ULTRASONIC_DITANCE_TIMEOUT_US);
    
    // Calculate the distance in cm
    distance = duration * SOUND_SPEED/2;
    
    // Convert to inches
    //distanceInch = distanceCm * CM_TO_INCH;

    return SENS_AND_ACT_OK; // Return the distance in cm
  }
#endif //SENS_AND_ACT_ULTRASONIC_DISTANCE



#ifdef SENS_AND_ACT_USING_WATER_PUMP

int init_water_pump(int water_pump_pin, bool& water_pumping_started, float water_level_start_threshold, float water_level_stop_threshold, float water_level_sensor_height) {
  sa_water_level_start_threshold = water_level_start_threshold; // Set the start threshold for water level
  sa_water_level_stop_threshold = water_level_stop_threshold; // Set the stop threshold for water level 
  sa_water_pump_pin = water_pump_pin; // Set the water pump pin
  sa_water_level_sensor_height = water_level_sensor_height; // Set the height of the water level sensor
  // Initialize the water pump pin
  pinMode(sa_water_pump_pin, OUTPUT); 
  stop_water_pump(); // Ensure the water pump is initially off
  water_pumping_started = false;
  Serial.println("Water pump initialized on pin: " + String(sa_water_pump_pin));
  // Set the water level thresholds
  
  return SENS_AND_ACT_OK; // Return success status
}

int determine_water_level(float& water_level, float& distance) {
  int status;
  status = read_ultrasonic_distance(distance);
  Serial.println("\n_________________Distance from ultrasonic sensor: " + String(distance) + " cm");
  water_level = sa_water_level_sensor_height - distance; // Calculate water level based on sensor height and distance
  Serial.println("\n_________________Water level: " + String(water_level) + " cm");
  return status;
}


void start_water_pump() {
  Serial.println("Starting water pump...");
  digitalWrite(sa_water_pump_pin, HIGH); // Turn on the pump
} 


void stop_water_pump() {
  Serial.println("Stopping water pump...");
  digitalWrite(sa_water_pump_pin, LOW); // Turn off the pump
}


int water_pump_control(float water_level, bool& water_pumping_started) {
  if (water_level >= sa_water_level_start_threshold) {
    Serial.println("Water detected. Pumping out the water.");
    start_water_pump(); // Start the water pump
    water_pumping_started = true;
  } else if (water_level <= sa_water_level_stop_threshold) {
    Serial.println("Water level returned to safe level. Turning off the pump.");
    stop_water_pump(); // Stop the water pump
    water_pumping_started = false;
  }
  
  if(water_pumping_started) {
    Serial.println("######### Water pumping is in progress.");
  } else {
    Serial.println("######### Water pumping is stopped.");
  }

  return 0;
}
#endif