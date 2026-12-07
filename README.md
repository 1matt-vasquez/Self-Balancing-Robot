# Self-Balancing Robot

A two-wheeled self-balancing robot built around an ESP32, an MPU-6050 IMU and a custom PCB. The goal is a robot that balances on its own using sensor fusion (complementary filter, then Kalman filter) and PID control. This project is AI assisted, however, all code should be able to be explained and understood before implementing.

**Status:** in progress. The custom PCB (v1.1) is ordered and in transit; assembly and first balance tests are next.

## Hardware

| Part | Notes |
|---|---|
| ESP32 devkit (classic WROOM-32, 30-pin) | Main controller |
| GY-521 (MPU-6050) | Accelerometer + gyroscope, I²C |
| DRV8833 dual H-bridge module | Motor driver, 2.7–10.8 V VM |
| Custom PCB, 9 × 5 cm | ESP32 devkit, DRV8833 module and GY-521 as modules; AMS1117-5.0 and AMS1117-3.3 linear regulators |
| 6 × AA battery pack (9 V) | Via barrel jack |
| DC gear motors (3–6 V) | Driven from the 5 V rail only — never feed the motors 9 V straight from the battery |
| Elegoo power supply module | Used instead of a buck converter on this revision |

## Safety

> **Never connect USB and the battery at the same time.** The devkit is powered from the PCB's 3.3 V rail via its 3V3 pin, so USB power and battery power would put two regulators on the same rail. Flash the devkit with the battery disconnected.

## Firmware

The main firmware is the ESP32 sketch in `firmware/esp32/SBR_ESP32_code/`. It reads the MPU-6050 directly over I2C (no sensor library), fuses gyro + accelerometer with a 1-D Kalman filter (pitch axis), and drives both motors with a PID loop at 250 Hz.

1. Install the ESP32 board package in the Arduino IDE.
2. Run `firmware/esp32/SBR_DRV8833_test/` first to check motor wiring and direction.
3. Open `firmware/esp32/SBR_ESP32_code/SBR_ESP32_code.ino` and upload with the battery disconnected.

The earlier Arduino Uno + L293D prototype is in `firmware/arduino-prototype/`, kept for reference.

## Signal processing

`signal-processing/` has the Python learning code behind the balancing: FFT analysis of the tilt signal, digital filtering and the complementary filter. It runs on synthetic data so far — the next step is feeding it real MPU-6050 data from the robot.

- Week 1: maths tools and time-domain signals.
- Week 2: FFT (`week2_fft.py`).
- Week 3: digital filters and the complementary filter (`week3_filters.py`).
- Week 4: Kalman filter tilt fusion (next).
- Week 5: PID control (next).

## PCB

`pcb/` holds the KiCad schematic and board files. See `pcb/README.md` for the revision notes.

## Repository layout

```
├── README.md
├── REFERENCES.md
├── LICENSE
├── .gitignore
├── firmware/
│   ├── esp32/
│   │   ├── README.md
│   │   ├── SBR_ESP32_code/
│   │   │   └── SBR_ESP32_code.ino
│   │   └── SBR_DRV8833_test/
│   │       └── SBR_DRV8833_test.ino
│   └── arduino-prototype/
│       ├── README.md
│       ├── SBR_Arduino_code/
│       │   └── SBR_Arduino_code.ino
│       ├── SBR_L293D_test/
│       │   └── SBR_L293D_test.ino
│       ├── SBR_MPU6050_test/
│       │   └── SBR_MPU6050_test.ino
│       └── SBR_MPU6050_library_test/
│           └── SBR_MPU6050_library_test.ino
├── pcb/
│   ├── README.md
│   └── SBR_PCB/
│       ├── SBR PCB.kicad_sch
│       ├── SBR PCB.kicad_pcb
│       ├── SBR PCB.kicad_pro
│       ├── DRV8833.pretty/
│       ├── self locking push switch.pretty/
│       ├── fp-lib-table
│       ├── gerbers-v1.0/
│       └── gerbers-v1.1/
└── signal-processing/
    ├── README.md
    ├── week2_fft.py
    └── week3_filters.py
```

## Roadmap

- [x] Custom PCB designed (v1.0) and revised (v1.1)
- [ ] PCB assembled
- [ ] MPU-6050 readings verified on hardware
- [ ] Complementary filter running on the ESP32
- [ ] Kalman filter fusion
- [ ] PID tuned and robot balancing

## Dependencies

- Arduino IDE with the ESP32 board package
- MPU6050_light library (Arduino Uno prototype only)
- Python 3 with NumPy, SciPy and Matplotlib (signal-processing scripts)

## Licence

MIT — see `LICENSE`.
