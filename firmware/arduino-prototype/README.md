# Self-Balancing-Robot

Creating a prototype of the two wheeled self-balancing robot using Arduino IDE.

This is the early Arduino Uno prototype, kept for reference. The current firmware is the ESP32 version in `firmware/esp32/`.

The prototype sketch (`SBR_Arduino_code/`) mmirrors the ESP32 sketch: it reads the MPU-6050 directly over I2C, with no Kalman filter and a PID loop at 250 Hz, adapted for the L293D driver (two direction pins plus an enable pin per motor).
Self-Balancing Robot — Arduino Uno prototype sketch
 
This sketch mirrors the ESP32 sketch: it reads the MPU-6050 directly over I2C, with no Kalman filter.
## What's here

- `SBR_Arduino_code/` — the balancing sketch: MPU-6050 library, PID at 250 Hz, L293D driver.
- `SBR_L293D_test/` — motor driver test: forward, stop, reverse, stop, on a loop. Run this first to check motor wiring and direction.
- `SBR_MPU6050_test/` — sensor test: Michael Schoeffler's 2017 raw GY-521 example, prints a rough tilt angle from the raw accelerometer X reading.
- `SBR_MPU6050(library)_test/` — sensor test using the MPU6050_light library: prints the tilt angle from the library's own sensor fusion. Use it to check the GY-521 reads and the angle is sane before running the balancing sketch.


# Tools

- 3D printer
- Soldering kit

# Materials

- 3D printing filament
- Solder and flux

# Items

- Breadboard
- Arduino UNO
- GY-521
- L293D
- DC motor
- Wires
