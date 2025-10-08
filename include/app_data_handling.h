#ifndef __APP_DATA_HANDLING_H__
#define __APP_DATA_HANDLING_H__

#include "app_config.h"

#ifndef APP_DATA_SENSOR_READING_PERIOD
  #define  APP_DATA_SENSOR_READING_PERIOD 3000
#endif

void app_data_handling();
void process_sensor_data();
void process_actuator_data();

#endif //__APP_DATA_HANDLING_H__