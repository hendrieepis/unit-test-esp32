// Isinya cuma keputusan. Tidak ada pin, tidak ada Arduino.h,
// jadi bisa dijalankan di laptop.
#pragma once

// Permintaannya: lampu menyala dari jam 6 sore sampai jam 5 pagi.
inline bool harusMenyala(int jam) {
  return jam >= 18 || jam < 5;
}
