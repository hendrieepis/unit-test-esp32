// Program untuk alat. Keputusannya diambil dari lampu.h.
#include <Arduino.h>
#include <WiFi.h>
#include "lampu.h"

const int LAMPU = 5;

void setup() {
  Serial.begin(115200);
  pinMode(LAMPU, OUTPUT);
  WiFi.begin();                             // memakai Wi-Fi yang tersimpan di alat
  configTzTime("WIB-7", "pool.ntp.org");    // ambil jam dari internet, waktu WIB
}

void loop() {
  struct tm waktu;
  if (getLocalTime(&waktu)) {
    digitalWrite(LAMPU, harusMenyala(waktu.tm_hour));
    Serial.println(waktu.tm_hour);
  }
  delay(1000);
}
