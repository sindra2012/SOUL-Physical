#include "FaceRenderer.h"
#include <math.h>

namespace SoulFace {
namespace {
constexpr uint16_t BG = 0x0000;
constexpr uint16_t INK = 0x1804;
constexpr uint16_t RIM = 0x7BEF;
constexpr uint16_t SCLERA = 0xFFFF;
constexpr uint16_t IRIS = 0xF800;
constexpr uint16_t IRIS_DARK = 0x5000;
constexpr uint16_t HIGHLIGHT = 0xFFFF;
constexpr uint16_t ACCENT = 0xF920;
constexpr int16_t LEFT_EYE_X = 91;
constexpr int16_t RIGHT_EYE_X = 229;
constexpr int16_t EYE_Y = 119;
constexpr int16_t EYE_W = 112;
constexpr int16_t EYE_H = 88;
constexpr int16_t BROW_Y = 55;
constexpr int16_t MOUTH_Y = 183;

bool sameFloat(float a, float b) { return fabsf(a - b) < 0.012f; }
}

FaceRenderer::FaceRenderer(Adafruit_GFX& display) : gfx_(display) {}

void FaceRenderer::begin() {
  gfx_.fillScreen(BG);
  gfx_.drawRoundRect(5, 5, 310, 230, 14, 0x4000);
  initialized_ = true;
  havePrevious_ = false;
}

void FaceRenderer::clearRegion(int16_t x, int16_t y, int16_t w, int16_t h) {
  gfx_.fillRect(x, y, w, h, BG);
}

bool FaceRenderer::eyeChanged(const FaceState& a, const FaceState& b,
                              float blinkA, float blinkB) const {
  // Avoid clearing/redrawing both eye panels on every 8 ms loop.
  // Blink animation is presented in perceptual steps (~20–30 FPS).
  const float blinkDelta = fabsf(blinkA - blinkB);
  const bool blinkEndpoint = (blinkA <= 0.02f) != (blinkB <= 0.02f) ||
                             (blinkA >= 0.98f) != (blinkB >= 0.98f);
  const bool blinkFrameChanged = blinkDelta >= 0.16f || blinkEndpoint;
  return !sameFloat(a.gazeX,b.gazeX) || !sameFloat(a.gazeY,b.gazeY) ||
    a.emotion != b.emotion || !sameFloat(a.intensity,b.intensity) ||
    blinkFrameChanged;
}
bool FaceRenderer::browChanged(const FaceState& a, const FaceState& b) const {
  return a.emotion != b.emotion || !sameFloat(a.intensity,b.intensity);
}
bool FaceRenderer::mouthChanged(const FaceState& a, const FaceState& b) const {
  return a.state != b.state || a.emotion != b.emotion ||
    a.viseme != b.viseme || !sameFloat(a.mouthWeight,b.mouthWeight) ||
    !sameFloat(a.intensity,b.intensity);
}

void FaceRenderer::render(const FaceState& state, float blinkAmount) {
  if (!initialized_) begin();
  blinkAmount = clamp01(blinkAmount);
  const bool first = !havePrevious_;
  if (first || eyeChanged(previous_, state, previousBlink_, blinkAmount)) {
    clearRegion(29, 75, 124, 100);
    clearRegion(167, 75, 124, 100);
    drawEye(LEFT_EYE_X, EYE_Y, false, state, blinkAmount);
    drawEye(RIGHT_EYE_X, EYE_Y, true, state, blinkAmount);
  }
  if (first || browChanged(previous_, state)) {
    clearRegion(30, 27, 124, 43);
    clearRegion(166, 27, 124, 43);
    drawBrow(LEFT_EYE_X, false, state.emotion, state.intensity);
    drawBrow(RIGHT_EYE_X, true, state.emotion, state.intensity);
  }
  if (first || mouthChanged(previous_, state)) {
    clearRegion(106, 178, 108, 59);
    drawMouth(state);
  }
  previous_ = state;
  previousBlink_ = blinkAmount;
  havePrevious_ = true;
}

void FaceRenderer::drawEye(int16_t cx, int16_t cy, bool right,
                           const FaceState& s, float blink) {
  float openness = 1.0f - blink;
  switch (s.emotion) {
    case Emotion::Happy: openness *= 0.78f; break;
    case Emotion::Affectionate: openness *= 0.90f; break;
    case Emotion::Sad: case Emotion::Concerned: openness *= 0.84f; break;
    case Emotion::Angry: openness *= 0.70f; break;
    case Emotion::Sleepy: openness *= 0.48f; break;
    case Emotion::Surprised: openness = fminf(1.0f, openness * 1.12f); break;
    default: break;
  }
  if (s.state == OperationalState::Thinking) openness *= 0.92f;
  const int16_t h = (int16_t)(EYE_H * fmaxf(0.035f, openness));
  const int16_t top = cy - h/2;

  gfx_.fillRoundRect(cx-EYE_W/2, top, EYE_W, h, h/2, INK);
  if (h > 8) {
    gfx_.fillRoundRect(cx-EYE_W/2+3, top+3, EYE_W-6, h-6, (h-6)/2, RIM);
    gfx_.fillRoundRect(cx-EYE_W/2+6, top+6, EYE_W-12, h-12, (h-12)/2, SCLERA);
    const int16_t px = cx + (int16_t)(clampSigned(s.gazeX) * 18.0f) + (right ? 1 : 0);
    const int16_t py = cy + (int16_t)(clampSigned(s.gazeY) * 12.0f);
    const int16_t irisR = (int16_t)(h * 0.31f);
    gfx_.fillCircle(px, py, irisR+3, IRIS_DARK);
    gfx_.fillCircle(px, py, irisR, IRIS);
    gfx_.fillCircle(px, py, (int16_t)(irisR*0.57f), INK);
    gfx_.fillCircle(px-(irisR/3), py-(irisR/3), (int16_t)fmaxf(2.0f,irisR/5.0f), HIGHLIGHT);
    gfx_.fillCircle(px+(irisR/3), py+(irisR/3), 2, HIGHLIGHT);
    gfx_.drawRoundRect(cx-EYE_W/2, top, EYE_W, h, h/2, ACCENT);
  } else {
    gfx_.drawFastHLine(cx-EYE_W/2+8, cy, EYE_W-16, ACCENT);
  }
}

void FaceRenderer::drawBrow(int16_t cx, bool right, Emotion emotion, float intensity) {
  const int16_t x0 = cx - 48, x1 = cx + 48;
  int16_t y0 = BROW_Y, y1 = BROW_Y;
  switch (emotion) {
    case Emotion::Angry: y0 += 12; y1 -= 5; break;
    case Emotion::Sad: case Emotion::Concerned: y0 -= 3; y1 -= 13; break;
    case Emotion::Surprised: y0 -= 10; y1 -= 10; break;
    case Emotion::Happy: case Emotion::Affectionate: y0 -= 3; y1 -= 3; break;
    case Emotion::Confused: if (right) y0 -= 12; else y1 -= 12; break;
    case Emotion::Sleepy: y0 += 5; y1 += 5; break;
    default: break;
  }
  const int16_t thickness = 2 + (int16_t)(clamp01(intensity)*3.0f);
  const int16_t midY = (y0+y1)/2;
  for (int16_t i=0; i<thickness; ++i) {
    gfx_.drawLine(x0, y0+i, cx, midY+i, ACCENT);
    gfx_.drawLine(cx, midY+i, x1, y1+i, ACCENT);
  }
}

void FaceRenderer::drawMouth(const FaceState& s) {
  const int16_t cx = 160;
  const int16_t cy = MOUTH_Y + 24;
  float openness = clamp01(s.mouthWeight);
  if (s.state == OperationalState::Speaking && s.viseme == Viseme::Rest)
    openness = fmaxf(openness, 0.16f);
  if (s.state != OperationalState::Speaking && s.viseme == Viseme::Rest)
    openness = 0.0f;
  if (s.viseme == Viseme::MBP || s.viseme == Viseme::FV) openness *= 0.22f;

  int16_t w = 28, h = 5;
  switch (s.viseme) {
    case Viseme::A: w=48; h=(int16_t)(9+openness*31); break;
    case Viseme::E: w=66; h=(int16_t)(7+openness*17); break;
    case Viseme::O: w=(int16_t)(28+openness*14); h=(int16_t)(12+openness*27); break;
    case Viseme::U: w=(int16_t)(24+openness*10); h=(int16_t)(8+openness*20); break;
    case Viseme::MBP: w=38; h=5; break;
    case Viseme::FV: w=54; h=7; break;
    case Viseme::Rest:
      if (s.emotion == Emotion::Happy || s.emotion == Emotion::Affectionate) {
        gfx_.drawLine(cx-28,cy-2,cx-14,cy+7,ACCENT);
        gfx_.drawLine(cx-14,cy+7,cx,cy+10,ACCENT);
        gfx_.drawLine(cx,cy+10,cx+14,cy+7,ACCENT);
        gfx_.drawLine(cx+14,cy+7,cx+28,cy-2,ACCENT);
        return;
      }
      if (s.emotion == Emotion::Sad || s.emotion == Emotion::Concerned) {
        gfx_.drawLine(cx-25,cy+7,cx,cy-1,ACCENT);
        gfx_.drawLine(cx,cy-1,cx+25,cy+7,ACCENT);
        return;
      }
      if (s.emotion == Emotion::Angry) {
        gfx_.drawLine(cx-26,cy-2,cx+26,cy+4,ACCENT);
        return;
      }
      gfx_.drawFastHLine(cx-17,cy,34,ACCENT);
      return;
  }

  gfx_.fillRoundRect(cx-w/2, cy-h/2, w, h, h/2, ACCENT);
  if (h > 12) {
    gfx_.fillRoundRect(cx-w/2+3, cy-h/2+3, w-6, h-6, (h-6)/2, INK);
    if (s.viseme == Viseme::A || s.viseme == Viseme::E)
      gfx_.drawFastHLine(cx-w/3, cy-h/2+4, (2*w)/3, 0xF800);
  }
}

} // namespace SoulFace
