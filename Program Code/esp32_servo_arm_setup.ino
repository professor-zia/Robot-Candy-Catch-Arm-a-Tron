#include <ESP32Servo.h>

Servo baseServo;
Servo shoulderServo;
Servo elbowServo;
Servo gripperServo;

// Current angles
int baseAngle = 90;
int shoulderAngle = 90;
int elbowAngle = 90;
int gripperAngle = 90; 


void setup() {
  Serial.begin(115200);

  baseServo.attach(16);
  shoulderServo.attach(17);
  elbowServo.attach(18);
  gripperServo.attach(19);

  // move only one servo at a time to avoid
  // excessive power supply current draw
  baseServo.write(baseAngle);
  delay(1000);
  shoulderServo.write(shoulderAngle);
  delay(1000);
  elbowServo.write(elbowAngle);
  delay(1000);
  gripperServo.write(gripperAngle);
  delay(1000);
  gripperServo.write(0);
  // install gripper in closed position (0 degrees)
}

void loop() {
}
