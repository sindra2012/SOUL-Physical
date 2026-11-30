# Hardware Register

This is the source of truth for SOUL Physical wiring and physical revisions. The initial GPIO allocation is documented as a candidate reference derived from HELLBOY V4.5 hardware-base source; it is **not** physically approved or bench-validated.

## Current component inventory

| Component | Identification | Status |
|---|---|---|
| MCU | ESP32-S3-N8R2 | Chip/module family known; exact dev-board revision and header labels need confirmation |
| Display | 2.4-inch SPI ST7789, landscape | HELLBOY used a 320×240 landscape rendering path; exact SOUL panel geometry and breakout must be checked |
| Touch | TTP223 | HELLBOY used active-HIGH inputs GPIO5/GPIO6 at 3.3 V; confirm the actual module |
| RTC | DS3231 | Candidate I2C: SDA GPIO8 / SCL GPIO7; inspect backup-cell charging circuit |
| Storage | microSD slot on display board | Candidate shared SPI: SCK12, MOSI11, MISO13, SD CS15; verify board routing and logic |
| Audio module | DFPlayer-compatible | Optional; HELLBOY MCU-side UART candidate RX21 / TX4. Not in first milestone |
| Buzzer | Existing buzzer | HELLBOY used active-LOW GPIO16; exact SOUL module and drive requirements unverified |
| Digital microphone | Future standalone audio | Exact model and I2S pin allocation TBD |
| Amplifier | Existing module | **Unidentified; keep disconnected until inspected** |
| Speaker | Existing small speaker | Impedance and power rating TBD |
| Temporary audio | Phone/headset | Initial audio bridge; SOUL Core remains independent |

## Documents

- [SOUL Physical candidate pin map](SOUL_PHYSICAL_PIN_MAP.md)
- [Hardware bring-up checklist](BRINGUP_CHECKLIST.md)

## Wiring approval checklist

For every connection record module/model/revision, pin label and direction, supply/current, logic voltage/tolerance, pull-ups, bus/address/CS constraints, grounding, and evidence (datasheet, schematic, or measurement).

Do not infer signals from wire colors. Do not connect an unknown amplifier or audio output to the ESP32 before confirming its topology.

## Approval policy

A pin appearing in HELLBOY source is reference evidence, not proof of SOUL board wiring. Each connection progresses through REFERENCE_ONLY → SOUL_CANDIDATE → BOARD_VERIFIED → MODULE_VERIFIED → BENCH_VALIDATED → FROZEN.

Firmware must not hard-code unverified pins for optional modules. Bring up the display on USB bench power first, then add touch, RTC/storage and audio one subsystem at a time.

HELLBOY is a read-only reference. Never edit, delete, overwrite or repurpose any HELLBOY source, firmware, settings, checkpoint, archive or frozen release as part of SOUL work.
