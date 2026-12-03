// Demo 3: set the DC motor speed with the potentiometer.
#include "config.h"
#include "features.h"
#include "hardware.h"

void featureMotorPwm() {
  lcdTitle("Motor PWM");
  motorBegin();

  while (!waitOrBack(100)) {
    const int speed = map(analogRead(POT_PIN), 0, 4095, 0, 255);
    motorDrive(speed, true);
    lcd.setCursor(0, 1);
    lcd.printf("Speed:%-3d", speed);
  }
  motorEnd();
}
