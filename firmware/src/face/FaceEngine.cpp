#include "FaceEngine.h"
#include <math.h>

namespace SoulFace {

FaceEngine::FaceEngine(FaceRenderer& renderer) : renderer_(renderer) {}

float FaceEngine::approach(float current, float target, float amount) {
  return current + (target-current)*clamp01(amount);
}

void FaceEngine::scheduleNextBlink(uint32_t nowMs) {
  const uint32_t jitter = ((nowMs * 1103515245UL + 12345UL) >> 16) % 1700UL;
  nextBlinkMs_ = nowMs + 2800UL + jitter;
}

void FaceEngine::begin(uint32_t nowMs) {
  renderer_.begin();
  lastUpdateMs_ = nowMs;
  scheduleNextBlink(nowMs);
  begun_ = true;
  renderer_.render(state_, 0.0f);
}

bool FaceEngine::setState(const FaceState& next, uint32_t nowMs) {
  if (next.sequence != 0 && next.sequence <= lastSequence_) return false;

  const bool forceBlink = next.forceBlink;
  state_ = next;
  state_.forceBlink = false; // One-shot event: consume it exactly once.
  state_.intensity = clamp01(state_.intensity);
  targetGazeX_ = clampSigned(state_.gazeX);
  targetGazeY_ = clampSigned(state_.gazeY);
  // Preserve the requested gaze in state_. Partial protocol updates must not
  // replace it with the currently interpolated gaze position.
  state_.mouthWeight = clamp01(state_.mouthWeight);

  if (next.sequence != 0) lastSequence_ = next.sequence;
  if (forceBlink) blinkRequested_ = true;
  (void)nowMs;
  return true;
}

void FaceEngine::setOperationalState(OperationalState state, uint32_t nowMs) {
  FaceState next = state_;
  next.state = state; next.sequence = 0;
  setState(next, nowMs);
}
void FaceEngine::setEmotion(Emotion emotion, float intensity, uint32_t nowMs) {
  FaceState next = state_;
  next.emotion = emotion; next.intensity = intensity; next.sequence = 0;
  setState(next, nowMs);
}
void FaceEngine::setGaze(float x, float y, uint32_t nowMs) {
  FaceState next = state_;
  next.gazeX = x; next.gazeY = y; next.sequence = 0;
  setState(next, nowMs);
}
void FaceEngine::setViseme(Viseme viseme, float weight, uint32_t nowMs) {
  FaceState next = state_;
  next.viseme = viseme; next.mouthWeight = weight; next.sequence = 0;
  setState(next, nowMs);
}
void FaceEngine::requestBlink() { blinkRequested_ = true; }

void FaceEngine::update(uint32_t nowMs) {
  if (!begun_) begin(nowMs);
  uint32_t elapsed = nowMs - lastUpdateMs_;
  if (elapsed > 100U) elapsed = 100U;
  lastUpdateMs_ = nowMs;

  if (state_.expiresAtMs != 0 && (int32_t)(nowMs-state_.expiresAtMs) >= 0) {
    state_.state = OperationalState::Offline;
    state_.viseme = Viseme::Rest;
    state_.mouthWeight = 0.0f;
    state_.expiresAtMs = 0;
  }

  // Time-based smoothing keeps gaze response consistent across frame rates.
  const float blend = 1.0f - expf(-(float)elapsed / 85.0f);
  gazeXCurrent_ = approach(gazeXCurrent_, targetGazeX_, blend);
  gazeYCurrent_ = approach(gazeYCurrent_, targetGazeY_, blend);
  FaceState frameState = state_;
  frameState.gazeX = gazeXCurrent_;
  frameState.gazeY = gazeYCurrent_;

  const bool startBlink = blinkRequested_ || (int32_t)(nowMs-nextBlinkMs_) >= 0;
  if (startBlink && blink_ <= 0.001f) {
    blinkRequested_ = false;
    blink_ = 0.01f;
    scheduleNextBlink(nowMs);
  } else if (blink_ > 0.0f) {
    blink_ += (float)elapsed / 110.0f;
    if (blink_ >= 2.0f) blink_ = 0.0f;
  }
  const float blinkAmount = blink_ <= 1.0f ? blink_ : 2.0f-blink_;
  renderer_.render(frameState, clamp01(blinkAmount));
}

} // namespace SoulFace
