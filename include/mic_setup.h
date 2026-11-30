#include <driver/i2s.h>
#include <Arduino.h>

// the constant pin assignments 
const int SCK_PIN = 26;
const int WS_PIN = 25;
const int SD_PIN = 32;

//this function is used to setup the configuration and communicaiton settings for the mic 
void mic_setup(i2s_port_t port, int pin_sck, int pin_ws, int pin_sd);