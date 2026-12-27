# Unit test ESP32: dengan dan tanpa

Programnya sama: lampu taman. Malam menyala, siang mati. Kesalahannya juga sama: batas gelapnya ditulis `3500`, padahal siang hari sensornya terbaca sekitar `2800`. Akibatnya, siang pun lampunya menyala.

| | [1-tanpa-unit-test](1-tanpa-unit-test/src/main.cpp) | [2-dengan-unit-test](2-dengan-unit-test/test/test_lampu/test_lampu.cpp) |
|---|---|---|
| Kompilasi | sukses | sukses |
| Kesalahannya ketahuan | setelah alatnya dipasang | di laptop, sebelum upload |
| Yang menilai | mata kita | programnya sendiri |
| Butuh ESP32 | ya | tidak |

## 1. Tanpa unit test

Semuanya bercampur di `loop()`:

```cpp
int cahaya = analogRead(SENSOR);
if (cahaya < 3500) {          // SALAH, tapi tidak ada yang memberi tahu
  digitalWrite(LAMPU, HIGH);
}
```

Untuk tahu ini salah, kalian harus upload, menunggu siang, melihat Serial Monitor, lalu menilai sendiri.

## 2. Dengan unit test

Keputusannya dipindah ke satu fungsi di `include/lampu.h`:

```cpp
inline bool harusMenyala(int cahaya) {
  return cahaya < BATAS;
}
```

Lalu dibuat soal dan kunci jawabannya di `test/test_lampu/test_lampu.cpp`:

```cpp
TEST_ASSERT_TRUE(harusMenyala(300));    // malam: harus menyala
TEST_ASSERT_FALSE(harusMenyala(2800));  // siang: harus mati
```

Angka `300` dan `2800` kita tulis sendiri, bukan dibaca dari sensor. Karena itu ESP32-nya tidak perlu dicolok.

## Coba sendiri

```bash
cd 2-dengan-unit-test
pio test -e laptop
```

Hasilnya lolos semua, karena batasnya sudah dibetulkan jadi `1500`:

```
malam_menyala   [PASSED]
siang_mati      [PASSED]
```

Sekarang buka `include/lampu.h`, ubah `1500` jadi `3500`, lalu jalankan lagi:

```
malam_menyala                         [PASSED]
siang_mati: Expected FALSE Was TRUE   [FAILED]
```

Artinya: harusnya mati, ternyata menyala. Folder `1-tanpa-unit-test` sengaja dibiarkan salah, supaya bisa dibandingkan.

Di GitHub, unit test ini jalan otomatis setiap ada push. Hasilnya ada di tab **Actions**.

## Catatan

- Folder `test` tidak ikut masuk ke ESP32.
- Unit test cuma memeriksa keputusan programnya. Kabel, sensor, dan lampunya tetap harus dicoba di alat asli.
- Angka `300` dan `2800` cuma contoh. Ukur dengan sensor kalian sendiri.
- Kalau sensor kalian kebalikannya (makin terang, angkanya makin kecil), ganti `<` menjadi `>`.
- Di Windows, `pio test -e laptop` membutuhkan GCC. Kalau belum ada, lihat hasilnya di tab Actions.
