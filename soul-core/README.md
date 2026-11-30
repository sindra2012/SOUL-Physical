# SOUL Core

SOUL Core owns the companion's intelligence and continuity, separate from ESP32 firmware and the character renderer.

## Responsibilities
- Personality and interaction policy.
- Conversation orchestration and model/provider adapters.
- Memory interfaces and user-controlled retention/deletion policy.
- Semantic emotion and interaction-state output.
- Tool/provider routing, cancellation, timeout, and error handling.

## Portability
- Expose provider-neutral interfaces.
- Keep model-specific prompts and SDKs behind adapters.
- Do not require a specific display, MCU, or audio module.
- Do not make the phone bridge the source of truth for identity or memory.
- Version APIs consumed by the bridge and device protocol.

No provider, runtime, or memory backend has been selected in this repository foundation.