#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include "BoardPins.h"
#include "FaceEngine.h"
#include "FaceProtocolAdapter.h"

static Adafruit_ST7789 display(
  &SPI,
  SoulBoardPins::TFT_CS,
  SoulBoardPins::TFT_DC,
  SoulBoardPins::TFT_RST
);
static SoulFace::FaceRenderer faceRenderer(display);
static SoulFace::FaceEngine face(faceRenderer);

static constexpr size_t SERIAL_FRAME_CAPACITY = 513;
static char serialFrame[SERIAL_FRAME_CAPACITY];
static size_t serialFrameLength = 0;
static bool serialFrameOverflow = false;
static uint32_t bootStartedAt = 0;

struct TouchDebouncer {
  uint8_t pin;
  bool raw = false;
  bool stable = false;
  uint32_t changedAt = 0;
};
#if SOUL_TOUCH_ENABLED
static TouchDebouncer touchLeft{SoulBoardPins::TOUCH_LEFT};
static TouchDebouncer touchRight{SoulBoardPins::TOUCH_RIGHT};
#endif

static void handleFaceMessage() {
  const SoulFace::FaceProtocolError result = SoulFace::applyFaceEnvelope(
    reinterpret_cast<const uint8_t*>(serialFrame),
    serialFrameLength,
    millis(),
    face
  );
  Serial.print("FACE_PROTOCOL_RESULT=");
  Serial.println(static_cast<uint8_t>(result));
  serialFrameLength = 0;
  serialFrameOverflow = false;
}

static void pollSerialProtocol() {
  while (Serial.available() > 0) {
    const char c = static_cast<char>(Serial.read());
    if (c == '\r') continue;
    if (c == '\n') {
      if (!serialFrameOverflow && serialFrameLength > 0) handleFaceMessage();
      else {
        if (serialFrameOverflow) Serial.println("FACE_PROTOCOL_ERROR=FRAME_TOO_LARGE");
        serialFrameLength = 0;
        serialFrameOverflow = false;
      }
      continue;
    }
    if (serialFrameLength < SERIAL_FRAME_CAPACITY - 1 && !serialFrameOverflow) {
      serialFrame[serialFrameLength++] = c;
      serialFrame[serialFrameLength] = '\0';
    } else {
      serialFrameOverflow = true;
    }
  }
}

#if SOUL_TOUCH_ENABLED
static bool updateTouch(TouchDebouncer& touch, uint32_t nowMs) {
  const bool reading = digitalRead(touch.pin) == HIGH;
  if (reading != touch.raw) {
    touch.raw = reading;
    touch.changedAt = nowMs;
  }
  if (touch.stable != touch.raw && (uint32_t)(nowMs - touch.changedAt) >= 40U) {
    touch.stable = touch.raw;
    return touch.stable; // Report only a debounced press edge.
  }
  return false;
}

static void pollTouch() {
  const uint32_t now = millis();
  if (updateTouch(touchLeft, now)) {
    face.setEmotion(SoulFace::Emotion::Curious, 0.78f, now);
    face.setGaze(-0.48f, -0.08f, now);
    face.requestBlink();
    Serial.println("TOUCH_EVENT=LEFT");
  }
  if (updateTouch(touchRight, now)) {
    face.setEmotion(SoulFace::Emotion::Affectionate, 0.82f, now);
    face.setGaze(0.48f, -0.08f, now);
    face.requestBlink();
    Serial.println("TOUCH_EVENT=RIGHT");
  }
}
#endif

void setup() {
  Serial.begin(115200);
  delay(250);
  Serial.println();
  Serial.println("SOUL_PHYSICAL_FACE_ENGINE");
  Serial.println("Firmware role: expressive face peripheral; SOUL Core remains external.");
  Serial.println("Protocol: send one protocol 0.1 character.face JSON envelope per line.");

#if SOUL_TOUCH_ENABLED
  pinMode(SoulBoardPins::TOUCH_LEFT, INPUT_PULLDOWN);
  pinMode(SoulBoardPins::TOUCH_RIGHT, INPUT_PULLDOWN);
#endif

  SPI.begin(
    SoulBoardPins::TFT_SCK,
    SoulBoardPins::TFT_MISO,
    SoulBoardPins::TFT_MOSI
  );
  display.init(240, 320);
  display.setRotation(1);
  display.invertDisplay(false);

  const uint32_t now = millis();
  face.begin(now);
  face.setOperationalState(SoulFace::OperationalState::Booting, now);
  face.update(now);
  bootStartedAt = now;
#if SOUL_TOUCH_ENABLED
  touchLeft.changedAt = now;
  touchRight.changedAt = now;
#endif
  Serial.println("FACE_ENGINE_READY");
}

void loop() {
  const uint32_t now = millis();
  pollSerialProtocol();
#if SOUL_TOUCH_ENABLED
  pollTouch();
#endif

  if ((uint32_t)(now - bootStartedAt) >= 1200U &&
      face.state().state == SoulFace::OperationalState::Booting) {
    face.setOperationalState(SoulFace::OperationalState::Idle, now);
  }

  face.update(now);
  delay(8);
}
