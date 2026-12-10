#include <Wire.h>
#include <ESP32Servo.h>

#define NUNCHUK_ADDRESS 0x52

Servo baseServo;
Servo shoulderServo;
Servo elbowServo;
Servo gripperServo;

uint8_t dataBuf[6];

int joyX, joyY;
bool buttonC, buttonZ;

// Current angles
int baseAngle = 90;
int shoulderAngle = 90;
int elbowAngle = 90;
int gripperAngle = 30;

int speedStep = 2;     // movement speed
int deadZone = 10;

void nunchuk_init() {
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
  for (int i = 0; i < 6; i++) {
    dataBuf[i] = Wire.read();
  }

  joyX = dataBuf[0];
  joyY = dataBuf[1];

  buttonZ = !(dataBuf[5] & 0x01);
  buttonC = !(dataBuf[5] & 0x02);
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  nunchuk_init();

  baseServo.attach(16);
  shoulderServo.attach(17);
  elbowServo.attach(18);
  gripperServo.attach(19);

  baseServo.write(baseAngle);
  shoulderServo.write(shoulderAngle);
  elbowServo.write(elbowAngle);
  gripperServo.write(gripperAngle);
}

void loop() {

  readNunchuk();

  // --- Base Control (Joystick X) ---
  if (abs(joyX - 128) > deadZone) {
    if (joyX > 128) baseAngle += speedStep;
    else baseAngle -= speedStep;
  }

  // --- Shoulder Control (Joystick Y) ---
  if (abs(joyY - 128) > deadZone) {
    if (joyY > 128) shoulderAngle += speedStep;
    else shoulderAngle -= speedStep;
  }

  // --- Elbow Control (Button C hold) ---
  if (buttonC) {
    elbowAngle += speedStep;
  }

  // --- Gripper Control (Button Z toggle) ---
  if (buttonZ) {
    gripperAngle += speedStep;
  } else {
    gripperAngle -= speedStep;
  }

  // Limit angles
  baseAngle = constrain(baseAngle, 0, 180);
  shoulderAngle = constrain(shoulderAngle, 15, 165);
  elbowAngle = constrain(elbowAngle, 10, 170);
  gripperAngle = constrain(gripperAngle, 10, 80);

  // Write to servos
  baseServo.write(baseAngle);
  shoulderServo.write(shoulderAngle);
  elbowServo.write(elbowAngle);
  gripperServo.write(gripperAngle);

  delay(20);
}
