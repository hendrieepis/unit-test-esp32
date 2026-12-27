// TANPA unit test: ambil jam, ambil keputusan, dan nyalakan lampu bercampur jadi satu.
// Permintaannya: lampu menyala dari jam 6 sore sampai jam 5 pagi.
#include <Arduino.h>
#include <WiFi.h>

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
    int jam = waktu.tm_hour;  // 0 sampai 23

    if (jam >= 18) {  // SALAH: jam 12 malam itu jam 0, jadi lampunya mati
      digitalWrite(LAMPU, HIGH);
    } else {
      digitalWrite(LAMPU, LOW);
    }

    Serial.println(jam);
  }
  delay(1000);
}
