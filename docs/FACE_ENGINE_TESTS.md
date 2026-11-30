# Face Engine Verification Plan

Status: compile-verified software prototype; physical acceptance pending.

## Compile-time checks
- PlatformIO compiles all files under firmware/src, including face rendering and protocol adapter.
- Adafruit_GFX remains the only display abstraction; no second display driver is introduced.
- No heap allocation occurs in FaceEngine or FaceRenderer animation/update paths.
- Protocol parsing is bounded to 512 bytes and nesting depth four.
- Public face state uses fixed-size fields and normalized numeric values.

## Functional checks
1. Cold start draws a stable neutral face.
2. Each operational state can be set without changing emotion.
3. Each emotion changes facial expression without changing operational state.
4. Left and right gaze offsets remain within normalized bounds.
5. Forced and scheduled blink complete a close/open cycle.
6. All seven visemes render and transition without touching eye/brow regions.
7. Stale nonzero sequence values are rejected.
8. Expired state falls back to OFFLINE and closes the mouth.
9. Invalid floats are clamped to safe normalized ranges.
10. Protocol rejects oversized, malformed, wrong-version and wrong-type envelopes.
11. Protocol rejects missing/zero sequence, invalid TTL, unknown enum values and non-finite numeric values.
12. Protocol applies partial updates without resetting unspecified face dimensions.
13. Protocol rejects stale sequence values and refreshes the local monotonic lease for accepted updates.

## Hardware checks (required)
- Confirm actual board pin labels and display module pin labels before wiring.
- Confirm display geometry, offsets, color order, inversion and reset behavior.
- Measure redraw time per region and actual sustained frame cadence.
- Confirm no visual tearing or SPI bus contention.
- Run at least 30 minutes of animation while observing heap, PSRAM and watchdog.
- Cold boot repeatedly; verify no panel corruption.

## Explicit non-claims
A successful CI compile is not proof of physical panel compatibility, correct pinout, DMA safety, frame rate, or audio synchronization. Those require bench measurements on the actual assembly.
