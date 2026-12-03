// Pin map and constants for the ESP32 Trainer Kit.
#pragma once

#include <Arduino.h>

// I2C bus: OLED and LCD
constexpr uint8_t SDA_PIN = 21;
constexpr uint8_t SCL_PIN = 22;
constexpr uint8_t OLED_ADDR = 0x3C;
constexpr uint8_t LCD_ADDR = 0x27;
constexpr int SCREEN_W = 128;
constexpr int SCREEN_H = 64;

// Navigation buttons (active low, internal pull-ups)
constexpr uint8_t BTN_UP = 32;
constexpr uint8_t BTN_DOWN = 33;
constexpr uint8_t BTN_RIGHT = 19;
constexpr uint8_t BTN_LEFT = 26;

// Sensors and analog
constexpr uint8_t DHT_PIN = 4;
constexpr uint8_t TRIG_PIN = 27;
constexpr uint8_t ECHO_PIN = 14;  // needs a 5 V to 3.3 V divider
constexpr uint8_t POT_PIN = 34;
constexpr uint8_t DAC_PIN = 25;

// 74HC595 shift register driving eight LEDs
constexpr uint8_t SR_DATA = 23;
constexpr uint8_t SR_CLK = 18;
constexpr uint8_t SR_LATCH = 5;

// L298N motor driver, channel A
constexpr uint8_t ENA_PIN = 12;  // strapping pin: must be low while the ESP32 boots
constexpr uint8_t IN1_PIN = 13;
constexpr uint8_t IN2_PIN = 15;
constexpr uint32_t MOTOR_PWM_HZ = 5000;
constexpr uint8_t MOTOR_PWM_BITS = 8;

// ESP-NOW: the kit and the remote must use the same channel
constexpr uint8_t ESPNOW_CHANNEL = 1;
constexpr uint32_t REMOTE_TIMEOUT_MS = 1000;  // stop the motor if the remote goes quiet
