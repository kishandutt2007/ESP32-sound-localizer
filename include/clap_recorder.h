#include <Arduino.h>

//number of samples saved for each mic 
const int capture_frames = 1024;

// function used to store the previous blcok for each mic 
void save_previous_block(const int32_t* buffer_0, const int32_t* buffer_1);

//function used when the clap is detected and we have to record the blocks of the clap
void record_clap(const int32_t* buffer_0, const int32_t* buffer_1);

// get the recorded blcoks for one particular mic whcih is taken as an input
const int32_t* get_recording(int mic);