#pragma once
#include <Arduino.h>

// SOUL Physical candidate map, derived from HELLBOY V4.5 reference.
// Not physically validated on the SOUL assembly yet.
namespace SoulBoardPins {
  // ST7789 SPI
  static constexpr uint8_t TFT_SCK  = 12;
  static constexpr uint8_t TFT_MOSI = 11;
  static constexpr uint8_t TFT_MISO = 13; // reserved for shared SD SPI
  static constexpr uint8_t TFT_CS   = 10;
  static constexpr uint8_t TFT_DC   = 9;
  static constexpr uint8_t TFT_RST  = 14;

  // Optional modules; intentionally unused in display-only bring-up.
  static constexpr uint8_t SD_CS       = 15;
  static constexpr uint8_t I2C_SDA     = 8;
  static constexpr uint8_t I2C_SCL     = 7;
  static constexpr uint8_t TOUCH_LEFT  = 5;
  static constexpr uint8_t TOUCH_RIGHT = 6;
  static constexpr uint8_t BUZZER      = 16;
  static constexpr uint8_t DFPLAYER_RX = 21; // ESP32 RX, receives from DFPlayer TX
  static constexpr uint8_t DFPLAYER_TX = 4;  // ESP32 TX, drives DFPlayer RX

  // GPIO17/18 are intentionally left free in SOUL; HELLBOY used them
  // for DS18B20. Consider them only after I2S and board-header review.
}
