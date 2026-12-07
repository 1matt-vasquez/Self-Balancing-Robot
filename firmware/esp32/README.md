# ESP32 firmware

The main firmware for the robot. Runs on the ESP32 devkit on the custom PCB.

- `SBR_ESP32_code/` — the balancing sketch: raw MPU-6050 reads, 1-D Kalman filter (pitch axis), PID at 250 Hz.
- `SBR_DRV8833_test/` — motor driver test: forward, stop, reverse, stop. Run this first to check wiring and direction.

Notes: DRV8833 STBY is tied to +3.3 V on the PCB. BIN1 is on GPIO 2, a boot strapping pin — move it if the board ever refuses to boot. Never connect USB and the battery at the same time.

# Tools

- Soldering kit
- Arduino IDE with the ESP32 board package

# Materials

- Solder and flux

# Items

- ESP32 devkit (classic WROOM-32, 30-pin)
- BreadBaord
- GY-521 (MPU-6050)
- DRV8833 module
- Custom PCB (9 × 5 cm)
- 6 × AA battery pack (9 V)
- DC gear motors (3–6 V)
- Elegoo power supply module
- USB cable (for flashing)
