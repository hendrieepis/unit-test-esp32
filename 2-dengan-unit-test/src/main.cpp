// Program untuk alat. Keputusannya diambil dari lampu.h.
#include <Arduino.h>
#include "lampu.h"

const int SENSOR = 34;
const int LAMPU = 5;

void setup() {
  Serial.begin(115200);
  pinMode(LAMPU, OUTPUT);
}

void loop() {
  int cahaya = analogRead(SENSOR);
  digitalWrite(LAMPU, harusMenyala(cahaya));

  Serial.println(cahaya);
  delay(1000);
}
