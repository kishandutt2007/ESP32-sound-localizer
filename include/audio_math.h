#include <Arduino.h>

//function to find the rms of the samples 
double find_rms(const int32_t* samples, int count, int mic_slot);

//function to find the dbfs of the samples 
double find_dbfs(double rms);