#include <Arduino.h>

const int ir[] = {34, 36, 35, 39, 32};

void setup() {
  Serial.begin(115200);
  for (int pin : ir) pinMode(pin, INPUT);
}

void loop() {
  for (int pin : ir) {
    Serial.print(analogRead(pin));
    Serial.print('\t');
  }
  Serial.println();
  delay(100);
}
