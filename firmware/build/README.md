# Reproducible build tree/config

This folder contains everything needed to rebuild the firmware from the public Xiaozhi source, without uploading the full 1.4 GB working tree (build output and downloaded components are regenerated).

## Pinned versions
- Upstream: https://github.com/78/xiaozhi-esp32
- Upstream commit: `49ac8a6da399f27a9546d4f73640b7f86c24bac6` (version 2.2.6)
- ESP-IDF: **v5.5.2**
- Board: WiFi makerstar-minicam, ESP32-S3 N16R8, 16 MB flash
- Face detection: espressif/human_face_detect 0.4.0, espressif/esp-dl 3.2.4 (see `dependencies.lock`)

## Build
```sh
git clone https://github.com/78/xiaozhi-esp32.git
cd xiaozhi-esp32
git checkout 49ac8a6da399f27a9546d4f73640b7f86c24bac6

# Copy this repo's firmware/build/overlay/ over the clone, preserving paths.
# It contains the modified Xiaozhi files plus main/boards/makerstar-minicam/
# and partitions/v2/16m-facewake.csv.
cp -a /path/to/Holo/firmware/build/overlay/. ./

cp /path/to/Holo/firmware/build/sdkconfig ./sdkconfig
cp /path/to/Holo/firmware/build/dependencies.lock ./dependencies.lock

. /path/to/esp-idf-v5.5.2/export.sh
idf.py build
```

Do **not** run `idf.py set-target` — the supplied `sdkconfig` already selects ESP32-S3 and `CONFIG_BOARD_TYPE_MAKERSTAR_MINICAM=y`, the 16 MB flash, octal PSRAM and the face-wake partition table.

## Flash / merged image
Flash layout: bootloader 0x0, partition table 0x8000, OTA data 0xd000, app 0x20000, generated assets 0xb00000. Flash mode dio, size 16MB, frequency 80m.

```sh
idf.py -p COMx flash monitor
```

Or merge the build outputs into one image and flash it at 0x0 with flash_download_tool/esptool. Keep seller firmware as the restore path; flashing a merged image at 0x0 overwrites everything.

## Notes
- `managed_components/` and `build/` are intentionally not in this repo; ESP-IDF downloads/builds them from `main/idf_component.yml` + `dependencies.lock`.
- Upstream Xiaozhi is MIT licensed; see `LICENSE` in this folder.
- Current binary SHA-256 and base64 parts are in `../binary/README.md`.
