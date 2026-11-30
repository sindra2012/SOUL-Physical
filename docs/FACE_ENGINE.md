# SOUL Physical — Face Engine

Status: first implementation milestone; not yet hardware-validated.

## Design contract

The face is an expressive visual endpoint. SOUL Core owns semantic intent (operational state and emotion); firmware owns deterministic rendering, interpolation, blink timing and local fallback. The renderer must not invent emotions or autonomously change conversational intent.

The display coordinate system is 320x240 landscape. Facial layout uses non-overlapping vertical bands:

| Layer | Bounds (x, y, w, h) | Purpose |
|---|---:|---|
| Left brow | 30, 27, 124, 43 | Emotion shape |
| Right brow | 166, 27, 124, 43 | Emotion shape |
| Left eye | 32, 75, 118, 100 | Eye, iris, pupil, lids |
| Right eye | 170, 75, 118, 100 | Eye, iris, pupil, lids |
| Mouth | 106, 178, 108, 59 | Viseme/expression |

The current renderer uses dirty-region redraws: it clears and redraws only eye, brow, or mouth regions whose inputs changed. It does not allocate a full-screen framebuffer and does not transfer the entire display on every animation tick. A later sprite renderer can replace individual layer drawing without changing FaceEngine's public state interface.

## State dimensions

Operational states: BOOTING, IDLE, LISTENING, THINKING, SPEAKING, INTERRUPTED, OFFLINE, ERROR, SLEEPING.

Emotions: NEUTRAL, HAPPY, AFFECTIONATE, CURIOUS, SURPRISED, CONFUSED, SAD, CONCERNED, ANGRY, SLEEPY.

Visemes: REST, A, E, O, U, MBP, FV.

State and emotion are independent. For example, SPEAKING + AFFECTIONATE is valid. All normalized numeric inputs are clamped before rendering. A nonzero sequence must increase monotonically; stale state packets are rejected. The protocol adapter converts a bounded TTL duration into a local monotonic deadline; remote UTC timestamps are never compared with the MCU clock. Expiry transitions to OFFLINE and closes the mouth.

## Rendering and timing

- No heap allocation occurs in the animation path.
- No full-screen canvas is allocated.
- Renderer uses Adafruit_GFX primitives and display-local dirty rectangles.
- Eye movement uses time-based exponential smoothing, so gaze response is less dependent on frame rate.
- Blink requests are consumed as one-shot events; scheduled blinks never alter conversational emotion.
- The initial blink cadence has bounded deterministic jitter; it does not randomize emotion.
- The initial implementation is a procedural visual prototype, not the final sprite atlas. The iris palette uses inferno red to align with SOUL's dark/red visual identity.
- Target frame cadence must be measured on the actual panel. No FPS claim is made before hardware profiling.

## Sprite asset pipeline (next visual refinement)

The chosen long-term pipeline is layered sprites plus procedural motion. Keep source artwork in lossless RGBA during authoring. Convert offline to RGB565 plus 4-bit alpha masks for runtime assets; do not decode PNG on the MCU. Store a manifest with asset ID, dimensions, pivot/anchor, palette version, pixel format and CRC32. Static assets belong in firmware Flash; large optional packs may live on SD after its electrical interface is verified. Use PSRAM only for bounded working buffers; avoid per-frame allocation.

Proposed groups: eye base/rim, sclera, iris, pupil, highlights, upper/lower lids, brow poses, mouth visemes, emotion overlays. Sprite atlas and artwork are deliberately separate from this first procedural milestone so the hardware test remains small and reproducible.

## Third-party provenance

The eye behavior audit used ElroyChenWI/esp32-robot-eyes as a reference for feature behavior (gaze, blink timing and shape interpolation). This implementation does not compile or vendor that library and does not copy its display driver or board pin configuration. The repository is available at https://github.com/ElroyChenWI/esp32-robot-eyes. Re-audit its license and source before copying any code in a future change.

## Safety / integration gate

The Face Engine and bounded JSON protocol adapter are compiled as part of the SOUL firmware source tree but are not activated by the current display bring-up main. The adapter accepts only protocol 0.1 `character.face` envelopes (512-byte maximum, nesting depth four, sequence required, 1–60 second TTL). It does not open a network connection or implement authentication. Do not flash or enable face mode until the exact ESP32-S3 board header and ST7789 module wiring have been verified and the display-only bring-up gate passes. HELLBOY source, checkpoints and firmware remain untouched.
