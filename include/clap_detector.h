#include <Arduino.h>

// function used to detect the clap based on the loudest dbfs recorded on the 4 mics 
bool detect_clap(double level_dbfs);

// function used to get the floor db (the quiet room sound level)
double get_floor();
