#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <driver/i2s.h>

// ----------------------
// WIFI SETTINGS
// ----------------------
const char* ssid     = "San3a Tech Network";
const char* password = "WeLoveSan3aNetwork";

WebServer server(80);  // HTTP server on port 80

// ----------------------
// MOTOR PINS (using L298N or similar H-bridge)
// ----------------------
#define M1_IN1 26
#define M1_IN2 27
#define M2_IN1 25
#define M2_IN2 33

// ----------------------
// I2S pins
// ----------------------
static const i2s_pin_config_t pin_config = {
    .bck_io_num   = 14,
    .ws_io_num    = 15,
    .data_out_num = I2S_PIN_NO_CHANGE,
    .data_in_num  = 32
};

// ----------------------
// I2S config
// ----------------------
static const i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
    .sample_rate = 16000,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = I2S_COMM_FORMAT_I2S_MSB,
    .intr_alloc_flags = 0,
    .dma_buf_count = 8,
    .dma_buf_len = 64,
    .use_apll = false,
    .tx_desc_auto_clear = false,
    .fixed_mclk = 0
};

// ----------------------
// Audio buffer (2s at 16kHz)
// ----------------------
#define SAMPLE_RATE 16000
#define RECORD_SECONDS 2
#define MAX_SAMPLES (int)(SAMPLE_RATE * RECORD_SECONDS)

int16_t audioBuffer[MAX_SAMPLES];
uint32_t samplesRecorded = 0;

// ----------------------
// Motor Control Functions
// ----------------------
void motor1Forward() {
  digitalWrite(M1_IN1, HIGH);
  digitalWrite(M1_IN2, LOW);
}
void motor1Backward() {
  digitalWrite(M1_IN1, LOW);
  digitalWrite(M1_IN2, HIGH);
}
void motor1Stop() {
  digitalWrite(M1_IN1, LOW);
  digitalWrite(M1_IN2, LOW);
}

void motor2Forward() {
  digitalWrite(M2_IN1, HIGH);
  digitalWrite(M2_IN2, LOW);
}
void motor2Backward() {
  digitalWrite(M2_IN1, LOW);
  digitalWrite(M2_IN2, HIGH);
}
void motor2Stop() {
  digitalWrite(M2_IN1, LOW);
  digitalWrite(M2_IN2, LOW);
}

// ----------------------
// Handle command from Python
// ----------------------
void handleCommand() {
  if (server.hasArg("cmd")) {
    String cmd = server.arg("cmd");
    Serial.print("Command received from Python: ");
    Serial.println(cmd);

    int c = cmd.toInt();

    switch (c) {
      case 1: // move forward
        motor1Forward();
        motor2Forward();
        break;

      case -1: // move backward
        motor1Backward();
        motor2Backward();
        break;

      case 2: // rotate body (M1 forward, M2 stop)
        motor1Forward();
        motor2Stop();
        delay(500); // rotate a bit
        motor1Stop();
        motor2Stop();
        break;

      case -2: // rotate body other way (M1 forward, M2 forward)
        motor1Forward();
        motor2Forward();
        delay(500); // rotate a bit
        motor1Stop();
        motor2Stop();
        break;

      case 3: // turn in place (M1 forward, M2 backward)
        motor1Forward();
        motor2Backward();
        break;

      case 4: // stop
        motor1Stop();
        motor2Stop();
        break;

      default:
        motor1Stop();
        motor2Stop();
        break;
    }

    // Send back a confirmation
    server.send(200, "text/plain", "OK: " + cmd);
  } else {
    server.send(400, "text/plain", "Missing cmd parameter");
  }
}

