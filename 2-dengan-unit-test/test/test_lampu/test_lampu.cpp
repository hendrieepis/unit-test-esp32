// UNIT TEST: soal dan kunci jawaban untuk fungsi harusMenyala().
// Kunci jawabannya dari permintaan: menyala jam 6 sore sampai jam 5 pagi.
// Jalan di laptop. Tidak ikut masuk ke ESP32.
#include <unity.h>
#include "lampu.h"

void setUp() {}
void tearDown() {}

void jam_19_menyala() {
  TEST_ASSERT_TRUE(harusMenyala(19));
}

void jam_2_menyala() {
  TEST_ASSERT_TRUE(harusMenyala(2));
}

void jam_12_mati() {
  TEST_ASSERT_FALSE(harusMenyala(12));
}

// Tepat di batasnya: di sinilah paling sering salah.
void jam_18_menyala() {
  TEST_ASSERT_TRUE(harusMenyala(18));
}

void jam_5_mati() {
  TEST_ASSERT_FALSE(harusMenyala(5));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(jam_19_menyala);
  RUN_TEST(jam_2_menyala);
  RUN_TEST(jam_12_mati);
  RUN_TEST(jam_18_menyala);
  RUN_TEST(jam_5_mati);
  UNITY_END();
}
