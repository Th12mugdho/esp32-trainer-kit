/*
 * ESP32 Trainer Kit - main firmware
 *
 * The OLED shows a menu and the 16x2 LCD shows the output of the running demo.
 *   UP / DOWN : move through the menu
 *   RIGHT     : start the selected demo
 *   LEFT      : go back to the menu
 *
 * Board: ESP32 Dev Kit V1, ESP32 Arduino core 3.x or newer.
 * Pins are in config.h. Wi-Fi settings go in secrets.h.
 */
#include "config.h"
#include "features.h"
#include "hardware.h"

struct Feature {
  const char *name;
  void (*run)();
};

// To add a demo: write it in its own .cpp, declare it in features.h, list it here.
// The OLED has room for five entries.
static const Feature FEATURES[] = {
  { "DHT11 + TCP", featureDhtTcp },
  { "Ultrasonic LEDs", featureUltrasonic },
  { "Motor PWM", featureMotorPwm },
  { "DAC Waveform", featureDac },
  { "ESP-NOW Joystick", featureEspNow },
};
static const int FEATURE_COUNT = sizeof(FEATURES) / sizeof(FEATURES[0]);

static int menuIndex = 0;

static void drawMenu() {
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(0, 0);
  oled.print("ESP32 TRAINER KIT");
  oled.drawLine(0, 10, SCREEN_W - 1, 10, SSD1306_WHITE);

  for (int i = 0; i < FEATURE_COUNT; i++) {
    oled.setCursor(0, 12 + i * 10);
    oled.print(i == menuIndex ? "> " : "  ");
    oled.print(FEATURES[i].name);
  }
  oled.display();
}

void setup() {
  Serial.begin(115200);
  Serial.println("[BOOT] ESP32 Trainer Kit");
  hardwareBegin();
  drawMenu();
}

void loop() {
  if (buttonUp.pressed()) {
    menuIndex = (menuIndex - 1 + FEATURE_COUNT) % FEATURE_COUNT;
    drawMenu();
  }
  if (buttonDown.pressed()) {
    menuIndex = (menuIndex + 1) % FEATURE_COUNT;
    drawMenu();
  }
  if (buttonRight.pressed()) {
    Serial.printf("[MENU] %s\n", FEATURES[menuIndex].name);
    FEATURES[menuIndex].run();
    lcd.clear();
    drawMenu();
  }
  delay(60);  // also debounces the buttons
}
