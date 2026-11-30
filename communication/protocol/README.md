# Device Communication Protocol

## Status
Protocol **0.1** is the first implementable face-state contract. It is transport-independent; WebSocket over authenticated Wi-Fi remains the initial transport candidate. This is not yet a complete production protocol: pairing, authentication, heartbeat policy, reconnect behavior and audio framing remain open.

## Envelope
Every message uses:
- `protocol_version`: exact semantic protocol version string.
- `message_id`: non-empty unique identifier, maximum 64 UTF-8 bytes.
- `type`: message family.
- `sent_at`: optional UTC timestamp for diagnostics; never used as the MCU monotonic clock.
- `payload`: bounded message-specific object.

Unknown optional payload fields are ignored. Unknown message types and unsupported protocol versions are rejected. Breaking field meaning or structure requires a new major version.

## Implemented face message

Direction: SOUL Core / bridge → ESP32.

Type: `character.face`.

The ESP32 implementation currently accepts a JSON envelope up to 512 bytes, with nesting limited to four levels. The payload requires:
- `sequence`: unsigned 32-bit integer, nonzero and monotonically increasing within the active session.
- `ttl_ms`: unsigned integer from 1,000 to 60,000. The receiver converts this duration into a local `millis()` deadline; remote wall-clock time is never compared with the MCU clock.

Optional fields patch the current face state:
- `state`: BOOTING, IDLE, LISTENING, THINKING, SPEAKING, INTERRUPTED, OFFLINE, ERROR, SLEEPING.
- `emotion`: NEUTRAL, HAPPY, AFFECTIONATE, CURIOUS, SURPRISED, CONFUSED, SAD, CONCERNED, ANGRY, SLEEPY.
- `intensity`, `gaze_x`, `gaze_y`, `mouth_weight`: finite numbers; firmware clamps normalized values to their supported ranges.
- `viseme`: REST, A, E, O, U, MBP, FV.
- `force_blink`: boolean.

A missing optional field leaves its previous value unchanged. A new valid sequence refreshes the lease. If the lease expires, the firmware enters OFFLINE and closes the mouth. A stale sequence is rejected. The sequence counter must be reset only when a new authenticated session is established; session identity and reset handshake are not yet implemented.

Example:

```json
{
  "protocol_version": "0.1",
  "message_id": "face-000042",
  "type": "character.face",
  "sent_at": "2026-11-30T10:00:00Z",
  "payload": {
    "sequence": 42,
    "ttl_ms": 15000,
    "state": "SPEAKING",
    "emotion": "AFFECTIONATE",
    "intensity": 0.72,
    "gaze_x": 0.15,
    "gaze_y": -0.08,
    "viseme": "A",
    "mouth_weight": 0.8
  }
}
```

The example is a schema illustration; it does not imply that a network transport or SOUL Core sender is already connected.

## Initial message families
| Type | Direction | Purpose |
|---|---|---|
| `device.hello` | Device → Service | Firmware, protocol, board, capabilities |
| `device.heartbeat` | Both | Liveness |
| `device.status` | Device → Service | Non-sensitive status |
| `character.face` | Service → Device | Sequenced face state, emotion, gaze and viseme |
| `touch.event` | Device → Service | Debounced touch action |
| `audio.session` | Both | Audio lifecycle metadata |
| `device.command` | Service → Device | Allowlisted action |
| `device.ack` | Device → Service | Command result |

## Ordering and safety
State-changing messages are sequenced within the active authenticated session. Reject stale updates. All payloads are size-limited and validated before applying. Commands must be allowlisted and idempotent where possible. Network parsing must not block the animation loop.

## Security
Pair and authenticate devices before accepting commands. Never expose unauthenticated control endpoints. Validate message size, schema, rate and command allowlist. Never send provider credentials to the MCU. Avoid transcripts or personal memory unless required and consented to.

## Not implemented yet
- WebSocket transport, TLS/authentication and device pairing.
- Session establishment and sequence reset handshake.
- Heartbeat/reconnect policy and service-side sender.
- Audio codec, framing, streaming and lip-sync transport.
- Full production JSON schemas and compatibility test suite.
