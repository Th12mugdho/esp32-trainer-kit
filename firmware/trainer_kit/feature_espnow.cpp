// Demo 5: drive the motor from the wireless joystick (see firmware/espnow_remote).
#include <WiFi.h>
#include <esp_now.h>

#include "config.h"
#include "features.h"
#include "hardware.h"

// Must match the struct in espnow_remote.ino.
struct JoyData {
  int x;     // joystick X axis, 0 to 1023
  bool btn;  // joystick button, true while pressed
};

static volatile int joyX;
static volatile bool joyButton;
static volatile uint32_t lastPacketMs;
static volatile bool gotPacket;

// Runs in the Wi-Fi task, so it only stores the values.
static void onReceive(const esp_now_recv_info_t *, const uint8_t *data, int len) {
  if (len != sizeof(JoyData)) return;
  JoyData joy;
  memcpy(&joy, data, sizeof(joy));
  joyX = joy.x;
  joyButton = joy.btn;
  lastPacketMs = millis();
  gotPacket = true;
}

static void showMacAddress() {
  oled.clearDisplay();
  oled.setCursor(0, 0);
  oled.print("Kit MAC address:");
  oled.setCursor(0, 16);
  oled.print(WiFi.macAddress());
  oled.display();
}

void featureEspNow() {
  lcdTitle("ESP-NOW Ctrl");
  gotPacket = false;

  WiFi.mode(WIFI_STA);
  while (!WiFi.STA.started()) delay(10);
  WiFi.setChannel(ESPNOW_CHANNEL);
  showMacAddress();

  if (esp_now_init() != ESP_OK) {
    lcd.setCursor(0, 1);
    lcd.print("Init failed");
    while (!waitOrBack(100)) {}
    WiFi.mode(WIFI_OFF);
    return;
  }
  esp_now_register_recv_cb(onReceive);
  motorBegin();

  while (!waitOrBack(50)) {
    const uint32_t last = lastPacketMs;  // read before millis() so the age cannot go negative
    const bool connected = gotPacket && millis() - last < REMOTE_TIMEOUT_MS;

    lcd.setCursor(0, 1);
    if (!connected) {
      motorDrive(0, true);
      lcd.print("No remote   ");
      continue;
    }
    const bool button = joyButton;
    const int speed = map(constrain(joyX, 0, 1023), 0, 1023, 0, 255);
    motorDrive(speed, button);
    lcd.printf("S:%-3d B:%d   ", speed, button);
  }

  motorEnd();
  esp_now_deinit();
  WiFi.mode(WIFI_OFF);
}
