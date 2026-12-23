# Clownfish Tank — Current Versions

Updated: 22 Dec 2026 · Board: WiFi makerstar-minicam (ESP32-S3 N16R8, 2.8" screen) · Status: firmware untested on hardware

## Use these

- **Firmware (current):** `clownfish-facewake-wifi-merged.bin` — flash at **0x0**
  - One exact-reference clownfish, pure black, no bubbles, sharp grass
  - Voice: feed / come here / hide / spin / sleep / wake; button single-click also feeds
  - Face wake **only on external power, never on battery**
  - SHA-256: `e82ebcc5a00f2f7f7c3d645e7f9f8908315ba64b4629a66cdbf12672a29acdb7`
- **Holder:** `clownfish-holder-stl-v3.zip` — 84×96×42mm two-shell base, 4 parts, one front button
  - SHA-256: `52bc98c2c055cf24d00242bb03cb1efa001a30005a3af323fdb493ce91ca2199`
- **Developer guide:** `esp32-2.8inch-developer-guide-v3.pdf`

## Fallbacks (keep, don't flash first)

- `clownfish-tank-wifi-merged.bin` — clownfish only, no face wake, flash at 0x0
  - SHA-256: `58290a6c4ffe9e9be1dd54b8c3b8624c5550c54e4271afe38f0ba55e3c136d85`
- Seller firmware — restore path

## Do not use

- Holder STL package sent 21 Dec 8:06pm (pre-v3) — retainer holes 1mm off, camera cradle too deep, ribs block battery/speaker pockets
- Fish-tank firmware v1 pack — tank hidden under opaque container, wrong build steps
- Developer guide v1/v2 — stale pin lines (IO46 is display SPI clock, never an add-on pin)

## Before printing the bottom shell

- Confirm actual camera ribbon length / connector position: front camera sits ~38mm from board front edge, documented FPC is 23.01mm
- Battery / speaker / button pockets are clearance allowances — seller docs don't dimension them

## When hardware arrives — test order

1. Flash seller firmware first, confirm screen / mic / speaker / camera work
2. Flash `clownfish-facewake-wifi-merged.bin` at 0x0 (merged image overwrites everything)
3. Button single-click feeds; try voice: feed, come here, hide, spin, sleep, wake
4. Face wake plugged in: should wake Xiaozhi once, then cooldown — no repeated waking while you stay in view
5. Face wake on battery: must **not** trigger
6. Face wake plugged in with battery fully charged: confirm it still triggers
7. Heat check while plugged in — seller manual warns against use above 45°C or while charging
8. If anything fails: fall back to clownfish-only .bin, then seller firmware
