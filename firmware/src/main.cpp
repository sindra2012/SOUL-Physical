#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include "BoardPins.h"

static Adafruit_ST7789 display(
  &SPI,
  SoulBoardPins::TFT_CS,
  SoulBoardPins::TFT_DC,
  SoulBoardPins::TFT_RST
);

static void drawBringupScreen() {
  display.fillScreen(ST77XX_BLACK);

  const uint16_t bars[] = {
    ST77XX_RED, ST77XX_GREEN, ST77XX_BLUE,
    ST77XX_CYAN, ST77XX_MAGENTA, ST77XX_YELLOW
  };
  const int16_t barWidth = 320 / 6;
  for (uint8_t i = 0; i < 6; ++i) {
    const int16_t x = i * barWidth;
    const int16_t w = (i == 5) ? (320 - x) : barWidth;
    display.fillRect(x, 0, w, 34, bars[i]);
  }

  display.drawRect(2, 38, 316, 198, ST77XX_RED);
  display.setTextWrap(false);
  display.setTextSize(2);
  display.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  display.setCursor(18, 58);
  display.print("SOUL PHYSICAL");

  display.setTextSize(1);
  display.setTextColor(ST77XX_CYAN, ST77XX_BLACK);
  display.setCursor(18, 92);
  display.print("DISPLAY BRING-UP / MILESTONE 1");

  display.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  display.setCursor(18, 122);
  display.print("ESP32-S3-N8R2  |  ST7789");
  display.setCursor(18, 142);
  display.print("320 x 240 LANDSCAPE TEST");
  display.setCursor(18, 162);
  display.print("USB BENCH POWER ONLY");
  display.setCursor(18, 190);
  display.setTextColor(ST77XX_YELLOW, ST77XX_BLACK);
  display.print("TOUCH / RTC / SD / AUDIO: DISABLED");
  display.setCursor(18, 211);
  display.setTextColor(ST77XX_GREEN, ST77XX_BLACK);
  display.print("SOUL FIRMWARE - NOT HELLBOY");
}

void setup() {
  Serial.begin(115200);
  delay(250);

  Serial.println();
  Serial.println("SOUL_PHYSICAL_DISPLAY_BRINGUP");
  Serial.println("Profile: USB bench / display only");
  Serial.println("Candidate pins: SCK=12 MOSI=11 MISO=13 CS=10 DC=9 RST=14");

  SPI.begin(
    SoulBoardPins::TFT_SCK,
    SoulBoardPins::TFT_MISO,
    SoulBoardPins::TFT_MOSI
  );

  // HELLBOY used this ST7789 initialization sequence for its
  // 240x320 controller in landscape rotation. Confirm actual SOUL panel.
  display.init(240, 320);
  display.setRotation(1);
  display.invertDisplay(false);

  drawBringupScreen();
  Serial.println("DISPLAY_INIT_DONE");
}

void loop() {
  // Keep the first hardware test deterministic and non-blocking.
  delay(1000);
  Serial.println("SOUL_ALIVE");
}
