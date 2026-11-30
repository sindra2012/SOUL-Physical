# Contributing

## Project boundaries
- Work only in SOUL-Physical and its dedicated workspace.
- Never modify, delete, overwrite, or use HELLBOY source, frozen releases, checkpoints, archives, or build outputs as SOUL working files.
- Do not assume pinouts, drivers, or dependencies from another project.
- Never commit secrets, Wi-Fi credentials, provider keys, private audio, personal memory, or raw conversation logs.

## Before implementation
1. Read the README and relevant architecture/subsystem documents.
2. Confirm exact board and module revision.
3. Verify electrical assumptions against datasheets or measurements.
4. Define acceptance tests before changing code.
5. Keep changes scoped and reviewable.

## Firmware expectations
- Use explicit interfaces and small testable modules.
- Keep rendering and animation non-blocking.
- Validate all network input; bound queues and define overflow behavior.
- Keep credentials out of firmware and source control.
- Document persistent configuration changes and migrations.
- Do not enable production OTA until authentication, integrity, recovery, and power-loss behavior are tested.

## Commits and releases
Use clear messages such as `feat(display): add ST7789 bring-up test`. A stable release requires hardware acceptance, regression checks, recovery instructions, firmware/protocol versions, known limitations, and recorded evidence.

## Hardware safety
Never connect an unidentified module based on wire color or guessed pinout. Verify supply, logic levels, current limits, polarity, and ground reference first. Disconnect power before rewiring.