/*
 * ESP32 Trainer Kit - wireless joystick remote
 *
 * Reads a joystick and sends it to the kit over ESP-NOW 20 times a second.
 *
 * Board: NodeMCU ESP8266 (ESP8266 Arduino core 3.x)
 * Wiring: VRx -> A0, SW -> D5, + -> 3V3, GND -> GND
 */
#include <ESP8266WiFi.h>
#include <espnow.h>
#include <user_interface.h>

// The default is broadcast, which reaches every kit in range. To control one kit only,
// enter the MAC address it shows on the OLED in the "ESP-NOW Joystick" demo.
uint8_t kitMac[] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };

const uint8_t ESPNOW_CHANNEL = 1;  // same as config.h in the kit firmware
const uint8_t BUTTON_PIN = D5;

// Must match the struct in feature_espnow.cpp.
struct JoyData {
  int x;     // joystick X axis, 0 to 1023
  bool btn;  // joystick button, true while pressed
};

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  wifi_set_channel(ESPNOW_CHANNEL);

  if (esp_now_init() != 0) {
    Serial.println("ESP-NOW init failed, restarting");
    delay(1000);
    ESP.restart();
  }
  esp_now_set_self_role(ESP_NOW_ROLE_CONTROLLER);
  esp_now_add_peer(kitMac, ESP_NOW_ROLE_SLAVE, ESPNOW_CHANNEL, NULL, 0);
}

void loop() {
  JoyData joy = {};
  joy.x = analogRead(A0);
  joy.btn = digitalRead(BUTTON_PIN) == LOW;
  esp_now_send(kitMac, (uint8_t *)&joy, sizeof(joy));
  delay(50);
}
