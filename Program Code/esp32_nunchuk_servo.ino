#include <Wire.h>
#include <ESP32Servo.h>

#define NUNCHUK_ADDR 0x52
#define SERVO_PIN 16

Servo myServo;

// Nunchuk data
uint8_t nunchukData[6];
int joyX, joyY;

void setup() {
  Serial.begin(115200);

  // I2C init
  Wire.begin(21, 22);  // SDA, SCL for ESP32

  // Initialize Nunchuk
  Wire.beginTransmission(NUNCHUK_ADDR);
  Wire.write(0xF0);
  Wire.write(0x55);
  Wire.endTransmission();
  delay(10);

  Wire.beginTransmission(NUNCHUK_ADDR);
  Wire.write(0xFB);
  Wire.write(0x00);
  Wire.endTransmission();
  delay(10);

  // Servo setup
  myServo.setPeriodHertz(50); // standard servo frequency
  myServo.attach(SERVO_PIN, 500, 2400); // min/max pulse width

  Serial.println("ESP32 Wii Nunchuk Servo Control Ready");
}

void loop() {
  if (readNunchuk()) {
    joyX = nunchukData[0];  // 0–255
    joyY = nunchukData[1];

    // Map joystick X to servo angle
    int servoAngle = map(joyX, 0, 255, 0, 180);
    servoAngle = constrain(servoAngle, 0, 180);

    myServo.write(servoAngle);

    Serial.print("JoyX: ");
    Serial.print(joyX);
    Serial.print("  Servo: ");
    Serial.println(servoAngle);
  }

  delay(20);
}

// Read 6 bytes from Nunchuk
bool readNunchuk() {
  Wire.beginTransmission(NUNCHUK_ADDR);
  Wire.write(0x00);
  if (Wire.endTransmission() != 0) return false;

  delay(3);

  Wire.requestFrom(NUNCHUK_ADDR, 6);
  if (Wire.available() < 6) return false;

  for (int i = 0; i < 6; i++) {
    nunchukData[i] = Wire.read();
  }
  return true;
}
