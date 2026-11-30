# Firmware

The initial framework decision for the first hardware milestone is **PlatformIO + Arduino framework**. This matches the known ESP32-S3-N8R2 / ST7789 toolchain used in the read-only HELLBOY reference and minimizes bring-up variables. This is a first-prototype choice, not a permanent restriction: the SOUL architecture keeps hardware adapters isolated so a later ESP-IDF migration remains possible if standalone audio, low-level power control, or OTA requirements justify it.

## First build

Project root: this directory.

- PlatformIO environment: soul-display-bringup
- Board target: esp32-s3-devkitc-1
- MCU configuration: 8 MB flash, QIO flash + QSPI PSRAM
- Display: ST7789, initialized as 240x320 and rotated to 320x240 landscape
- Active hardware: USB serial + TFT only
- Disabled: touch, RTC, SD, DFPlayer, buzzer, microphone and amplifier

Build with PlatformIO:

```sh
pio run -d firmware
```

Upload only after the board header and display module pin labels have been confirmed:

```sh
pio run -d firmware -t upload
pio device monitor -d firmware -b 115200
```

## Source layout

- include/BoardPins.h — candidate SOUL GPIO allocation
- src/main.cpp — deterministic display bring-up test
- platformio.ini — independent PlatformIO environment

The display test draws color bars, a border and diagnostic text. It is not the SOUL character renderer yet. The next firmware milestone replaces the diagnostic screen with the first animated face only after the physical display test passes.

## Safety and provenance

- All files and build outputs belong to SOUL Physical.
- The pin map is a candidate derived from HELLBOY V4.5 source; it is not proof of physical SOUL wiring.
- Do not flash until the actual ESP32 board header and display breakout labels are confirmed.
- USB bench power only. No automotive 12 V.
- Do not connect the unidentified amplifier.
- Never copy over, edit, or build inside a HELLBOY workspace or frozen release.
