# Self-Balancing-Robot

Creating a prototype of the two wheeled self-balancing robot using Arduino IDE.

This is the early Arduino Uno prototype, kept for reference. The current firmware is the ESP32 version in `firmware/esp32/`.

The prototype sketch (`SBR_Arduino_code/`) uses the MPU6050_light library for the tilt angle (no Kalman filter, no raw register reads) and a per-loop PID (Kp 170, Ki 10.2, Kd 70.5) driving the L293D (two direction pins plus an enable pin per motor). It stops if the robot leans past 45 degrees. The loop runs on delay(10) with serial prints at 9600 baud.

## What's here

- `SBR_Arduino_code/` — the balancing sketch: MPU6050_light library for the angle, per-loop PID (Kp 170, Ki 10.2, Kd 70.5), L293D driver.
- `SBR_L293D_test/` — motor driver test: forward, stop, reverse, stop, on a loop. Run this first to check motor wiring and direction.
- `SBR_MPU6050_test/` — sensor test: Michael Schoeffler's 2017 raw GY-521 example, prints a rough tilt angle from the raw accelerometer X reading.
- `SBR_MPU6050_library_test/` — sensor test using the MPU6050_light library: prints the tilt angle from the library's own sensor fusion. Use it to check the GY-521 reads and the angle is sane before running the balancing sketch.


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
