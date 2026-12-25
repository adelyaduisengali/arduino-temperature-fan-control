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
| L293D Enable tied to 5 V, so PWM speed control does not work | [Instructables](https://www.instructables.com/Automatic-temperature-controlled-table-fan-Arduino/) | Enable pin driven by PWM
