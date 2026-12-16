#include <ESP32Servo.h>

Servo baseServo;
Servo shoulderServo;
Servo elbowServo;
Servo gripperServo;

// Current angles
int baseAngle = 90;
int shoulderAngle = 90;
int elbowAngle = 90;
int gripperAngle = 30;

void setup() {
  Serial.begin(115200);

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

}
