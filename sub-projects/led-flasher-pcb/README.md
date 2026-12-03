# LED Flasher PCB

Two 2-layer boards designed in Altium Designer: a 555 timer that flashes three LEDs, and the 5 V supply that powers it. Designed by Md. Tasneemul Hassan for EEE383 at BRAC University.

| Power supply | LED flasher |
|---|---|
| ![3D view of the power supply board](images/power-3d.png) | ![3D view of the LED flasher board](images/flasher-3d.png) |

> **Do not fabricate these boards yet.** The layouts have wiring errors, listed under [Known issues](#known-issues).

## Specifications

| | |
|---|---|
| Board size | 2500 x 2800 mil (63.5 x 71.1 mm), rounded corners |
| Trace width | 20 mil |
| Copper pours | VCC on top, GND on bottom |
| Mounting | Four holes for M3 screws |

## How it works

**Power supply:** a bridge rectifier (D4 to D7) and smoothing capacitors feed an L7805 regulator, which outputs 5 V. A 1 A fuse protects the input.

**LED flasher:** an NE555 in astable mode switches the LEDs on and off. With R6 = 2.2 kΩ, R5 = 4.7 kΩ and C1 = 47 µF:

- Frequency = 1.44 / ((R6 + 2 × R5) × C1) ≈ 2.6 Hz
- On time = (R6 + R5) / (R6 + 2 × R5) ≈ 59%

## Known issues

These are visible when the Altium schematics are compared with the reference circuits:

1. **LED flasher: the 555 output is shorted to GND.** A wire runs straight through R1 and D1, so the LEDs cannot light. Delete that wire so that only the component pins connect.
2. **Power supply: the second input (J2) goes to GND.** It should go to the point between D6 and D7. As drawn, an AC input is shorted through D4 on every other half cycle.
3. **The boards cannot be connected to each other.** Neither has a connector for VCC and GND.
4. **Altium marks several pads and tracks in green,** which indicates design rule violations. After fixing the schematics, update both layouts and run the design rule check again.

## Schematics

| | Reference circuit | Altium schematic |
|---|---|---|
| Power supply | ![Power supply reference circuit](images/power-reference.png) | ![Power supply Altium schematic](images/power-schematic.png) |
| LED flasher | ![LED flasher reference circuit](images/flasher-reference.png) | ![LED flasher Altium schematic](images/flasher-schematic.png) |

## Layout

| Power supply | LED flasher |
|---|---|
| ![Power supply 2D layout](images/power-2d.png) | ![LED flasher 2D layout](images/flasher-2d.png) |

<details>
<summary>Design settings: trace width, dimensions, copper pours and board planning</summary>

| | Power supply | LED flasher |
|---|---|---|
| Trace width, top | ![](images/power-trace-top.png) | ![](images/flasher-trace-top.png) |
| Trace width, bottom | ![](images/power-trace-bottom.png) | ![](images/flasher-trace-bottom.png) |
| Dimensions | ![](images/power-dimensions.png) | ![](images/flasher-dimensions.png) |
| VCC pour, top | ![](images/power-pour-top.png) | ![](images/flasher-pour-top.png) |
| GND pour, bottom | ![](images/power-pour-bottom.png) | ![](images/flasher-pour-bottom.png) |
| Board planning | ![](images/power-board-planning.png) | ![](images/flasher-board-planning.png) |

</details>

<details>
<summary>Manufacturing: drill files and JLCPCB previews</summary>

| | Power supply | LED flasher |
|---|---|---|
| NC drill | ![](images/power-drill.png) | ![](images/flasher-drill.png) |
| JLCPCB | ![](images/power-jlcpcb.png) | ![](images/flasher-jlcpcb.png) |

</details>
