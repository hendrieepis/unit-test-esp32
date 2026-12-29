# Coba sendiri

## Langkah 1: ambil kodenya

```bash
git clone https://github.com/hendrieepis/unit-test-esp32.git
cd unit-test-esp32/2-dengan-unit-test
```

**Berhasil kalau** di folder itu ada `platformio.ini`.

## Langkah 2: jalankan ujinya

Di terminal PlatformIO:

```bash
pio test -e laptop
```

**Berhasil kalau** baris terakhirnya `5 test cases: 5 succeeded`. Yang pertama agak lama, karena mengunduh dulu.

## Langkah 3: sengaja dirusak

Uji yang tidak pernah gagal belum tentu bekerja. Jadi kita buktikan.

Buka `include/lampu.h`, ganti baris `return` dengan salah satu di bawah ini, lalu jalankan lagi:

| Diganti jadi | Yang gagal | Akibatnya di taman |
|---|---|---|
| `jam >= 18` | `jam_2_menyala` | mati mulai tengah malam |
| `jam >= 18 && jam < 5` | tiga uji | tidak pernah menyala |
| `jam >= 18 || jam <= 5` | `jam_5_mati` | menyala satu jam terlalu lama |

Contoh pesan gagalnya:

```
jam_2_menyala: Expected TRUE Was FALSE   [FAILED]
```

Artinya: harusnya menyala, ternyata mati.

Kembalikan barisnya, lalu jalankan lagi sampai lolos semua.

Di GitHub, unit test ini jalan otomatis setiap ada push. Hasilnya ada di tab **Actions**.
