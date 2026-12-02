#include <Arduino.h>
#include <driver/i2s.h>

#include "mic_setup.h"
#include "audio_math.h"
#include "clap_detector.h"

//the number of frames in each channel
const int block_frames = 256;
//the mic slot that we are using (left = 0)
const int mic_slot = 0;   
//the buffer for mic 1 and mic 2
int32_t buffer_0[block_frames * 2];
// the buffer for mic 3 and mic 4
int32_t buffer_1[block_frames * 2];
// var to store the number of bytes read for mic 1 and mic 2
size_t bytes_read_0;
// var to store the nunber of bytes read for mic 3 and mic 
size_t bytes_read_1;
// var to count the blocks read
int blocks = 0;

void setup(){
  Serial.begin(921600);
  delay(500);
  //setting up mic from port 0
  mic_setup(I2S_NUM_0, 26, 25, 32);
  //setting up mic from port 1 
  mic_setup(I2S_NUM_1, 18, 19, 33);
} 

void loop(){
  //reading one from from the mic and storing it into the buffer
  i2s_read(I2S_NUM_0, buffer_0, sizeof(buffer_0), &bytes_read_0, portMAX_DELAY);
  i2s_read(I2S_NUM_1, buffer_1, sizeof(buffer_1), &bytes_read_1, portMAX_DELAY);
  
  // finding frames for each of the buffers
  int frames_0 = bytes_read_0 / 8;
  int frames_1 = bytes_read_1 / 8;

  // finding dbfs for each individual mics
  double mic_1 = find_dbfs(find_rms(buffer_0, frames_0, 0));
  double mic_2 = find_dbfs(find_rms(buffer_0, frames_0, 1));
  double mic_3 = find_dbfs(find_rms(buffer_1, frames_1, 0));
  double mic_4 = find_dbfs(find_rms(buffer_1, frames_1, 1));

  //finding the mic with the ludest recorded sound
  double loudest_sound = max(max(mic_1, mic_2), max(mic_3, mic_4));

  if (detect_clap(loudest_sound)){
      Serial.print("DETECTION :");
      Serial.print("CLAP FOUND WITH THE FOLLOWING MIC SOUNDS");
      Serial.print("Mic 1 : ");
      Serial.print(mic_1);
      Serial.print("Mic 2 : ");
      Serial.print(mic_2);
      Serial.print("Mic 3 : ");
      Serial.print(mic_3);
      Serial.print("Mic 4 : ");
      Serial.println(mic_4);
  }
}