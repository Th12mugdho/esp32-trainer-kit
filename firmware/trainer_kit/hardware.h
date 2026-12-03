// Hardware shared by the menu and the demos.
#pragma once

#include <Adafruit_SSD1306.h>
#include <LiquidCrystal_I2C.h>

extern Adafruit_SSD1306 oled;
extern LiquidCrystal_I2C lcd;

// Reports each press once, however long the button is held.
class Button {
public:
  explicit Button(uint8_t pin) : pin_(pin) {}
  void begin() { pinMode(pin_, INPUT_PULLUP); }
  bool isDown() const { return digitalRead(pin_) == LOW; }
  bool pressed() {
    const bool down = isDown();
    const bool isNewPress = down && !wasDown_;
    wasDown_ = down;
    return isNewPress;
  }

private:
  uint8_t pin_;
  bool wasDown_ = false;
};

extern Button buttonUp, buttonDown, buttonRight, buttonLeft;

void hardwareBegin();

// Clears the LCD and writes the demo name on the first row.
void lcdTitle(const char *title);

// Waits up to `ms`. Returns true as soon as LEFT (back) is held.
bool waitOrBack(uint32_t ms);

// Writes one byte to the 74HC595 LED bar.
void ledBar(uint8_t bits);

void motorBegin();
void motorDrive(uint8_t speed, bool forward);
void motorEnd();
