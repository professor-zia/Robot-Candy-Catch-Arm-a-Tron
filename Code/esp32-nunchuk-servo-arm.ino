// arduino ide code for esp32 four servo control using wii nunchuk i2c
// chatGPT - 2026-0214

#include <Wire.h>
#include <ESP32Servo.h>

#define SDA_PIN 21
#define SCL_PIN 22
#define NUNCHUK_ADDRESS 0x52

// Servo pins
#define BASE_PIN 16
#define SHOULDER_PIN 17
#define ELBOW_PIN 18
#define GRIPPER_PIN 19

Servo baseServo, shoulderServo, elbowServo, gripperServo;

uint8_t data[6];

// Current servo angles
float baseAngle = 90;
float shoulderAngle = 90;
float elbowAngle = 90;
float gripperAngle = 90;

// Target angles
float baseTarget = 90;
float shoulderTarget = 90;

// Adjustable parameters
float smoothing = 0.15;      // 0.05 - 0.3 (lower = smoother)
float maxStep = 2.5;         // max degrees per loop
int deadzone = 10;

unsigned long lastButtonTime = 0;
int buttonDelay = 150;

void nunchukInit() {
  Wire.beginTransmission(NUNCHUK_ADDRESS);
  Wire.write(0xF0);
  Wire.write(0x55);
  Wire.endTransmission();
  delay(1);

  Wire.beginTransmission(NUNCHUK_ADDRESS);
  Wire.write(0xFB);
  Wire.write(0x00);
  Wire.endTransmission();
  delay(1);
}

void readNunchuk() {
  Wire.beginTransmission(NUNCHUK_ADDRESS);
  Wire.write(0x00);
  Wire.endTransmission();
  delay(1);

  Wire.requestFrom(NUNCHUK_ADDRESS, 6);
  for (int i = 0; i < 6 && Wire.available(); i++) {
    data[i] = Wire.read();
  }
}

float smoothMove(float current, float target) {
  float diff = target - current;

  if (abs(diff) > maxStep) {
    diff = (diff > 0) ? maxStep : -maxStep;
  }

  return current + diff * smoothing;
}

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);

  nunchukInit();

  baseServo.attach(BASE_PIN);
  shoulderServo.attach(SHOULDER_PIN);
  elbowServo.attach(ELBOW_PIN);
  gripperServo.attach(GRIPPER_PIN);
}

void loop() {

  readNunchuk();

  int joyX = data[0];
  int joyY = data[1];

  bool buttonZ = !(data[5] & 0x01);
  bool buttonC = !(data[5] & 0x02);

  // Center joystick around 128
  int centeredX = joyX - 128;
  int centeredY = joyY - 128;

  // Deadzone
  if (abs(centeredX) > deadzone)
    baseTarget += centeredX * 0.02;

  if (abs(centeredY) > deadzone)
    shoulderTarget += centeredY * 0.02;

  baseTarget = constrain(baseTarget, 0, 180);
  shoulderTarget = constrain(shoulderTarget, 15, 165);

  // Button incremental control (non-blocking)
  if (millis() - lastButtonTime > buttonDelay) {
    if (buttonC) {
      elbowAngle += 5;
      lastButtonTime = millis();
    }
    if (buttonZ) {
      gripperAngle += 5;
      lastButtonTime = millis();
    }
  }

  elbowAngle = constrain(elbowAngle, 0, 180);
  gripperAngle = constrain(gripperAngle, 10, 170);

  // Smooth motion
  baseAngle = smoothMove(baseAngle, baseTarget);
  shoulderAngle = smoothMove(shoulderAngle, shoulderTarget);

  baseServo.write(baseAngle);
  shoulderServo.write(shoulderAngle);
  elbowServo.write(elbowAngle);
  gripperServo.write(gripperAngle);

  delay(20);
}
