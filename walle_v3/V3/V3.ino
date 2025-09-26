#include <WiFi.h>
#include <HTTPClient.h>
#include <driver/i2s.h>

// WiFi credentials
const char* ssid     = "San3a Tech Network";
const char* password = "WeLoveSan3aNetwork";

// Server endpoint (your PC running Whisper listener)
const char* serverUrl = "http://192.168.1.100:5000/upload";  

// I2S config
static const i2s_config_t i2s_config = {
  .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
  .sample_rate = 16000,
  .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
  .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
  .communication_format = I2S_COMM_FORMAT_I2S_MSB,
  .intr_alloc_flags = 0,
  .dma_buf_count = 8,
  .dma_buf_len = 64,
  .use_apll = false
};

static const i2s_pin_config_t pin_config = {
  .bck_io_num   = 14,
  .ws_io_num    = 15,
  .data_out_num = I2S_PIN_NO_CHANGE,
  .data_in_num  = 32
};

#define RECORD_TIME 1   // seconds
#define SAMPLE_RATE 16000
#define BUFFER_SIZE (SAMPLE_RATE * RECORD_TIME)

int16_t audioBuffer[BUFFER_SIZE];

void setup() {
  Serial.begin(115200);
  
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" Connected!");
  
  i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &pin_config);
  i2s_zero_dma_buffer(I2S_NUM_0);
}

void loop() {
  recordAndSend();
  delay(200); // small gap
}

void recordAndSend() {
  size_t bytesRead;
  Serial.println("Recording 1 second...");
  i2s_read(I2S_NUM_0, (char*)audioBuffer, BUFFER_SIZE * sizeof(int16_t), &bytesRead, portMAX_DELAY);

  // Prepare WAV header
  uint8_t wavHeader[44];
  createWavHeader(wavHeader, BUFFER_SIZE, SAMPLE_RATE);

  // Send file to server
  HTTPClient http;
  http.begin(serverUrl);
  http.addHeader("Content-Type", "audio/wav");

  WiFiClient *stream = http.getStreamPtr();
  http.collectHeaders(nullptr, 0); // skip headers

  // First send header
  stream->write(wavHeader, 44);
  // Then audio data
  stream->write((uint8_t*)audioBuffer, BUFFER_SIZE * sizeof(int16_t));

  int httpResponseCode = http.POST("");
  if (httpResponseCode > 0) {
    Serial.println("Uploaded audio successfully!");
  } else {
    Serial.printf("Upload failed, code: %d\n", httpResponseCode);
  }

  http.end();
}

void createWavHeader(uint8_t* header, uint32_t dataSize, uint32_t sampleRate) {
  uint32_t fileSize = dataSize * sizeof(int16_t) + 36;
  memcpy(header, "RIFF", 4);
  *(uint32_t*)(header + 4) = fileSize;
  memcpy(header + 8, "WAVEfmt ", 8);
  *(uint32_t*)(header + 16) = 16;
  *(uint16_t*)(header + 20) = 1;
  *(uint16_t*)(header + 22) = 1;
  *(uint32_t*)(header + 24) = sampleRate;
  *(uint32_t*)(header + 28) = sampleRate * 2;
  *(uint16_t*)(header + 32) = 2;
  *(uint16_t*)(header + 34) = 16;
  memcpy(header + 36, "data", 4);
  *(uint32_t*)(header + 40) = dataSize * 2;
}
