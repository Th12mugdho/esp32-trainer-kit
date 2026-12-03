// Demo 4: output a square or triangle wave on the DAC. RIGHT switches the shape.
#include "config.h"
#include "features.h"
#include "hardware.h"

static const int SAMPLES = 128;  // one period, one OLED column per sample
static const uint32_t SAMPLE_US = 150;

static void buildWave(uint8_t *wave, bool square) {
  for (int i = 0; i < SAMPLES; i++) {
    const bool firstHalf = i < SAMPLES / 2;
    if (square) wave[i] = firstHalf ? 255 : 0;
    else wave[i] = (firstHalf ? i : SAMPLES - 1 - i) * 4;
  }
}

static void drawWave(const uint8_t *wave, bool square) {
  oled.clearDisplay();
  oled.setCursor(0, 0);
  oled.print(square ? "Square" : "Triangle");
  for (int i = 0; i < SAMPLES; i++) {
    oled.drawPixel(i, SCREEN_H - 4 - wave[i] / 6, SSD1306_WHITE);
  }
  oled.display();
}

void featureDac() {
  lcdTitle("DAC Output");
  uint8_t wave[SAMPLES];
  bool square = true;
  buildWave(wave, square);
  drawWave(wave, square);

  while (!buttonLeft.isDown()) {
    if (buttonRight.pressed()) {
      square = !square;
      buildWave(wave, square);
      drawWave(wave, square);
    }
    for (int i = 0; i < SAMPLES; i++) {
      dacWrite(DAC_PIN, wave[i]);
      delayMicroseconds(SAMPLE_US);
    }
  }
  dacWrite(DAC_PIN, 0);
}
