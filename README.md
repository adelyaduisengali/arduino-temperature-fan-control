# Arduino Temperature-Based Fan Control

An Arduino system that automatically controls a DC fan based on temperature.
A TMP36 sensor measures the temperature, and an L293D motor driver controls the
fan speed with PWM. The target temperature (setpoint) is adjustable with a
potentiometer, three LEDs show the system status, and a fail-safe mode protects
the system if the sensor fails.

Built and simulated in Autodesk Tinkercad as an Electronics project
at Astana IT University.

🔗 **Interactive simulation:** https://www.tinkercad.com/things/aUnJ9qgaSU9-temperature-fan-control

## Features
- **Adjustable setpoint** – a potentiometer sets the target temperature (20–35 °C)
- **Hysteresis** – the fan turns on above the setpoint and off only 2 °C below it,
  which prevents rapid on/off switching
- **Proportional control** – fan speed increases smoothly with temperature
- **Moving-average filter** – averages the last 10 readings to reduce sensor noise
- **Fail-safe mode** – detects a broken or disconnected sensor and runs the fan at 100 %
- **LED status indication**
  - 🟢 Green – normal, fan off
  - 🟡 Yellow – fan running
  - 🔴 Red (steady) – overheat (setpoint + 10 °C)
  - 🔴 Red (blinking) – sensor fault
- **Serial monitoring** – temperature, setpoint, fan state and speed

## Related work
Before improving this system, I reviewed six published projects and papers on
temperature-based fan control and looked for recurring weaknesses:

| Common weakness | Seen in | Solution in this project |
|---|---|---|
| No hysteresis: fan toggles on/off near the threshold | most projects | 2 °C hysteresis |
| Step-based speed (3–4 fixed levels) | [IJIRT 2019](https://www.academia.edu/145366974/Temperature_Based_Speed_Control_of_Fan_Using_Arduino) | Proportional speed control |
| Thresholds hard-coded in the program | most projects | Adjustable setpoint (potentiometer) |
| No filtering of analog sensor noise | [GitHub example](https://github.com/Sandhya1643/Temperature-controlled-fan-using-arduino) | Moving-average filter (10 samples) |
| L293D Enable tied to 5 V, so PWM speed control does not work | [Instructables](https://www.instructables.com/Automatic-temperature-controlled-table-fan-Arduino/) | Enable pin driven by PWM (pin ~9) |
| Motor powered from Arduino 5 V / USB | [Instructables ME208](https://www.instructables.com/Temperature-Controlled-Fan-5) | Separate 9 V supply via L293D, common ground |
| Motor stalls at low PWM duty | not handled | Minimum PWM of 100/255 |
| **No sensor fault detection** | **none of the reviewed projects** | **Fail-safe mode** |

## Fail-safe: sensor fault detection
None of the reviewed projects checks whether the temperature sensor is working.
If the TMP36 wire disconnects, the Arduino reads an unrealistic value
(for example −50 °C) and would switch the fan **off**, so the system could overheat.

This project detects readings outside the valid range (−30…110 °C) and switches
to a **fail-safe mode**:
- the fan runs at 100 % (the safest state)
- the red LED blinks
- `SENSOR FAULT!` is printed to the Serial Monitor
- the fault state changes only after 5 consecutive readings, so noise near
  the limit does not cause false alarms

The check uses the raw reading, so the moving-average filter does not hide or delay the fault.

![Sensor fault](serial-fault.jpg)

## What I did beyond the original tutorial
The project was inspired by a TechKnowLab tutorial with step-based fan speed.
I extended it with:
- an adjustable setpoint instead of fixed thresholds
- hysteresis and proportional speed control instead of 4 fixed speed steps
- a moving-average filter
- LED status indication and serial monitoring
- sensor fault detection with a fail-safe mode
- debugging the circuit: fixed a wrong PWM pin connection, incorrect resistor
  values (220 kΩ → 220 Ω) and a sensor wire accidentally connected to a power rail

## Components
Arduino Uno · TMP36 temperature sensor · L293D motor driver · DC motor (fan) ·
9 V battery · 10 kΩ potentiometer · 3 LEDs (green, yellow, red) ·
3 × 220 Ω resistors · 2 breadboards

## Wiring
| Component | Arduino pin |
|---|---|
| TMP36 output | A0 |
| Potentiometer (wiper) | A1 |
| L293D Enable 1 (fan speed, PWM) | ~9 |
| Green LED | 4 |
| Yellow LED | ~5 |
| Red LED | ~6 |

The Arduino GND and the battery negative terminal share a common ground.

## Demo
**Circuit (Tinkercad):**

![Circuit](circuit.jpg)

**Schematic:**

![Schematic](schematic.png)

**Serial Monitor output (normal operation):**

![Serial Monitor](serial-monitor.jpg)

## Code
See [`fan_control.ino`](fan_control.ino).

## Skills
Arduino · Embedded C/C++ · Sensors and actuators · PWM motor control ·
Hysteresis control · Signal filtering · Fault detection · Circuit design and debugging

## Author
Duisengaliyeva Adel, Astana IT University (ST-2502)
