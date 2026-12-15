# GVSoC PULP-Open SoC, Custom IP, & Peripheral Verification CI/CD

Repositori ini berisi modifikasi arsitektur SoC/Board pada simulator virtual **GVSoC** (target `pulp-open`), model **Custom IP APB Slave (`DummyIp`)**, kode uji bare-metal RISC-V, serta alur **CI/CD otomatis (GitHub Actions)** untuk memverifikasi *hardware-software stack*.

## Struktur Repositori
- `.github/workflows/gvsoc_ci.yml`: Pipeline GitHub Actions untuk kompilasi dan simulasi otomatis pada setiap `push`/`pull_request`.
- `patches/pulp_custom_ip_board.patch`: Patch konfigurasi `soc.py`, `soc.json`, `padframe.json`, dan `pulp_open_board.py`.
- `custom_ip/`: Model komponen virtual C++/CMake untuk Custom IP APB Slave (`0x1A120000`).
- `firmware/`: Program uji bare-metal RISC-V (`test.c`, `CMakeLists.txt`, `link.ld`).
- `scripts/verify_ci.sh`: Skrip otomasi kompilasi firmware, eksekusi simulasi GVSoC, dan validasi log (`PASS`/`FAIL`).
- `hasil_verifikasi_gvsoc.log`: Contoh log hasil verifikasi lengkap.

## Komponen yang Diverifikasi
1. **Custom IP RTL (`DummyIp`)** pada bus APB (`0x1A120000`): Validasi operasi *Memory-Mapped I/O* baca/tulis (`0x12345678`).
2. **UDMA `SPIM0` & External SPI Flash (`Atxp032`)**: Validasi transfer DMA dua arah menggunakan perintah *Page Program* (`0x02`) dan *IO Read* (`0x03`) untuk data `0xCAFEBABE` pada alamat Flash `0x000100`.
3. **Topologi Board (`pulp_open_board.py`)**: Validasi *padframe* dan *port binding* periferal eksternal (`spiflash`, `testbench` `i2c0`, `uart_checker` `uart0`).

## Cara Menjalankan Pengujian Secara Lokal
Jalankan perintah berikut dengan mengarahkan argumen pertama ke direktori utama GVSoC yang sudah ter-build:
`./scripts/verify_ci.sh <path_ke_folder_GVSOC> ./firmware`
