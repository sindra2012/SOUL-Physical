# SOUL Physical Roadmap

Milestones are complete only when acceptance checks and evidence are recorded.

## M0 — Engineering foundation
- [x] Create independent repository and architecture baseline.
- [ ] Select firmware framework and dependency versions.
- [ ] Record exact module revisions and verified pin map.
- [ ] Add build instructions and CI after framework selection.
Exit: clean checkout builds without HELLBOY files or settings.

## M1 — Display and board bring-up
- [ ] Confirm ESP32-S3 board, flash/PSRAM configuration, and programming method.
- [ ] Verify ST7789 variant, resolution, rotation, color order, voltage, and SPI wiring.
- [ ] Create minimal display test; check refresh, reset, and power stability.
Exit: repeatable cold-boot and reset test with documented wiring.

## M2 — Character and animation
- [ ] Layered face: eyes, pupils/gaze, eyelids, brows, mouth.
- [ ] Non-blocking animation scheduler.
- [ ] Idle, listening, thinking, speaking, sleep, and error states.
- [ ] Emotion profiles and smooth transitions.
Exit: character runs offline and remains responsive.

## M3 — Touch and device services
- [ ] Verify TTP223 output voltage and behavior before connection.
- [ ] Implement debouncing and gesture policy.
- [ ] Decide RTC and microSD requirements.
Exit: repeatable touch interaction and safe storage-fault behavior.

## M4 — Wi-Fi and protocol
- [ ] Define versioned message envelope, schema, identity, and capabilities.
- [ ] Implement reconnect, heartbeat, timeout, and bounded queues.
- [ ] Add schema/compatibility tests and authentication/pairing.
Exit: validated device/service exchange with safe incompatibility handling.

## M5 — Temporary two-way voice
- [ ] Select phone bridge platform and audio transport.
- [ ] Implement capture/playback lifecycle, mute, interruption, and permissions.
- [ ] Synchronize face states and measure latency.
Exit: repeatable end-to-end voice turn with explicit privacy controls.

## M6 — SOUL Core integration
- [ ] Provider-neutral conversation API.
- [ ] Personality and memory interfaces.
- [ ] Keep credentials outside firmware and source control.
- [ ] Map semantic response/emotion events to protocol.
Exit: provider can change without rewriting device UI/drivers.

## M7 — Enclosure and audio hardware
- [ ] Verify existing amplifier electrically before reuse.
- [ ] Design serviceable desktop enclosure with ventilation and stable base.
- [ ] Validate cable routing, speaker placement, and thermal behavior.
Exit: safe, serviceable desktop prototype.

## M8 — Upgrade and release
- [ ] Authenticated OTA, integrity verification, and recovery/rollback.
- [ ] Configuration preservation and schema migrations.
- [ ] Power-loss and first-boot failure tests.
- [ ] Automated builds, protocol tests, release notes, checksums.
Exit: failed/interrupted update has a tested recovery path.

## Versioning
Version firmware, protocol, SOUL Core, and mobile bridge independently. Use semantic versioning where practical. Compilation alone does not qualify a release as stable.