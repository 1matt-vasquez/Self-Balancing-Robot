# ESP32 firmware

The main firmware for the robot. It runs on the ESP32 devkit — currently on a breadboard prototype, where balancing was verified, and on the custom PCB once it is assembled.

- `SBR_ESP32_code/` — the balancing sketch: raw MPU-6050 reads, 1-D Kalman filter (pitch axis), PID loop at 250 Hz. The PID gains are applied per loop: Kp 70, Ki 1.5, Kd 90, with the integral clamped at ±300. Kalman filter: process noise 2 deg/s, measurement noise 8 deg.
- `SBR_DRV8833_test/` — motor driver test: drives both motors forward at PWM 110, 105, 101 and 100, 1 s each. Run this first to check the motors turn.

Notes: DRV8833 STBY is tied to +3.3 V on the PCB. BIN1 is on GPIO 2, a boot strapping pin — move it if the board ever refuses to boot. Never connect USB and the battery at the same time.

# Tools

- Soldering kit
- Arduino IDE with the ESP32 board package

# Materials

- Solder and flux

# Items

- ESP32 devkit (classic WROOM-32, 30-pin)
- BreadBoard
- GY-521 (MPU-6050)
- DRV8833 module
- Custom PCB (9 × 5 cm)
- 6 × AA battery pack (9 V)
- DC gear motors (3–6 V)
- Elegoo power supply module
- USB cable (for flashing)
