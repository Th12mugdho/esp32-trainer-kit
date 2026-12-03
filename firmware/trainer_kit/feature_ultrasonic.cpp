// Demo 2: measure distance and show it on the LED bar (closer = more LEDs).
#include "config.h"
#include "features.h"
#include "hardware.h"

static const uint32_t ECHO_TIMEOUT_US = 30000;
static const int BAR_RANGE_CM = 200;

// Returns the distance in cm, or 0 if no echo came back.
static long readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  return pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US) / 58;
}

void featureUltrasonic() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  lcdTitle("Ultrasonic");

  while (!waitOrBack(200)) {
    const long cm = readDistanceCm();
    lcd.setCursor(0, 1);
    if (cm == 0) {
      ledBar(0);
      lcd.print("No echo ");
      continue;
    }
    const int lit = map(constrain(cm, 0, BAR_RANGE_CM), 0, BAR_RANGE_CM, 8, 0);
    ledBar(0xFF << (8 - lit));
    lcd.printf("%ld cm    ", cm);
  }
  ledBar(0);
}
