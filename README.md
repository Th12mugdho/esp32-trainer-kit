# ESP32 Trainer Kit for IoT and Embedded Systems

A single board for learning embedded systems hands-on. It combines an ESP32 with sensors, a motor driver, two displays and wireless control. You pick a demo from a menu on the OLED using four buttons, and the LCD shows its live output.

![The trainer kit prototype with its parts labelled](images/prototype.jpg)

## Demos

| Menu entry | What it does | What it teaches |
|---|---|---|
| DHT11 + TCP | Reads temperature and humidity and sends them to a computer over Wi-Fi | Digital sensors, TCP sockets |
| Ultrasonic LEDs | Measures distance and shows it on eight LEDs | Pulse timing, shift registers |
| Motor PWM | Sets the motor speed with a potentiometer | ADC, PWM, H-bridge drivers |
| DAC Waveform | Outputs a square or triangle wave | Digital-to-analog conversion |
| ESP-NOW Joystick | Drives the motor from a wireless joystick | Peer-to-peer wireless |

**Controls:** UP and DOWN move through the menu, RIGHT starts a demo, and LEFT returns to the menu. In the DAC demo, RIGHT also switches the waveform.

<p>
  <img src="images/oled-menu.jpg" alt="The demo menu on the OLED" height="320">
  <img src="images/espnow-remote.jpg" alt="The wireless joystick remote on a breadboard" height="320">
</p>

## Repository layout

| Folder | Contents |
|---|---|
| [firmware/trainer_kit](firmware/trainer_kit) | Main ESP32 firmware, one file per demo |
| [firmware/espnow_remote](firmware/espnow_remote) | ESP8266 firmware for the wireless joystick |
| [firmware/original_sketch](firmware/original_sketch) | The first single-file version of the firmware |
| [tools](tools) | Python script that receives the sensor readings |
| [hardware](hardware) | Pin map, schematic, PCB, power and parts list |
| [sub-projects/led-flasher-pcb](sub-projects/led-flasher-pcb) | A separate PCB design project: a 555 LED flasher and its power supply |

## Getting started

### 1. Set up the Arduino IDE

Install the **esp32** boards package by Espressif (version 3.0 or newer) from the Boards Manager. Then install these from the Library Manager, accepting any dependencies:

- Adafruit SSD1306
- DHT sensor library (Adafruit)
- LiquidCrystal I2C (Frank de Brabander)

### 2. Upload the firmware

1. Open `firmware/trainer_kit/trainer_kit.ino`.
2. For the Wi-Fi demo, copy `secrets.example.h` to `secrets.h` and enter your network name, password and computer's IP address. Git ignores `secrets.h`.
3. Select the board **DOIT ESP32 DEVKIT V1** and upload.

Building your own kit? Read the [wiring notes](hardware/README.md#wiring-notes) before you power it.

### 3. Receive sensor readings (optional)

Run this on the computer whose IP address is in `secrets.h`, then start the **DHT11 + TCP** demo:

```
python tools/tcp_server.py
```

Readings are printed and saved to `readings.csv`.

### 4. Set up the wireless joystick (optional)

Install the **esp8266** boards package and upload `firmware/espnow_remote/espnow_remote.ino` to a NodeMCU. The joystick wiring is at the top of that file.

The remote broadcasts to every kit in range. To control just one, enter the MAC address that kit shows on its OLED during the **ESP-NOW Joystick** demo.

## Adding a demo

1. Write it as a function in a new `.cpp` file in `firmware/trainer_kit`, and return when `waitOrBack()` is true.
2. Declare the function in `features.h`.
3. Add it to the `FEATURES` list in `trainer_kit.ino`.

## Team

Built by Group 1 for EEE383 at BRAC University, Fall 2025.

| Area | Members |
|---|---|
| Project manager | Mehzabin Mahmud |
| UI/UX | Farhat Imtiaz Bhuiyan, Fahad Bin Hossain |
| Power | Rupkotha Tasnim Prioty, Noushin Anjum Nishi |
| Controller | Shadid Al Akib, Rajia Sultana Sujan |
| Communication | Shadid Al Akib, Rohon Saha, Md. Tasneemul Hassan |
| Structure and integration | Shadid Al Akib, Rafiul Islam Riad |
