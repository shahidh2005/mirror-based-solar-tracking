#include <ESP32Servo.h>   // ✅ use this instead of Servo.h

// LDR pins (analog)
#define LDR_TL 34
#define LDR_TR 35
#define LDR_BL 32
#define LDR_BR 33

// Servo pins (PWM-capable)
#define SERVO_H 14
#define SERVO_V 27

// Create servo objects
Servo servoH;
Servo servoV;

int posH = 90;   // starting position
int posV = 90;

int threshold = 50;  // sensitivity threshold

void setup() {
  Serial.begin(115200);

  // Allow PWM for servos
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  servoH.setPeriodHertz(50); // standard 50Hz servo
  servoV.setPeriodHertz(50);

  servoH.attach(SERVO_H, 500, 2400);  // attach(pin, minPulse, maxPulse)
  servoV.attach(SERVO_V, 500, 2400);

  servoH.write(posH);
  servoV.write(posV);
  delay(1000);
}

void loop() {
  int tl = analogRead(LDR_TL);
  int tr = analogRead(LDR_TR);
  int bl = analogRead(LDR_BL);
  int br = analogRead(LDR_BR);

  int avgTop = (tl + tr) / 2;
  int avgBottom = (bl + br) / 2;
  int avgLeft = (tl + bl) / 2;
  int avgRight = (tr + br) / 2;

  int diffV = avgTop - avgBottom;
  int diffH = avgLeft - avgRight;

  if (abs(diffH) > threshold) {
    if (diffH > 0 && posH < 180) posH++;
    else if (diffH < 0 && posH > 0) posH--;
  }

  if (abs(diffV) > threshold) {
    if (diffV > 0 && posV < 180) posV++;
    else if (diffV < 0 && posV > 0) posV--;
  }

  servoH.write(posH);
  servoV.write(posV);

  Serial.print("LDRs TL="); Serial.print(tl);
  Serial.print(" TR="); Serial.print(tr);
  Serial.print(" BL="); Serial.print(bl);
  Serial.print(" BR="); Serial.print(br);
  Serial.print(" | H="); Serial.print(posH);
  Serial.print(" V="); Serial.println(posV);

  delay(200);
}
