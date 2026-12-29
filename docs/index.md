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

![Blok diagram cara kerjanya](gambar/alur.svg)

Repo ini berisi program yang sama dalam dua versi, supaya kelihatan bedanya:

| | [1-tanpa-unit-test](https://github.com/hendrieepis/unit-test-esp32/blob/main/1-tanpa-unit-test/src/main.cpp) | [2-dengan-unit-test](https://github.com/hendrieepis/unit-test-esp32/blob/main/2-dengan-unit-test/test/test_lampu/test_lampu.cpp) |
|---|---|---|
| Kompilasi | sukses | sukses |
| Kesalahannya ketahuan | kalau ada yang begadang | di laptop, sebelum upload |
| Yang menilai | mata kita | programnya sendiri |
| Butuh ESP32 | ya | tidak |

[Mulai: Tanpa dan dengan](dua-versi.md){ .tombol }
