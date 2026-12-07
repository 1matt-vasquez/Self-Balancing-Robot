# ESP32 firmware

The main firmware for the robot. Runs on the ESP32 devkit on the custom PCB.

- `SBR_ESP32_code/` — the balancing sketch: raw MPU-6050 reads, 1-D Kalman filter (pitch axis), PID at 250 Hz.
- `SBR_DRV8833_test/` — motor driver test: forward, stop, reverse, stop. Run this first to check wiring and direction.

Notes: DRV8833 STBY is tied to +3.3 V on the PCB. BIN1 is on GPIO 2, a boot strapping pin — move it if the board ever refuses to boot. Never connect USB and the battery at the same time.
