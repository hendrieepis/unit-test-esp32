// Isinya cuma keputusan. Tidak ada pin, tidak ada Arduino.h,
// jadi bisa dijalankan di laptop.
#pragma once

const int BATAS = 1500;

inline bool harusMenyala(int cahaya) {
  return cahaya < BATAS;
}
