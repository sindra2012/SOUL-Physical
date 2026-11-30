# SOUL Physical

SOUL Physical is a modular, upgradeable desktop embodiment for the SOUL AI companion. It combines a live animated character, touch interaction, two-way voice communication, and a hybrid intelligence architecture.

> **Project status:** Foundation / hardware bring-up planning. No production firmware or verified wiring map has been committed yet.

## Product direction

- **Form factor:** Desktop companion.
- **Face display:** Existing 2.4-inch SPI ST7789 display, landscape orientation.
- **Controller:** ESP32-S3-N8R2.
- **Interaction:** Full-duplex-capable voice experience (listen and speak), expressive animated face, and touch input.
- **Intelligence:** Hybrid architecture. The companion's personality, conversation, and memory belong to SOUL Core; the ESP32 handles physical presentation and device I/O.
- **Temporary audio path:** A phone/headset may initially provide microphone capture and speaker playback. The phone is an audio bridge, not the permanent home of SOUL identity or core logic.
- **Connectivity:** Wi-Fi with a versioned device protocol; WebSocket is the initial transport candidate.
- **Upgradeability:** Independently versioned firmware and protocol, documented migrations, OTA capability, configuration preservation, and a recovery/rollback strategy.

## Hardware reuse

The initial prototype may reuse available HELLBOY hardware: ESP32-S3-N8R2, ST7789 display, TTP223 touch sensor, DS3231 RTC, microSD, DFPlayer-compatible audio module, speaker, buzzer, and an existing amplifier module if its electrical characteristics are verified.

Reuse is limited to physical components. SOUL Physical must have its own repository, source tree, firmware, configuration, build outputs, and release history.

**HELLBOY protection rule:** Never modify, delete, overwrite, or repurpose files inside any HELLBOY project, frozen release, checkpoint, or archive as part of SOUL work. Do not assume pin assignments, display initialization, audio wiring, or library configuration from HELLBOY are valid for this project. Record and verify SOUL wiring independently.

## Repository map

| Path | Responsibility |
|---|---|
| `firmware/` | ESP32 application, display, animation, touch, and device services |
| `communication/` | Transport adapters and versioned device protocol |
| `soul-core/` | Personality, memory, conversation, and intelligence interfaces |
| `mobile-bridge/` | Temporary phone-based audio bridge |
| `hardware/` | Verified wiring, schematics, component identification, and enclosure |
| `docs/` | Architecture, lifecycle, security, testing, and upgrade documentation |
| `tests/` | Protocol, state-machine, and integration tests |
| `releases/` | Release notes and artifact manifests (not generated binaries by default) |

## Development principles

1. Keep the animated face and emotion engine independent from the AI provider and conversation engine.
2. Keep SOUL Core portable: changing the model/provider must not require redesigning the face firmware.
3. Treat the device protocol as a public, versioned contract between independently deployable components.
4. Never claim hardware compatibility until voltage levels, pinout, current draw, and signal behavior have been checked.
5. Preserve user settings and provide a documented recovery path for firmware updates.
6. Make interaction states and alerts legible; animation must never obscure important status or voice interaction.
7. Keep secrets, tokens, private audio, and personal memory out of source control and diagnostic logs.

## First milestone

The first milestone is a safe, reproducible display bring-up on the ESP32-S3, followed by a responsive character-face prototype. Audio hardware selection, final pin mapping, and firmware framework/library versions remain open until the physical modules are inspected.

## Documentation

- [Architecture](docs/ARCHITECTURE.md)
- [Roadmap](ROADMAP.md)
- [Protocol versioning](communication/protocol/README.md)
- [OTA and recovery strategy](docs/OTA_AND_RECOVERY.md)
- [Hardware verification](hardware/README.md)
- [Security and privacy](docs/SECURITY_AND_PRIVACY.md)
- [Development and contribution](CONTRIBUTING.md)

## License

No license has been selected yet. Until a license is added, all rights are reserved by default.