#ifndef __APP_UTILS_H__
#define __APP_UTILS_H__

#include "app_config.h"
#include "app_global.h"

#include <Arduino.h>


void boot_blink_led(int led_pin, bool inverted_led_logic, String console_msg = "");
void heart_bit(int led_pin, unsigned long blink_delay_ms, String console_msg = "");
void blink_mqtt_status(int led_pin, unsigned long blink_delay_ms, String console_msg = "");
void blink_wifi_status(int led_pin, unsigned long blink_delay_ms, String console_msg = "");
String get_app_status();

#endif // __APP_UTILS_H__
