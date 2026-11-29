#include <Arduino.h>
#include <driver/i2s.h>

#include "mic_setup.h"
#include "audio_math.h"
//the number of frames in each channel
const int block_frames = 256;
//the mic slot that we are using (left = 0)
const int mic_slot = 0;   
//the buffer for the left and right lane
int32_t buffer[block_frames * 2];
// var to store the number of bytes read
size_t bytes_read;
// var to count the blocks read
int blocks = 0;

void setup(){
  Serial.begin(921600);
  delay(500);
  mic_setup();
} 

void loop(){
  //reading one from from the mic and storing it into the buffer
  i2s_read(I2S_NUM_0, buffer, sizeof(buffer), &bytes_read, portMAX_DELAY);
  
  int frames = bytes_read / 8;
  
  double dbfs_left = find_dbfs(find_rms(buffer, frames, 0));
  double dbfs_right = find_dbfs(find_rms(buffer, frames, 1));

  Serial.print("Mic 1 :");
  Serial.print(dbfs_left);
  Serial.print(", Mic 2 : ");
  Serial.println(dbfs_right);
  delay(100);


}