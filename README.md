# Unit test ESP32: dengan dan tanpa

Permintaannya: **lampu taman menyala dari jam 6 sore sampai jam 5 pagi.**

Programnya dicoba jam 7 malam, lampunya menyala. Semua pulang. Jam 12 malam, lampunya mati sendiri. Penyebabnya satu baris ini:

```cpp
jam >= 18
```

Jam 12 malam itu jam `0`, dan `0` tidak lebih besar dari `18`.

| | [1-tanpa-unit-test](1-tanpa-unit-test/src/main.cpp) | [2-dengan-unit-test](2-dengan-unit-test/test/test_lampu/test_lampu.cpp) |
|---|---|---|
| Kompilasi | sukses | sukses |
| Kesalahannya ketahuan | kalau ada yang begadang | di laptop, sebelum upload |
| Yang menilai | mata kita | programnya sendiri |
| Butuh ESP32 | ya | tidak |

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

Kunci jawabannya dari permintaan tadi. Jamnya kita tulis sendiri, jadi tidak perlu menunggu malam dan ESP32-nya tidak perlu dicolok.

## Coba sendiri

```bash
cd 2-dengan-unit-test
pio test -e laptop
```

Lima uji lolos semua. Sekarang buka `include/lampu.h`, ganti baris `return` dengan salah satu di bawah ini, lalu jalankan lagi:

| Diganti jadi | Yang gagal | Akibatnya di taman |
|---|---|---|
| `jam >= 18` | `jam_2_menyala` | mati mulai tengah malam |
| `jam >= 18 && jam < 5` | tiga uji | tidak pernah menyala |
| `jam >= 18 \|\| jam <= 5` | `jam_5_mati` | menyala satu jam terlalu lama |

Contoh pesan gagalnya:

```
jam_2_menyala: Expected TRUE Was FALSE   [FAILED]
```

Artinya: harusnya menyala, ternyata mati.

Di GitHub, unit test ini jalan otomatis setiap ada push. Hasilnya ada di tab **Actions**.

## Catatan

- Folder `test` tidak ikut masuk ke ESP32.
- Unit test cuma memeriksa keputusan programnya. Kabel, lampu, dan Wi-Fi tetap harus dicoba di alat asli.
- Di alat, jamnya diambil dari internet, memakai Wi-Fi yang tersimpan. Cara menyimpannya ada di folder `simpan_wifi` di repo [Git-OTA](https://github.com/hendrieepis/Git-OTA).
- `WIB-7` artinya waktu WIB. Untuk WITA pakai `WITA-8`, untuk WIT pakai `WIT-9`.
- Di Windows, `pio test -e laptop` membutuhkan GCC. Kalau belum ada, lihat hasilnya di tab Actions.
