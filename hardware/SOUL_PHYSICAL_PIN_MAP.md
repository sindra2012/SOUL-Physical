# SOUL Physical — ESP32-S3 Hardware Pin Map

**Status:** Candidate allocation derived from the HELLBOY V4.5 hardware-base implementation. Not approved for soldering or powering.  
**Target:** ESP32-S3-N8R2 + 2.4-inch SPI ST7789 + TTP223.  
**Isolation:** SOUL-only document. HELLBOY source, firmware, settings, checkpoints, archives and frozen releases remain untouched.

## Evidence inspected

Read-only review of the HELLBOY repository branch v4.5-hardware-base:
- platformio.ini
- src/main.cpp
- include/Ds18b20Input.h
- include/DataLogger.h
- docs/REAL_TEMPS_SD_RECORDS_NO_ANALOG.md
- docs/RTC_SD_SETUP_20261103.md
- docs/TOUCH_NAVIGATION.md

The assignments below reflect firmware constants and build flags in that reference branch. They do not prove the SOUL board's physical header labels or module wiring.

## Candidate allocation

| Function | ESP32-S3 GPIO | ESP32 direction | SOUL purpose | Evidence / gate |
|---|---:|---|---|---|
| TFT SPI SCK | 12 | Output | ST7789 clock | HELLBOY-defined; verify board header |
| TFT SPI MOSI | 11 | Output | ST7789 data | HELLBOY-defined; verify board header |
| TFT SPI MISO | 13 | Input | Shared SD data if used | HELLBOY-defined; TFT may not use it |
| TFT CS | 10 | Output | ST7789 chip select | HELLBOY-defined; confirm module exposes CS |
| TFT DC | 9 | Output | ST7789 data/command | HELLBOY-defined |
| TFT RST | 14 | Output | ST7789 reset | HELLBOY-defined |
| TFT backlight | Unassigned | — | Retain verified module power arrangement | HELLBOY says no GPIO PWM backlight was wired |
| SD CS | 15 | Output | Display-board microSD, optional | HELLBOY logger constant; verify slot routing/logic |
| I2C SDA | 8 | Bidirectional | DS3231, optional | HELLBOY logger constant |
| I2C SCL | 7 | Open-drain | DS3231, optional | HELLBOY logger constant |
| Touch left OUT | 5 | Input | TTP223 | HELLBOY-defined; active-HIGH in implementation |
| Touch right OUT | 6 | Input | Second TTP223 if fitted | HELLBOY-defined; active-HIGH in implementation |
| Buzzer | 16 | Output | Optional feedback only | HELLBOY active-LOW; not needed for first milestone |
| DFPlayer MCU RX | 21 | Input | Optional legacy audio module | HELLBOY build flag RX=21 |
| DFPlayer MCU TX | 4 | Output | Optional legacy audio module | HELLBOY build flag TX=4 |

### DFPlayer direction clarification

The HELLBOY build flags name ESP32-side UART pins:
- ESP32 GPIO4 (TX) → DFPlayer RX
- ESP32 GPIO21 (RX) ← DFPlayer TX

Do not reverse the connections based on module-side labels.

## I2S and future audio reservation

HELLBOY used GPIO17 and GPIO18 for two independent DS18B20 buses. SOUL does not need those temperature probes, so those GPIOs are candidates for future use, but no I2S pin is assigned yet.

The future standalone audio subsystem needs microphone input and amplifier output. Reserve at least three suitable exposed GPIOs for BCLK, WS/LRCLK and data; full-duplex designs may share clocks only if the selected devices support it. Select exact pins after verifying the precise ESP32-S3 board revision and USB/debug routing. Do not assume GPIO19/20 are free because they are commonly used for native USB D-/D+ on ESP32-S3 boards.

No microphone, amplifier, speaker-output, or MCLK pin is approved here.

## First milestone — minimum wiring

Use only:
1. ESP32-S3 USB power and GND.
2. ST7789 SPI: GPIO12 SCK, GPIO11 MOSI, GPIO10 CS, GPIO9 DC, GPIO14 RST, plus verified module power and ground.
3. One TTP223 on GPIO5 only after display-only bring-up passes.

Keep DS3231, microSD, DFPlayer, buzzer, microphone, amplifier and automotive power disconnected during the first display test. Add optional modules one at a time.

## Electrical and safety gates

- ESP32-S3 GPIO is 3.3 V logic. Never apply 5 V to a GPIO.
- Verify display VCC range, onboard regulator, logic levels, CS availability, backlight wiring and pin labels.
- HELLBOY used lcd.init(240,320) followed by rotation 1 for a 320×240 landscape UI. This is a library configuration clue, not proof of SOUL panel offsets, color order or geometry.
- HELLBOY reports that its physical TFT backlight was not GPIO-PWM controlled. Do not assign GPIO21 to backlight; the newer HELLBOY profile uses it as ESP32 UART RX for DFPlayer.
- If SD is used, share SPI SCK/MOSI/MISO and use independent CS lines (TFT GPIO10, SD GPIO15). Confirm the actual display-board slot routing and MISO tri-state behavior.
- Inspect the DS3231 backup-cell charging circuit before installing a cell.
- Power TTP223 at 3.3 V for the HELLBOY-compatible active-HIGH arrangement only if the exact module supports it.
- Do not assume the HELLBOY active-LOW buzzer drive is valid for the SOUL buzzer without identifying the module and its current requirements.
- Keep the unidentified amplifier disconnected until its part number, input topology, supply, output class and speaker impedance are known.
- Initial bring-up is USB-bench-only. No vehicle 12 V, ECU, BSI or AL4 connection is part of SOUL.

## Approval states

| State | Meaning |
|---|---|
| REFERENCE_ONLY | Appears in inspected HELLBOY source |
| SOUL_CANDIDATE | Proposed for SOUL, not physically checked |
| BOARD_VERIFIED | Exact board revision and exposed pad confirmed |
| MODULE_VERIFIED | Exact module pinout, supply and logic confirmed |
| BENCH_VALIDATED | SOUL continuity/voltage/runtime test passed |
| FROZEN | Approved SOUL hardware revision |

Current status: assignments are REFERENCE_ONLY or SOUL_CANDIDATE. No SOUL connection is BENCH_VALIDATED.

## Change control

Any confirmed wiring change must update this file, the wiring diagram and the hardware revision log in the same SOUL commit. Never edit HELLBOY files to make SOUL work.
