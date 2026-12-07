# Self-Balancing-Robot

Creating a prototype of the two wheeled self-balancing robot using Arduino IDE.

This is the early Arduino Uno prototype, kept for reference. The current firmware is the ESP32 version in `firmware/esp32/`.

The prototype sketch (`SBR_Arduino_code/`) mirrors the ESP32 sketch: raw MPU-6050 register reads (no sensor library), a 1-D Kalman filter and a PID loop at 250 Hz, adapted for the L293D driver (two direction pins plus an enable pin per motor).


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
