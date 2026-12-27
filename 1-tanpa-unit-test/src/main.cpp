// TANPA unit test: baca sensor, ambil keputusan, dan nyalakan lampu bercampur jadi satu.
#include <Arduino.h>

const int SENSOR = 34;
const int LAMPU = 5;

void setup() {
  Serial.begin(115200);
  pinMode(LAMPU, OUTPUT);
}

void loop() {
  int cahaya = analogRead(SENSOR);  // malam sekitar 300, siang sekitar 2800

  if (cahaya < 3500) {  // SALAH: siang (2800) juga dianggap gelap
    digitalWrite(LAMPU, HIGH);
  } else {
    digitalWrite(LAMPU, LOW);
  }

  Serial.println(cahaya);
  delay(1000);
}
