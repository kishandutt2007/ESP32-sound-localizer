#include <Arduino.h>
#include <driver/i2s.h>

#include "config.h"
#include "clap_recorder.h"

// the saved previous frames from channel 0 and channel 1
static int32_t prev_0[block_frames * 2];
static int32_t prev_1[block_frames * 2];
// extra blocks that need to be saved for channel 0 and channel 1
static int32_t extra_0[block_frames * 2];
static int32_t extra_1[block_frames * 2];
// the main recording itself
static int32_t capture[4][capture_frames];

// taking the blocks of data from each channel and each mic and adding them to  apture
void add_blocks(const int32_t* raw_0, const int32_t* raw_1, int start){
    for (int i = 0; i < block_frames; i++){
        capture[0][start + i] = raw_0[2 * i] >> 8;
        capture[1][start + i] = raw_0[2 * i + 1] >> 8;
        capture[2][start + i] = raw_1[2 * i] >> 8;
        capture[3][start + i] = raw_1[2 * i + 1] >> 8;
    }
}

// function used to save the previous blocks from each of the 2 channels into prev
void save_previous_block(const int32_t* buffer_0, const int32_t* buffer_1){
    //storing sizeof(prev_i) number of frames from buffer_i into prev_i
    memcpy(prev_0, buffer_0, sizeof(prev_0));
    memcpy(prev_1, buffer_1, sizeof(prev_1));
}


