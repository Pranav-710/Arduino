#include <Arduino.h>

const int ir[] = {34, 36, 35, 39, 32};
const int ena = 23, in1 = 21, in2 = 22;
const int enb = 33, in3 = 26, in4 = 27;
const int threshold = 2000;

void motor(int a, int b, int ch, int speed) {
  digitalWrite(a, speed > 0);
  digitalWrite(b, speed < 0);
  ledcWrite(ch, abs(speed));
}

void drive(int left, int right) {
  motor(in1, in2, 2, left);
  motor(in4, in3, 4, right);
}

void setup() {
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  for (int pin : ir) pinMode(pin, INPUT);

  ledcSetup(2, 5000, 8);
  ledcAttachPin(ena, 2);
  ledcSetup(4, 5000, 8);
  ledcAttachPin(enb, 4);

  drive(0, 0);
}

void loop() {
  int s = 0;
  for (int pin : ir) {
    s = (s << 1) | (analogRead(pin) > threshold);
  }

  switch (s) {
    case 0b00100:
    case 0b01110:
      drive(150, 150);
      break;
    case 0b01100:
    case 0b01000:
      drive(80, 150);
      break;
    case 0b00110:
    case 0b00010:
      drive(150, 80);
      break;
    case 0b10000:
    case 0b11000:
    case 0b11100:
      drive(-80, 100);
      break;
    case 0b00001:
    case 0b00011:
    case 0b00111:
      drive(100, -80);
      break;
    default:
      drive(0, 0);
  }
  delay(10);
}
