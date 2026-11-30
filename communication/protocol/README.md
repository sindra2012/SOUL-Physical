# Device Communication Protocol

## Status
Protocol v0 is a design baseline, not a frozen wire specification. Do not claim interoperability until schemas, authentication, transport behavior, and compatibility tests exist.

## Responsibilities
Carries semantic interaction state and device events between ESP32 and SOUL services/bridge. Transport-independent; WebSocket over Wi-Fi is the initial candidate.

## Versioning
- Version the protocol independently from firmware and SOUL Core.
- Every envelope includes `protocol_version`, `message_id`, `type`, and `sent_at` (UTC when available).
- Advertise firmware version and capabilities on connection.
- Ignore unknown optional fields; safely reject/ignore unknown message types.
- Breaking changes require a major protocol version and migration plan.
- Never silently change a field's meaning.

## Illustrative envelope
```json
{
  "protocol_version": "0.1",
  "message_id": "unique-message-id",
  "type": "interaction.state",
  "sent_at": "2026-01-01T00:00:00Z",
  "payload": {
    "state": "LISTENING",
    "emotion": "CURIOUS",
    "sequence": 42
  }
}
```
This is illustrative; production schemas must define types, limits, required fields, and validation.

## Initial message families
| Type | Direction | Purpose |
|---|---|---|
| `device.hello` | Device → Service | Firmware, protocol, board, capabilities |
| `device.heartbeat` | Both | Liveness |
| `device.status` | Device → Service | Non-sensitive status |
| `interaction.state` | Service → Device | IDLE/LISTENING/THINKING/SPEAKING |
| `character.emotion` | Service → Device | Emotion and optional intensity |
| `character.gaze` | Service → Device | Gaze direction/target |
| `touch.event` | Device → Service | Debounced touch action |
| `audio.session` | Both | Audio lifecycle metadata |
| `device.command` | Service → Device | Allowlisted action |
| `device.ack` | Device → Service | Command result |

## Ordering and safety
State-changing messages should include a monotonically increasing sequence scoped to the active session. Reject stale updates. Define reconnect behavior. Commands should be idempotent where possible and include expiry/timeouts.

## Security
Pair and authenticate devices before accepting commands. Never expose unauthenticated control endpoints. Validate message size, schema, rate, and command allowlist. Never send provider credentials to the MCU. Avoid transcripts or personal memory unless required and consented to.

## Open decisions
Encoding (JSON/binary), pairing/authentication, audio codec/framing/transport, heartbeat/reconnect policy, payload limits, and exact schemas.