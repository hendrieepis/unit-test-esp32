# Tanpa dan dengan unit test

## 1. Tanpa unit test

Semuanya bercampur di `loop()`: ambil jam, ambil keputusan, nyalakan lampu. Untuk tahu programnya salah, kalian harus upload, lalu menunggu sampai tengah malam. Folder ini sengaja dibiarkan salah.

## 2. Dengan unit test

Keputusannya dipindah ke satu fungsi di `include/lampu.h`:

```cpp
inline bool harusMenyala(int jam) {
  return jam >= 18 || jam < 5;
}
```

Lalu dibuat soal dan kunci jawabannya di `test/test_lampu/test_lampu.cpp`:

```cpp
TEST_ASSERT_TRUE(harusMenyala(19));   // jam 7 malam: harus menyala
TEST_ASSERT_TRUE(harusMenyala(2));    // jam 2 pagi: harus menyala
TEST_ASSERT_FALSE(harusMenyala(12));  // jam 12 siang: harus mati
```

**Kenapa dipindah ke fungsi sendiri?** Supaya tidak bercampur dengan pin dan Wi-Fi. Laptop tidak punya pin, tapi laptop bisa menghitung `harusMenyala(2)`.

**Kenapa jam 18 dan jam 5 juga diuji?** Karena kesalahan paling sering terjadi tepat di batasnya.

Kunci jawabannya dari permintaan tadi, bukan dari kodenya. Jamnya kita tulis sendiri, jadi tidak perlu menunggu malam dan ESP32-nya tidak perlu dicolok.
