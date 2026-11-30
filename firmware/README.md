# Firmware

ESP32-S3 device firmware lives here. First code milestone: minimal, independently reproducible display bring-up.

## Planned boundaries
- `app/`: startup, lifecycle, state coordination.
- `display/`: ST7789 adapter and rendering primitives.
- `character/`: face composition and character state.
- `animation/`: non-blocking scheduler and transitions.
- `touch/`: TTP223 input abstraction and gestures.
- `connectivity/`: Wi-Fi and transport.
- `storage/`: settings and optional local storage.
- `audio/`: future audio adapters after module verification.
- `diagnostics/`: safe health/fault reporting.

These are logical boundaries; source directories will be created after framework selection.

## Framework selection gate
PlatformIO/Arduino and ESP-IDF remain candidates. Choose only after confirming the exact ESP32-S3 board, display library needs, PSRAM configuration, and OTA/rollback requirements. Do not create speculative build settings or pin assignments.