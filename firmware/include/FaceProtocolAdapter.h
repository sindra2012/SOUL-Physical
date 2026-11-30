#pragma once
#include <stddef.h>
#include <stdint.h>
#include "FaceEngine.h"

namespace SoulFace {

enum class FaceProtocolError : uint8_t {
  None,
  PayloadTooLarge,
  InvalidJson,
  InvalidEnvelope,
  UnsupportedVersion,
  UnsupportedType,
  InvalidPayload,
  InvalidField,
  StaleSequence
};

// Applies one bounded protocol 0.1 character.face JSON envelope.
// Parsing is transport-independent; the caller owns Wi-Fi/WebSocket I/O.
FaceProtocolError applyFaceEnvelope(
  const uint8_t* data,
  size_t length,
  uint32_t nowMs,
  FaceEngine& engine
);

} // namespace SoulFace
