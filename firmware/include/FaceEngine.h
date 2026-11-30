#pragma once
#include <Arduino.h>
#include "FaceRenderer.h"

namespace SoulFace {

class FaceEngine {
public:
  explicit FaceEngine(FaceRenderer& renderer);
  void begin(uint32_t nowMs);
  bool setState(const FaceState& next, uint32_t nowMs);
  void setOperationalState(OperationalState state, uint32_t nowMs);
  void setEmotion(Emotion emotion, float intensity, uint32_t nowMs);
  void setGaze(float x, float y, uint32_t nowMs);
  void setViseme(Viseme viseme, float weight, uint32_t nowMs);
  void requestBlink();
  void update(uint32_t nowMs);
  const FaceState& state() const { return state_; }

private:
  FaceRenderer& renderer_;
  FaceState state_{};
  float blink_ = 0.0f;
  float gazeXCurrent_ = 0.0f;
  float gazeYCurrent_ = 0.0f;
  float targetGazeX_ = 0.0f;
  float targetGazeY_ = 0.0f;
  uint32_t lastUpdateMs_ = 0;
  uint32_t nextBlinkMs_ = 0;
  uint32_t lastSequence_ = 0;
  bool blinkRequested_ = false;
  bool begun_ = false;

  static float approach(float current, float target, float amount);
  void scheduleNextBlink(uint32_t nowMs);
};

} // namespace SoulFace
