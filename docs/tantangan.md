# Tantangan: jadikan punya kalian

## 1. Jam 25 (mudah)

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

<details markdown="1">
<summary>Lihat salah satu jawabannya</summary>

```cpp
return (jam >= 18 && jam < 24) || (jam >= 0 && jam < 5);
```

Sekarang `6 test cases: 6 succeeded`.

</details>

## 2. Pakai menit (sedang)

Permintaannya berubah: menyala dari jam **17.30**. Fungsinya jadi `harusMenyala(jam, menit)`. Tulis soalnya dulu, baru ganti kodenya.

## 3. Uji keputusan milik kalian (sulit)

Punya program yang menyalakan pompa, kipas, atau alarm? Pindahkan keputusannya ke satu fungsi, lalu beri lima soal.

Menemukan kesalahan yang menarik? Ceritakan di [Issues](https://github.com/hendrieepis/unit-test-esp32/issues).
