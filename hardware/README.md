# Hardware

The prototype is built on veroboard. The custom PCB below was designed for the same circuit but not used in the prototype.

## Pin map

| ESP32 pin | Connected to |
|---|---|
| 21, 22 | I2C SDA and SCL: OLED (0x3C) and LCD (0x27) |
| 32, 33, 19, 26 | Buttons UP, DOWN, RIGHT, LEFT (to GND) |
| 4 | DHT11 data |
| 27, 14 | Ultrasonic sensor TRIG and ECHO |
| 34 | Potentiometer |
| 25 | DAC output |
| 23, 18, 5 | 74HC595 data, clock, latch |
| 12, 13, 15 | L298N ENA, IN1, IN2 |

The firmware keeps these in [config.h](../firmware/trainer_kit/config.h).

## Wiring notes

- **Ultrasonic ECHO is a 5 V signal.** The ESP32 accepts only 3.3 V, so put a voltage divider on this line, such as 1 kΩ in series and 2 kΩ to GND. The schematic below does not show one.
- **Remove the ENA jumper on the L298N.** It ties ENA to 5 V, which would reach GPIO 12. That pin must also be low at power-up or the ESP32 will not boot.
- **Motor noise can disturb sensor readings.** Power the motor from the battery, not the ESP32, and connect all grounds together.

## Schematic

![Schematic of the trainer kit](../images/schematic.png)

The schematic also has a 4x4 keypad, an SD card module and a buzzer. The current firmware does not use the keypad or the SD card.

## Power

Three 18650 cells supply the 12 V rail for the motor. Two buck converters provide 5 V and 3.3 V.

![Power flow from the batteries to each component](../images/power-flow.jpg)

## PCB

![3D view of the PCB](../images/pcb-3d.png)

| Top layer | Bottom layer |
|---|---|
| ![PCB top layer](../images/pcb-2d-top.png) | ![PCB bottom layer](../images/pcb-2d-bottom.png) |

<details>
<summary>JLCPCB previews</summary>

| Top | Bottom |
|---|---|
| ![JLCPCB 2D preview, top](../images/jlcpcb-2d-top.png) | ![JLCPCB 2D preview, bottom](../images/jlcpcb-2d-bottom.png) |
| ![JLCPCB 3D preview, top](../images/jlcpcb-3d-top.png) | ![JLCPCB 3D preview, bottom](../images/jlcpcb-3d-bottom.png) |

</details>

## Parts

[bom.csv](bom.csv) lists every part with its price and supplier. The total is about BDT 6,630.
