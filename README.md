# Unit test ESP32: dengan dan tanpa

![Unit test ESP32: dengan dan tanpa](docs/gambar/unit-test.png)

Lampu taman yang harusnya menyala sampai jam 5 pagi, ternyata mati tengah malam. Repo ini berisi program yang sama dalam dua versi: [tanpa unit test](1-tanpa-unit-test/src/main.cpp) dan [dengan unit test](2-dengan-unit-test/test/test_lampu/test_lampu.cpp). Ujinya jalan di laptop, tanpa ESP32.

**Tutorial lengkap: https://hendrieepis.github.io/unit-test-esp32/**

![Blok diagram cara kerja](docs/gambar/alur.svg)

## Cara singkat

```bash
git clone https://github.com/hendrieepis/unit-test-esp32.git
cd unit-test-esp32/2-dengan-unit-test
pio test -e laptop
```

Folder `1-tanpa-unit-test` sengaja dibiarkan salah.

Video: episode 12 di playlist [belajar-github](https://www.youtube.com/playlist?list=PLVjcIQtGWufE).
