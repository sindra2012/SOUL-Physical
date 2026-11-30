# SOUL Physical — Hardware Bring-up Checklist

SOUL Physical only. HELLBOY is a read-only reference; do not modify its workspace, branches, checkpoints, firmware, settings, archives or frozen releases.

## Gate 0 — Preserve and isolate

- [ ] Confirm all work is inside the SOUL Physical repository.
- [ ] Confirm no HELLBOY files, settings, build outputs or SD-card contents are being overwritten.
- [ ] Keep the unidentified amplifier disconnected.
- [ ] Use USB bench power only; do not connect automotive 12 V.

## Gate 1 — Display-only inspection

Before connecting power:
- [ ] Confirm exact ESP32-S3-N8R2 board revision and printed pin labels.
- [ ] Confirm display pin labels and whether it exposes CS, DC, RST, SCK, MOSI, MISO, BL, VCC and GND.
- [ ] Confirm display VCC range and 3.3 V logic compatibility.
- [ ] Confirm whether the SD socket is routed to the same SPI bus and whether its CS is exposed.
- [ ] Check for VCC-to-GND shorts and verify ground continuity.
- [ ] Record actual module labels and photographs in the SOUL hardware register.

See SOUL_PHYSICAL_PIN_MAP.md. Do not connect from GPIO numbers alone until the board header mapping is confirmed.

## Gate 2 — Minimal display firmware

- [ ] Create an independent SOUL firmware target; do not copy HELLBOY firmware wholesale.
- [ ] First build uses only USB serial and ST7789.
- [ ] Start with color bars and geometry, then text, then the SOUL face renderer.
- [ ] Verify orientation, dimensions, offsets, RGB/BGR order, reset and stable refresh.
- [ ] Verify backlight power; do not assume it is GPIO-controlled.
- [ ] Record board/display variant, library versions, build flags and test result.

Acceptance: repeatable cold boot and stable landscape rendering at the measured panel geometry, without brownout, corruption or watchdog reset.

## Gate 3 — Touch

- [ ] Add one TTP223 only after display-only test passes.
- [ ] Verify VCC and OUT logic level. Use 3.3 V active-HIGH only if the exact module supports it.
- [ ] Confirm active polarity, idle level, touch pulse and debounce.
- [ ] Add a second TTP223 only if the physical assembly has two touch zones.

## Gate 4 — Optional RTC and storage

- [ ] Add DS3231 on candidate I2C GPIO8/GPIO7 only after checking module supply and backup-cell circuit.
- [ ] Verify I2C address, oscillator status, clock setting and time retention.
- [ ] Add microSD only after confirming display-board slot routing, CS, voltage/logic conversion, FAT32 and shared-SPI behavior.
- [ ] Test display refresh while reading/writing SD. Do not use SD as the only copy of source or configuration.

## Gate 5 — Audio

Initial prototype: phone/headset remains the audio bridge. Do not connect the unknown amplifier.

For future standalone audio:
- [ ] Identify exact digital microphone model, interface and supply.
- [ ] Identify exact amplifier model, input topology (I2S/analog), supply and output class.
- [ ] Confirm speaker impedance and amplifier compatibility.
- [ ] Allocate exposed I2S pins after confirming the exact board revision.
- [ ] Test microphone capture and speaker playback independently before full-duplex.
- [ ] Measure noise, clipping, latency, thermal behavior and peak current.

## Gate 6 — Freeze SOUL hardware revision

- [ ] Update pin map with evidence and approval state.
- [ ] Add wiring diagram and power budget.
- [ ] Record exact module part numbers and board revision.
- [ ] Run cold-boot, display, touch, Wi-Fi, RTC/SD (if fitted) and audio tests.
- [ ] Freeze revision; record later changes as a new revision.

No gate passes merely because an equivalent HELLBOY feature worked.
