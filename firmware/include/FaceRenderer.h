#pragma once
#include <Adafruit_GFX.h>
#include "FaceState.h"

namespace SoulFace {

class FaceRenderer {
public:
  explicit FaceRenderer(Adafruit_GFX& display);
  void begin();
  void render(const FaceState& state, float blinkAmount);

private:
  Adafruit_GFX& gfx_;
  bool initialized_ = false;
  FaceState previous_{};
  float previousBlink_ = -1.0f;
  bool havePrevious_ = false;

  void drawEye(int16_t cx, int16_t cy, bool right, const FaceState& state, float blink);
  void drawBrow(int16_t cx, bool right, Emotion emotion, float intensity);
  void drawMouth(const FaceState& state);
  void clearRegion(int16_t x, int16_t y, int16_t w, int16_t h);
  bool eyeChanged(const FaceState& a, const FaceState& b, float blinkA, float blinkB) const;
  bool browChanged(const FaceState& a, const FaceState& b) const;
  bool mouthChanged(const FaceState& a, const FaceState& b) const;
};

} // namespace SoulFace
