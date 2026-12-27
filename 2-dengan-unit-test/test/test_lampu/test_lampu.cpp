// UNIT TEST: soal dan kunci jawaban untuk fungsi harusMenyala().
// Jalan di laptop. Tidak ikut masuk ke ESP32.
#include <unity.h>
#include "lampu.h"

void setUp() {}
void tearDown() {}

// Soal 1: kalau malam (300), lampunya harus menyala.
void malam_menyala() {
  TEST_ASSERT_TRUE(harusMenyala(300));
}

// Soal 2: kalau siang (2800), lampunya harus mati.
void siang_mati() {
  TEST_ASSERT_FALSE(harusMenyala(2800));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(malam_menyala);
  RUN_TEST(siang_mati);
  UNITY_END();
}
