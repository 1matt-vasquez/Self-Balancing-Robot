# Self-Balancing Robot

A two-wheeled self-balancing robot built around an ESP32, an MPU-6050 IMU and a custom PCB. The goal is a robot that balances on its own using a 1-D Kalman filter for sensor fusion and PID control. This project is AI assisted, however, all code should be able to be explained and understood before implementing.

**Status:** balancing verified on a breadboard prototype. The custom PCB (v1.1) is ordered and in transit; next is assembling the PCB and re-testing the same firmware on it.

## Hardware

| Part | Notes |
| --- | --- |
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

The main firmware is the ESP32 sketch in `firmware/esp32/SBR_ESP32_code/`. It reads the MPU-6050 directly over I2C (no sensor library), fuses gyro + accelerometer with a 1-D Kalman filter (pitch axis), and drives both motors with a PID loop at 250 Hz. The PID gains are applied per loop: Kp 70, Ki 1.5, Kd 90, with the integral clamped at ±300. The Kalman filter in that sketch is the signal processing for this project.

1. Install the ESP32 board package in the Arduino IDE.
2. Run `firmware/esp32/SBR_DRV8833_test/` first to check the motors turn.
3. Open `firmware/esp32/SBR_ESP32_code/SBR_ESP32_code.ino` and upload with the battery disconnected.

The earlier Arduino Uno + L293D prototype is in `firmware/arduino-prototype/`, kept for reference. It uses the MPU6050\_light library for the tilt angle (no Kalman filter, no raw register reads) with a per-loop PID, driving the L293D.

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
└── pcb/
    ├── README.md
    ├── schematic.png
    ├── footprint.png
    ├── model.png
    └── SBR_PCB/
        ├── SBR PCB.kicad_sch
        ├── SBR PCB.kicad_pcb
        ├── SBR PCB.kicad_pro
        ├── DRV8833.pretty/
        ├── self locking push switch.pretty/
        ├── fp-lib-table
        └── gerbers-v1.1/
```

## Roadmap

- [x] Custom PCB designed (v1.0) and revised (v1.1)
- [ ] PCB assembled
- [x] MPU-6050 readings verified on hardware
- [x] Kalman filter verified on hardware
- [x] PID tuned and robot balancing (breadboard prototype)

## Dependencies

- Arduino IDE with the ESP32 board package
- MPU6050\_light library (Arduino Uno prototype only)

## Licence

MIT — see `LICENSE`.
