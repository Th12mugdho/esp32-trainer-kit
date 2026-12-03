#include "hardware.h"

#include <Wire.h>

#include "config.h"

Adafruit_SSD1306 oled(SCREEN_W, SCREEN_H, &Wire, -1);
LiquidCrystal_I2C lcd(LCD_ADDR, 16, 2);

Button buttonUp(BTN_UP), buttonDown(BTN_DOWN), buttonRight(BTN_RIGHT), buttonLeft(BTN_LEFT);

void hardwareBegin() {
  buttonUp.begin();
  buttonDown.begin();
  buttonRight.begin();
  buttonLeft.begin();

  pinMode(SR_DATA, OUTPUT);
  pinMode(SR_CLK, OUTPUT);
  pinMode(SR_LATCH, OUTPUT);
  ledBar(0);

  pinMode(ENA_PIN, OUTPUT);
  digitalWrite(ENA_PIN, LOW);

  Wire.begin(SDA_PIN, SCL_PIN);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("[BOOT] OLED buffer allocation failed");
  }
  lcd.init();
  lcd.backlight();
}

void lcdTitle(const char *title) {
  lcd.clear();
  lcd.print(title);
}

bool waitOrBack(uint32_t ms) {
  const uint32_t start = millis();
  do {
    if (buttonLeft.isDown()) return true;
    delay(10);
  } while (millis() - start < ms);
  return false;
}

void ledBar(uint8_t bits) {
  digitalWrite(SR_LATCH, LOW);
  shiftOut(SR_DATA, SR_CLK, MSBFIRST, bits);
  digitalWrite(SR_LATCH, HIGH);
}

void motorBegin() {
  pinMode(IN1_PIN, OUTPUT);
  pinMode(IN2_PIN, OUTPUT);
  ledcAttach(ENA_PIN, MOTOR_PWM_HZ, MOTOR_PWM_BITS);
}

void motorDrive(uint8_t speed, bool forward) {
  digitalWrite(IN1_PIN, forward ? HIGH : LOW);
  digitalWrite(IN2_PIN, forward ? LOW : HIGH);
  ledcWrite(ENA_PIN, speed);
}

void motorEnd() {
  ledcWrite(ENA_PIN, 0);
  ledcDetach(ENA_PIN);
  pinMode(ENA_PIN, OUTPUT);  // hold the driver disabled after PWM is released
  digitalWrite(ENA_PIN, LOW);
}
