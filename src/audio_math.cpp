#include "audio_math.h"

//function to find the RMS of the samples 
double find_rms(const int32_t* samples, int count, int mic_slot){
    double sum = 0;
    for (int i = 0; i < count; i++){
        double s = samples[2 * i + mic_slot] >> 8;
        sum = s*s;
    }
    double rms = sqrt(sum/count);
    return rms;
}

//function to find the dbfs of the samples
double find_dbfs(double rms){
    double dbfs = 20 * log10(rms / 8388608);
    return dbfs;
}

