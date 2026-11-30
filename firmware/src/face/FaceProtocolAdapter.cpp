#include "FaceProtocolAdapter.h"
#include <ArduinoJson.h>
#include <math.h>
#include <string.h>

namespace SoulFace {
namespace {
constexpr size_t MAX_FACE_MESSAGE_BYTES = 512;
constexpr uint32_t MIN_TTL_MS = 1000;
constexpr uint32_t MAX_TTL_MS = 60000;

bool readFloat(JsonObjectConst object, const char* key, float& target) {
  if (!object.containsKey(key)) return true;
  JsonVariantConst value = object[key];
  if (!value.is<float>()) return false;
  const float parsed = value.as<float>();
  if (!isfinite(parsed)) return false;
  target = parsed;
  return true;
}

bool readBool(JsonObjectConst object, const char* key, bool& target) {
  if (!object.containsKey(key)) return true;
  JsonVariantConst value = object[key];
  if (!value.is<bool>()) return false;
  target = value.as<bool>();
  return true;
}

bool readState(const char* value, OperationalState& out) {
  if (!value) return false;
  if (!strcmp(value, "BOOTING")) out = OperationalState::Booting;
  else if (!strcmp(value, "IDLE")) out = OperationalState::Idle;
  else if (!strcmp(value, "LISTENING")) out = OperationalState::Listening;
  else if (!strcmp(value, "THINKING")) out = OperationalState::Thinking;
  else if (!strcmp(value, "SPEAKING")) out = OperationalState::Speaking;
  else if (!strcmp(value, "INTERRUPTED")) out = OperationalState::Interrupted;
  else if (!strcmp(value, "OFFLINE")) out = OperationalState::Offline;
  else if (!strcmp(value, "ERROR")) out = OperationalState::Error;
  else if (!strcmp(value, "SLEEPING")) out = OperationalState::Sleeping;
  else return false;
  return true;
}

bool readEmotion(const char* value, Emotion& out) {
  if (!value) return false;
  if (!strcmp(value, "NEUTRAL")) out = Emotion::Neutral;
  else if (!strcmp(value, "HAPPY")) out = Emotion::Happy;
  else if (!strcmp(value, "AFFECTIONATE")) out = Emotion::Affectionate;
  else if (!strcmp(value, "CURIOUS")) out = Emotion::Curious;
  else if (!strcmp(value, "SURPRISED")) out = Emotion::Surprised;
  else if (!strcmp(value, "CONFUSED")) out = Emotion::Confused;
  else if (!strcmp(value, "SAD")) out = Emotion::Sad;
  else if (!strcmp(value, "CONCERNED")) out = Emotion::Concerned;
  else if (!strcmp(value, "ANGRY")) out = Emotion::Angry;
  else if (!strcmp(value, "SLEEPY")) out = Emotion::Sleepy;
  else return false;
  return true;
}

bool readViseme(const char* value, Viseme& out) {
  if (!value) return false;
  if (!strcmp(value, "REST")) out = Viseme::Rest;
  else if (!strcmp(value, "A")) out = Viseme::A;
  else if (!strcmp(value, "E")) out = Viseme::E;
  else if (!strcmp(value, "O")) out = Viseme::O;
  else if (!strcmp(value, "U")) out = Viseme::U;
  else if (!strcmp(value, "MBP")) out = Viseme::MBP;
  else if (!strcmp(value, "FV")) out = Viseme::FV;
  else return false;
  return true;
}
} // namespace

FaceProtocolError applyFaceEnvelope(
  const uint8_t* data,
  size_t length,
  uint32_t nowMs,
  FaceEngine& engine
) {
  if (!data || length == 0) return FaceProtocolError::InvalidEnvelope;
  if (length > MAX_FACE_MESSAGE_BYTES) return FaceProtocolError::PayloadTooLarge;

  JsonDocument document;
  const DeserializationError parseError = deserializeJson(
    document, data, length, DeserializationOption::NestingLimit(4)
  );
  if (parseError) return FaceProtocolError::InvalidJson;

  const JsonObjectConst root = document.as<JsonObjectConst>();
  if (root.isNull()) return FaceProtocolError::InvalidEnvelope;

  const char* version = root["protocol_version"].as<const char*>();
  const char* messageId = root["message_id"].as<const char*>();
  const char* type = root["type"].as<const char*>();
  if (!version || !messageId || !type || messageId[0] == '\0' ||
      strlen(messageId) > 64) return FaceProtocolError::InvalidEnvelope;
  if (strcmp(version, "0.1") != 0) return FaceProtocolError::UnsupportedVersion;
  if (strcmp(type, "character.face") != 0) return FaceProtocolError::UnsupportedType;

  const JsonObjectConst payload = root["payload"].as<JsonObjectConst>();
  if (payload.isNull()) return FaceProtocolError::InvalidPayload;

  if (!payload["sequence"].is<uint32_t>()) return FaceProtocolError::InvalidField;
  const uint32_t sequence = payload["sequence"].as<uint32_t>();
  if (sequence == 0) return FaceProtocolError::InvalidField;

  if (!payload["ttl_ms"].is<uint32_t>()) return FaceProtocolError::InvalidField;
  const uint32_t ttlMs = payload["ttl_ms"].as<uint32_t>();
  if (ttlMs < MIN_TTL_MS || ttlMs > MAX_TTL_MS)
    return FaceProtocolError::InvalidField;

  FaceState next = engine.state();
  next.sequence = sequence;
  next.expiresAtMs = nowMs + ttlMs;
  next.forceBlink = false;

  if (payload.containsKey("state")) {
    OperationalState parsed;
    if (!readState(payload["state"].as<const char*>(), parsed))
      return FaceProtocolError::InvalidField;
    next.state = parsed;
  }
  if (payload.containsKey("emotion")) {
    Emotion parsed;
    if (!readEmotion(payload["emotion"].as<const char*>(), parsed))
      return FaceProtocolError::InvalidField;
    next.emotion = parsed;
  }
  if (payload.containsKey("viseme")) {
    Viseme parsed;
    if (!readViseme(payload["viseme"].as<const char*>(), parsed))
      return FaceProtocolError::InvalidField;
    next.viseme = parsed;
  }
  if (!readFloat(payload, "intensity", next.intensity) ||
      !readFloat(payload, "gaze_x", next.gazeX) ||
      !readFloat(payload, "gaze_y", next.gazeY) ||
      !readFloat(payload, "mouth_weight", next.mouthWeight) ||
      !readBool(payload, "force_blink", next.forceBlink))
    return FaceProtocolError::InvalidField;

  if (!engine.setState(next, nowMs)) return FaceProtocolError::StaleSequence;
  return FaceProtocolError::None;
}

} // namespace SoulFace
