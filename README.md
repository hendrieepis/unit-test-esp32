# Lampunya mati tengah malam, padahal programnya lolos kompilasi

![Lampu mati tengah malam, unit test jam 2 gagal](gambar/unit-test.png)

Permintaannya: **lampu taman menyala dari jam 6 sore sampai jam 5 pagi.**

Programnya dicoba jam 7 malam, lampunya menyala. Semua pulang. Jam 12 malam, lampunya mati sendiri. Tidak ada yang tahu, karena semua sudah tidur.

Penyebabnya satu baris ini. Bisa menebak salahnya di mana?

```cpp
jam >= 18
```

Jam 12 malam itu jam `0`, dan `0` tidak lebih besar dari `18`.

## Kenapa ini menarik?

- **Tidak perlu begadang.** Jam 2 pagi bisa dicoba sekarang juga, di siang bolong.
- **Tidak perlu ESP32.** Ujinya jalan di laptop, dalam hitungan detik.
- **Kesalahan lama tidak bisa kembali diam-diam.** Begitu ada yang merusak, langsung ketahuan.

## Masalahnya: kompilasi cuma mengecek tulisan

"Kucing makan ikan" dan "Ikan makan kucing". Pemeriksa ejaan bilang dua-duanya benar.

Kompilasi juga begitu. `SUCCESS` artinya tulisannya bisa dibaca, bukan berarti maksudnya benar.

## Cara yang biasa dipakai

| Cara | Bagusnya | Kurangnya |
|---|---|---|
| Upload, lalu dilihat | benar-benar di alatnya | yang dicoba cuma jam sekarang |
| `Serial.println` di mana-mana | gampang | tetap mata kita yang menilai, dan harus menunggu |
| Mengubah jam alat | bisa meloncat ke jam 2 pagi | dikerjakan manual, diulang setiap ganti kode |

Mencoba di alat tetap perlu. Tapi untuk mengecek **keputusan**, ada cara yang jauh lebih cepat.

## Idenya: beri soal dan kunci jawaban

```mermaid
flowchart TD
  A["Permintaan: jam 6 sore sampai jam 5 pagi"] --> B["Fungsi harusMenyala(jam)"]
  A --> C["Kunci jawaban: jam 2 menyala, jam 12 mati"]
  B --> D["Dicocokkan di laptop"]
  C --> D
  D -->|cocok| E["Baru upload"]
  D -->|beda| F["Betulkan dulu"]
```

Repo ini berisi program yang sama dalam dua versi, supaya kelihatan bedanya:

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

**Kenapa dipindah ke fungsi sendiri?** Supaya tidak bercampur dengan pin dan Wi-Fi. Laptop tidak punya pin, tapi laptop bisa menghitung `harusMenyala(2)`.

**Kenapa jam 18 dan jam 5 juga diuji?** Karena kesalahan paling sering terjadi tepat di batasnya.

Kunci jawabannya dari permintaan tadi, bukan dari kodenya. Jamnya kita tulis sendiri, jadi tidak perlu menunggu malam dan ESP32-nya tidak perlu dicolok.

## Yang disiapkan

| Barang | Keterangan |
|---|---|
| VS Code dan ekstensi PlatformIO | untuk menjalankan ujinya |
| Git | atau klik **Code**, **Download ZIP** |
| GCC, khusus Windows | cek dengan `gcc --version`. Belum ada? Lihat hasilnya di tab **Actions** |
| ESP32 | **tidak perlu**, kecuali mau dipasang sungguhan |

## Coba sendiri

### Langkah 1: ambil kodenya

```bash
git clone https://github.com/hendrieepis/unit-test-esp32.git
cd unit-test-esp32/2-dengan-unit-test
```

**Berhasil kalau** di folder itu ada `platformio.ini`.

### Langkah 2: jalankan ujinya

Di terminal PlatformIO:

```bash
pio test -e laptop
```

**Berhasil kalau** baris terakhirnya `5 test cases: 5 succeeded`. Yang pertama agak lama, karena mengunduh dulu.

### Langkah 3: sengaja dirusak

Uji yang tidak pernah gagal belum tentu bekerja. Jadi kita buktikan.

Buka `include/lampu.h`, ganti baris `return` dengan salah satu di bawah ini, lalu jalankan lagi:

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

Kembalikan barisnya, lalu jalankan lagi sampai lolos semua.

Di GitHub, unit test ini jalan otomatis setiap ada push. Hasilnya ada di tab **Actions**.

## Kalau ada masalah

| Yang muncul | Yang dilakukan |
|---|---|
| `pio: command not found` | pakai terminal PlatformIO: klik ikon PlatformIO, **Miscellaneous**, **New Terminal** |
| `'gcc' is not recognized`, atau `'g++' is not recognized` | GCC belum terpasang di Windows. Lihat hasilnya di tab **Actions** |
| `Not a PlatformIO project` | foldernya salah, masuk dulu ke `2-dengan-unit-test` |

## Tantangan: jadikan punya kalian

### 1. Jam 25 (mudah)

Baterai modul jamnya habis, lalu alat membaca jam `25`. Lampunya menyala atau mati?

Tambahkan soalnya di `test/test_lampu/test_lampu.cpp`, di atas `int main()`:

```cpp
void jam_25_mati() {
  TEST_ASSERT_FALSE(harusMenyala(25));
}
```

Lalu daftarkan di bawah `RUN_TEST(jam_5_mati);`:

```cpp
RUN_TEST(jam_25_mati);
```

Jalankan. Ternyata **gagal**: `25` memang lebih besar dari `18`. Coba betulkan sendiri dulu.

<details>
<summary>Lihat salah satu jawabannya</summary>

```cpp
return (jam >= 18 && jam < 24) || (jam >= 0 && jam < 5);
```

Sekarang `6 test cases: 6 succeeded`.

</details>

### 2. Pakai menit (sedang)

Permintaannya berubah: menyala dari jam **17.30**. Fungsinya jadi `harusMenyala(jam, menit)`. Tulis soalnya dulu, baru ganti kodenya.

### 3. Uji keputusan milik kalian (sulit)

Punya program yang menyalakan pompa, kipas, atau alarm? Pindahkan keputusannya ke satu fungsi, lalu beri lima soal.

Menemukan kesalahan yang menarik? Ceritakan di [Issues](https://github.com/hendrieepis/unit-test-esp32/issues).

## Catatan

- Folder `test` tidak ikut masuk ke ESP32.
- Unit test cuma memeriksa keputusan programnya. Kabel, lampu, dan Wi-Fi tetap harus dicoba di alat asli.
- Di alat, jamnya diambil dari internet, memakai Wi-Fi yang tersimpan. Cara menyimpannya ada di folder `simpan_wifi` di repo [Git-OTA](https://github.com/hendrieepis/Git-OTA).
- `WIB-7` artinya waktu WIB. Untuk WITA pakai `WITA-8`, untuk WIT pakai `WIT-9`.
- Setelah ini: [data-lapangan-esp32](https://github.com/hendrieepis/data-lapangan-esp32). Semua uji lolos, tapi penggunanya masih kesal. Kok bisa?

Ini kode untuk video episode 12 di playlist [belajar-github](https://www.youtube.com/playlist?list=PLVjcIQtGWufE).
