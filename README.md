# Holo — ESP32 Clownfish HoloCubic

Cyber fish tank: a Xiaozhi ESP32-S3 board (WiFi makerstar-minicam, 2.8" screen) driving a 50 mm prism, with one exact-reference clownfish, pure black background, no bubbles, sharp grass. Xiaozhi AI voice is kept; the fish tank is the screen; the button feeds the fish.

## Current versions
- **Firmware:** face-wake build, flash merged image at **0x0** — see `firmware/binary/README.md`
- **Holder:** STL v4 (3-button) in `holder/` (84 x 96 x 42 mm base); alternative holder v9 in `holder-v9/` (84 x 96 x 38 mm base, screen clamp bars, shared by Kean Et, untested on hardware)
- **Rebuild:** `firmware/build/` — pinned upstream commit, ESP-IDF v5.5.2, sdkconfig, dependencies.lock and overlay files
- **Board docs:** `docs/board-specs-and-dimensions.md`, `docs/developer-guide-v3.txt`, `docs/current-versions.md`
- **Drawings:** `drawings/board-top.dxf`, `drawings/board-bottom.dxf`

## Voice commands
Wake Xiaozhi, then say naturally: feed the fish / come here / hide / spin / go to sleep / wake up. Button single-click also feeds.

## Face wake
Local camera face detection wakes the fish and Xiaozhi **only when plugged into external power, never on battery**, with cooldown and pause during Xiaozhi conversation/photo use.

## Safety
Seller manual warns against use above 45 C or while charging. Firmware is compile-verified but untested on hardware; keep seller firmware as the restore path.
