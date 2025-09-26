#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>

// Motor pins
#define MOTOR_LEFT_IN1  25
#define MOTOR_LEFT_IN2  26
#define MOTOR_RIGHT_IN1 27
#define MOTOR_RIGHT_IN2 14

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// BLE Service and Characteristic UUIDs
#define SERVICE_UUID        "12345678-1234-1234-1234-1234567890ab"
#define CHARACTERISTIC_UUID "abcdefab-1234-1234-1234-abcdefabcdef"

// Command variable
char command = 'S';
bool spinningMode = false; // false = car mode, true = spinning mode

// BLE callback
class MyCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pCharacteristic) {
    String value = pCharacteristic->getValue();
    if (value.length() > 0) {
      command = value.charAt(0);
    }
  }
};

void setup() {
  // Motor pins
  pinMode(MOTOR_LEFT_IN1, OUTPUT);
  pinMode(MOTOR_LEFT_IN2, OUTPUT);
  pinMode(MOTOR_RIGHT_IN1, OUTPUT);
  pinMode(MOTOR_RIGHT_IN2, OUTPUT);

  // LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Waiting BLE");

  // Initialize BLE
  BLEDevice::init("ESP32_Robot");
  BLEServer *pServer = BLEDevice::createServer();
  BLEService *pService = pServer->createService(SERVICE_UUID);

  BLECharacteristic *pCharacteristic = pService->createCharacteristic(
                                         CHARACTERISTIC_UUID,
                                         BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_READ
                                       );

  pCharacteristic->setCallbacks(new MyCallbacks());
  pService->start();
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->start();
}

void loop() {
  switch (command) {
    case 'F':
      forward();
      lcdDisplay("Forward");
      break;
    case 'B':
      backward();
      lcdDisplay("Backward");
      break;
    case 'L':
      if(spinningMode) leftSpin();
      else turnLeft();
      lcdDisplay(spinningMode ? "Spin Left" : "Turn Left");
      break;
    case 'R':
      if(spinningMode) rightSpin();
      else turnRight();
      lcdDisplay(spinningMode ? "Spin Right" : "Turn Right");
      break;
    case 'S':
      stopMotors();
      lcdDisplay("Stopped");
      break;
    case 'P': // Toggle spinning mode
      spinningMode = !spinningMode;
      lcdDisplay(spinningMode ? "Spinning Mode" : "Car Mode");
      stopMotors();
      break;
    default:
      break;
  }
}

// Forward/backward
void forward() {
  digitalWrite(MOTOR_LEFT_IN1, HIGH);
  digitalWrite(MOTOR_LEFT_IN2, LOW);
  digitalWrite(MOTOR_RIGHT_IN1, HIGH);
  digitalWrite(MOTOR_RIGHT_IN2, LOW);
}

void backward() {
  digitalWrite(MOTOR_LEFT_IN1, LOW);
  digitalWrite(MOTOR_LEFT_IN2, HIGH);
  digitalWrite(MOTOR_RIGHT_IN1, LOW);
  digitalWrite(MOTOR_RIGHT_IN2, HIGH);
}

void stopMotors() {
  digitalWrite(MOTOR_LEFT_IN1, LOW);
  digitalWrite(MOTOR_LEFT_IN2, LOW);
  digitalWrite(MOTOR_RIGHT_IN1, LOW);
  digitalWrite(MOTOR_RIGHT_IN2, LOW);
}

// Car-style turning
void turnLeft() {
  digitalWrite(MOTOR_LEFT_IN1, HIGH);
  digitalWrite(MOTOR_LEFT_IN2, LOW);
  digitalWrite(MOTOR_RIGHT_IN1, HIGH);
  digitalWrite(MOTOR_RIGHT_IN2, LOW);
}

void turnRight() {
  digitalWrite(MOTOR_LEFT_IN1, HIGH);
  digitalWrite(MOTOR_LEFT_IN2, LOW);
  digitalWrite(MOTOR_RIGHT_IN1, HIGH);
  digitalWrite(MOTOR_RIGHT_IN2, LOW);
}

// Spin-style turning
void leftSpin() {
  digitalWrite(MOTOR_LEFT_IN1, LOW);
  digitalWrite(MOTOR_LEFT_IN2, HIGH);
  digitalWrite(MOTOR_RIGHT_IN1, HIGH);
  digitalWrite(MOTOR_RIGHT_IN2, LOW);
}

void rightSpin() {
  digitalWrite(MOTOR_LEFT_IN1, HIGH);
  digitalWrite(MOTOR_LEFT_IN2, LOW);
  digitalWrite(MOTOR_RIGHT_IN1, LOW);
  digitalWrite(MOTOR_RIGHT_IN2, HIGH);
}

// LCD helper
void lcdDisplay(String direction) {
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Direction:");
  lcd.setCursor(0,1);
  lcd.print(direction);
}