// ----------------------
// WAV header generator
// ----------------------
void createWavHeader(uint8_t* header, uint32_t dataSize, uint32_t sampleRate = 16000, uint16_t bitsPerSample = 16, uint16_t numChannels = 1) {
  auto writeLE32 = [&](uint8_t* dest, uint32_t value) {
    dest[0] = value & 0xFF;
    dest[1] = (value >> 8) & 0xFF;
    dest[2] = (value >> 16) & 0xFF;
    dest[3] = (value >> 24) & 0xFF;
  };
  auto writeLE16 = [&](uint8_t* dest, uint16_t value) {
    dest[0] = value & 0xFF;
    dest[1] = (value >> 8) & 0xFF;
  };

  memcpy(header, "RIFF", 4);
  writeLE32(header + 4, 36 + dataSize);
  memcpy(header + 8, "WAVE", 4);
  memcpy(header + 12, "fmt ", 4);
  writeLE32(header + 16, 16);
  writeLE16(header + 20, 1);
  writeLE16(header + 22, numChannels);
  writeLE32(header + 24, sampleRate);
  writeLE32(header + 28, sampleRate * numChannels * (bitsPerSample / 8));
  writeLE16(header + 32, numChannels * (bitsPerSample / 8));
  writeLE16(header + 34, bitsPerSample);
  memcpy(header + 36, "data", 4);
  writeLE32(header + 40, dataSize);
}

// ----------------------
// Record audio into memory
// ----------------------
void recordAudio() {
  samplesRecorded = 0;
  const size_t blockSize = 512;
  uint32_t i2sBuffer[blockSize];

  while(samplesRecorded < MAX_SAMPLES){
    size_t bytesRead = 0;
    i2s_read(I2S_NUM_0, (void*)i2sBuffer, blockSize * sizeof(uint32_t), &bytesRead, portMAX_DELAY);
    size_t samplesRead = bytesRead / sizeof(uint32_t);
    for(size_t i=0; i<samplesRead && samplesRecorded < MAX_SAMPLES; i++){
      audioBuffer[samplesRecorded++] = ((int32_t)i2sBuffer[i]) >> 14; // scale 32-bit to 16-bit
    }
  }
}

// ----------------------
// Web Handlers
// ----------------------
void handleRoot() {
  String html = "<!DOCTYPE html><html><body>"
                "<h2>ESP32 Audio Recorder</h2>"
                "<p>Click the button to record 2s audio and download it.</p>"
                "<button onclick=\"window.location.href='/record'\">Record & Download</button>"
                "</body></html>";
  server.send(200, "text/html", html);
}

void handleRecord() {
  Serial.println("Recording request received...");
  
  // 1️⃣ Record audio into memory
  recordAudio();

  // 2️⃣ Send audio as WAV with fixed filename
  String filename = "recorded_2.wav";  // always the same name
  WiFiClient client = server.client();

  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: audio/wav");
  client.println("Content-Disposition: attachment; filename=\"" + filename + "\"");
  client.print("Content-Length: ");
  client.println(44 + samplesRecorded * sizeof(int16_t));
  client.println("Connection: close");
  client.println();

  uint8_t wavHeader[44];
  createWavHeader(wavHeader, samplesRecorded * sizeof(int16_t));
  client.write(wavHeader, 44);

  client.write((uint8_t*)audioBuffer, samplesRecorded * sizeof(int16_t));

  client.stop();
  Serial.println("Recording sent to browser as " + filename);
}

// ----------------------
// Setup & Loop
// ----------------------
void setup() {
  Serial.begin(115200);

  // Motor pins setup
  pinMode(M1_IN1, OUTPUT);
  pinMode(M1_IN2, OUTPUT);
  pinMode(M2_IN1, OUTPUT);
  pinMode(M2_IN2, OUTPUT);
  motor1Stop();
  motor2Stop();

  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected, IP:");
  Serial.println(WiFi.localIP());

  // Initialize I2S
  i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &pin_config);

  // Web routes
  server.on("/", HTTP_GET, handleRoot);
  server.on("/record", HTTP_GET, handleRecord);
  server.on("/command", HTTP_GET, handleCommand);

  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}
