#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "driver/i2s.h"

// ==== LCD ====
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ==== I2S Mic Pins ====
#define I2S_WS   33
#define I2S_SD   32
#define I2S_SCK  35

// ==== I2S Config ====
i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
    .sample_rate = 16000,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_RIGHT,
    .communication_format = I2S_COMM_FORMAT_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 8,
    .dma_buf_len = 64,
    .use_apll = false
};

i2s_pin_config_t pin_config = {
    .bck_io_num = I2S_SCK,
    .ws_io_num = I2S_WS,
    .data_out_num = I2S_PIN_NO_CHANGE,
    .data_in_num = I2S_SD
};

// ==== Audio Buffer ====
#define AUDIO_BUFFER_SIZE 1024
int16_t audioBuffer[AUDIO_BUFFER_SIZE];

// ==== Commands & Thresholds ====
// Adjust thresholds after checking Serial Monitor
const char* commands[] = {"Right","Left","Forward","Backward","Stop","Spin"};
float commandThresholds[] = {3000, 3000, 2500, 2500, 2000, 2800}; 

// ==== Setup ====
void setup() {
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Ready...");

  // I2S driver
  i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &pin_config);
}

// ==== Loop ====
void loop() {
  size_t bytesRead = 0;
  i2s_read(I2S_NUM_0, (char*)audioBuffer, sizeof(audioBuffer), &bytesRead, portMAX_DELAY);

  // Compute RMS energy
  long sum = 0;
  for(int i=0; i<AUDIO_BUFFER_SIZE; i++){
    sum += (long)audioBuffer[i] * (long)audioBuffer[i];
  }
  float rms = sqrt(sum / (float)AUDIO_BUFFER_SIZE);

  // Print RMS value for debugging
  Serial.print("RMS: ");
  Serial.println(rms);

  // Detect command by threshold
  const char* detected = "";
  for(int i=0; i<6; i++){
    if(rms > commandThresholds[i]){
      detected = commands[i];
      break; // pick first match
    }
  }

  // Display detected command
  if(detected[0] != '\0'){
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Command:");
    lcd.setCursor(0,1);
    lcd.print(detected);
    Serial.print("Detected: ");
    Serial.println(detected);
    delay(1000); // debounce
  }

  delay(50);
}
