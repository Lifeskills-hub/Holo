# Board specifications and dimensions

Board: WiFi **makerstar-minicam** (征辰科技视觉mini), not the 4G ml307 version.

## Main board
- PCB: **40 x 40 mm**, mounting holes near corners (exact spacing not reliably documented)
- MCU: **ESP32-S3 N16R8** — 16 MB flash, 8 MB octal PSRAM
- USB-C on one board edge (rear opening in holder)
- Battery: 1000 mAh, ZH1.5 connector (seller kit)
- Speaker: up to 3 W, 4/8 ohm, MX1.25
- Microphone: MX1.25, hardware echo cancellation
- **No free GPIOs.** IO46 is the display SPI clock — never wire add-ons to it. IO47/IO48 are state/LED and can only be repurposed in custom firmware, or use an I2C expander on SDA1/SCL2.

## Screen
- 2.8 inch ST7789, 240 x 320, serial SPI mode 0, RGB order, colour inverted
- Active area: **43.2 x 57.6 mm**; centre 240 x 240 crop is 43.2 mm square
- Module allowance used in holder: **50 x 69.2 mm** (outer size not confirmed by a seller 2.8-inch datasheet; the seller pack datasheet is for the 2.0-inch variant: module 34.6 x 47.795 x 2.12 mm, active 30.6 x 40.8 mm — do not use those for this build)
- Pins: MOSI 41, CLK 46, DC 39, CS 40, RST not connected, backlight 42 (inverted)

## Camera
- GC0308, about 130 degree view
- Module: **8 x 8 x 5.7 mm**
- Documented FPC: **23.01 mm** long, neck about 6 mm wide, connector about 12.5 x 4.5 mm, 24-pin 0.5 mm bottom-contact
- Note: the actual kit ribbon in this build is longer than documented and reaches the holder front-camera position (about 38 mm from board front edge)
- Pins: D0-D7 = 7, 43, 5, 6, 8, 44, 10, 15; XCLK 17; PCLK 16; VSYNC 21; HREF 18; SCCB shares I2C SDA 1 / SCL 2; PWDN/RESET not connected

## Audio (ES8388)
- I2C SDA 1, SCL 2
- I2S MCLK 38, WS 13, BCLK 14, DIN 12, DOUT 45; 24 kHz in/out

## Controls and power
- BOOT 11, built-in LED 48, state output 47
- Battery ADC IO3; charger-detect IO4 (seller code treats raw > 2300 as charging/external power)
- Volume keys IO9 (ADC): down 0-700 mV, up 900-3000 mV
- Microphone: about **4.5 mm diameter x 1.6 mm**, 2 mm acoustic hole

## Prism and holder
- Prism: **50 x 50 x 50 mm** neutral beam splitter; reflected image about 0.92x prism size
- Holder v3: **84 x 96 x 42 mm** two-shell base, about 92 mm tall with prism seated
- Prism pocket 51.0 x 51.0 mm (0.5 mm clearance per side); board pocket 41.0 mm clear; screen recess 53 mm wide, about 71.7 mm centreline clear; button pocket 17.8 x 17.4 mm, opening 13.8 x 13.8 mm; camera cradle inner width 9.4 mm; mic bore 6.2 mm, front hole 3.0 mm; USB-C opening 16 x 10 mm
- Battery/speaker/button pockets are clearance allowances (seller docs do not dimension them): battery pocket 33 x 44 mm (recommended max 32 x 43 x 9 mm), speaker pocket 28 x 23 mm (recommended max 24 x 16 mm)

## Safety
Seller manual: do not use above **45 C** and do not use while charging. Monitor heat during plugged-in face-wake testing.
