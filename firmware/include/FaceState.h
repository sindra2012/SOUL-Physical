#pragma once
#include <Arduino.h>

namespace SoulFace {

enum class OperationalState : uint8_t {
  Booting, Idle, Listening, Thinking, Speaking, Interrupted, Offline, Error, Sleeping
};

enum class Emotion : uint8_t {
  Neutral, Happy, Affectionate, Curious, Surprised, Confused,
  Sad, Concerned, Angry, Sleepy
};

enum class Viseme : uint8_t { Rest, A, E, O, U, MBP, FV };

struct FaceState {
  OperationalState state = OperationalState::Idle;
  Emotion emotion = Emotion::Neutral;
  float intensity = 0.35f;       // Clamped to [0, 1].
  float gazeX = 0.0f;            // Normalized [-1, 1].
  float gazeY = 0.0f;            // Normalized [-1, 1].
  Viseme viseme = Viseme::Rest;
  float mouthWeight = 0.0f;      // Clamped to [0, 1].
  bool forceBlink = false;
  uint32_t sequence = 0;
  uint32_t expiresAtMs = 0;      // Zero means no local expiry.
};

inline float clamp01(float value) {
  return value < 0.0f ? 0.0f : (value > 1.0f ? 1.0f : value);
}
inline float clampSigned(float value) {
  return value < -1.0f ? -1.0f : (value > 1.0f ? 1.0f : value);
}

} // namespace SoulFace
