#!/bin/bash
set -e

GVSOC_DIR="$1"
FIRMWARE_DIR="$2"

if [ -z "$GVSOC_DIR" ] || [ -z "$FIRMWARE_DIR" ]; then
  echo "Usage: ./verify_ci.sh <path_to_gvsoc> <path_to_firmware>"
  exit 1
fi

echo "=== [CI STEP 1] Compiling Bare-Metal RISC-V Firmware ==="
mkdir -p "$FIRMWARE_DIR/build"
cd "$FIRMWARE_DIR/build"
cmake ..
make

echo "=== [CI STEP 2] Running GVSoC Simulation (pulp-open) ==="
cd "$GVSOC_DIR"
timeout 30s gvsoc --target=pulp-open \
      --binary="$FIRMWARE_DIR/build/test.elf" \
      --trace=spiflash --trace=spim0 run | tee simulation_output.log || true

echo "=== [CI STEP 3] Automated Verification Gate ==="
if grep -q "SUKSES Custom IP: terbaca 0x12345678" simulation_output.log && \
   grep -q "SUKSES SPI Flash Write & Read terverifikasi!" simulation_output.log; then
  echo "[PASS] Seluruh pengujian Custom IP APB & UDMA SPIM0 SPI Flash terverifikasi!"
  exit 0
else
  echo "[FAIL] Output verifikasi tidak ditemukan pada log simulasi!"
  exit 1
fi
