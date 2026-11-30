#include "mic_setup.h"


void mic_setup(i2s_port_t port, int pin_sck, int pin_ws, int pin_sd){
    //configuration settings for I2S communicaiton
    i2s_config_t config = {};
    config.mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX); // sets the ESP32 as the master, makes clock and rx which means we recieve data
    config.sample_rate = 48000;
    config.bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT;
    config.channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT;   // uses the left and right format, right will be empty
    config.communication_format = I2S_COMM_FORMAT_STAND_I2S;    // standard communication format, standard timing
    config.intr_alloc_flags = ESP_INTR_FLAG_LEVEL1;    
    config.dma_buf_count = 4;       // no of buffers that get filled in the background
    config.dma_buf_len = 64;        // size of each buffer, frames that are held in each buffer
    config.use_apll = false;         // false to if we want to use apll(some special clock thing)

    //setting the pin numbers for I2S communication
    i2s_pin_config_t pins = {};
    //below 2 pins are not changed 
    pins.mck_io_num = I2S_PIN_NO_CHANGE;
    pins.data_out_num = I2S_PIN_NO_CHANGE;
    //SCK, WS, SD pin allocation
    pins.bck_io_num = pin_sck;
    pins.ws_io_num = pin_ws;
    pins.data_in_num = pin_sd;

    esp_err_t result_1 = i2s_driver_install(port, &config, 0, NULL);
    if (result_1 == ESP_OK){
        esp_err_t result_2 = i2s_set_pin(port, &pins);
        if (result_2 == ESP_OK){
        Serial.println("Mic setup successful");
        }
        else{
            Serial.println(esp_err_to_name(result_2));
        }
    }
    else{
        Serial.println(esp_err_to_name(result_1));
    }
}