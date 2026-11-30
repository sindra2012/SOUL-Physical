# SOUL Physical — System Architecture

## Goals
SOUL Physical is a physical endpoint for SOUL, not a chatbot trapped inside a microcontroller. Intelligence, voice transport, device control, and visual expression evolve independently.

## Components
- **SOUL Core:** personality, conversation orchestration, memory policy, provider selection, and high-level decisions. Portable across phone, computer, or cloud deployments.
- **Voice gateway / mobile bridge:** initially uses a phone for microphone capture and headset/speaker playback. It transports audio and events; it is not the canonical home of personality or long-term memory.
- **Device firmware (ESP32-S3):** display rendering, character animation, touch input, local state, connectivity, and safe local behavior.
- **Character/emotion engine:** maps semantic states and emotions to eyes, gaze, eyelids, brows, mouth, and animation. It remains responsive while network requests are pending.
- **Hardware abstraction:** isolates display, touch, storage, RTC, and audio drivers. Wiring assumptions are verified and documented per build.

## Topology
```text
Mic / Headset <-> Phone Audio Bridge <-> SOUL Core
                         |
                      Wi-Fi
                         |
                 Versioned Protocol
                         |
                      ESP32-S3
                  /      |      \
             Character  Touch  Services
                  |
              ST7789 LCD
```

The topology may change; interfaces should remain stable where practical.

## Interaction state model
Initial states: `BOOTING`, `IDLE`, `LISTENING`, `THINKING`, `SPEAKING`, `INTERRUPTED`, `OFFLINE`, `ERROR`, `SLEEPING`.

Emotion is a separate dimension (e.g. neutral, happy, curious, surprised, confused, concerned, sad, affectionate). State describes what SOUL is doing; emotion describes expressive tone.

State updates should be sequenced and stale updates rejected. Network/storage operations must not freeze animation or touch handling.

## Hardware candidates
ESP32-S3-N8R2; 2.4-inch SPI ST7789 landscape display; TTP223; DS3231; microSD; DFPlayer-compatible module and speaker; buzzer; existing amplifier pending identification.

**No GPIO assignments are approved.** Verify board/module revision, supply and logic voltages, current, pinout, and grounding. Never copy HELLBOY pin mappings without independent verification.

## Resilience
- Core unreachable: show offline state; local UI remains responsive.
- Audio bridge disconnected: do not claim to be listening or speaking.
- Storage failure: continue safely without blocking UI.
- Unsynchronized clock: mark time unsynchronized.
- Update failure: use documented recovery while preserving configuration.

## Open decisions
Firmware framework, exact GPIO map, transport authentication, audio codec/transport, display driver/library versions, and amplifier compatibility.