#include <Arduino.h>

#include "clap_detector.h"

// the base sound level in the room
double noise_floor = -60;
// the sound level for a clap
double trigger_db = 15;
// the time since the last clap
unsigned long last_clap_ms = 0;
// time between which we ignore the clap as it could be the ringing from teh last clap
static unsigned long holdoff_ms = 300;

//function used to detect the clap, adjust the background noise and to find the time since the last clap
bool detect_clap(double level_dbfs){
    // checking whether the current level is 15 db greater than the floor level
    bool loud = level_dbfs > (noise_floor + trigger_db);

    if (!loud){
        //updating the background level
        noise_floor = 0.9 * noise_floor + 0.1 * level_dbfs;
        return false;
    }

    if (millis() - last_clap_ms < holdoff_ms){
        return false;
    }

    last_clap_ms = millis();
    return true;
}

//function used to return the floor noise level db
double get_floor(){
    return noise_floor;
}

