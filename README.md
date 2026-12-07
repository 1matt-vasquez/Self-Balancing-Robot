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

`firmware/` holds the Arduino sketch. It is a template — fill in the pin numbers for your wiring, then tune the PID gains.

1. Install the ESP32 board package in the Arduino IDE.
2. Install the Adafruit MPU6050 library (Library Manager).
3. Open `firmware/self_balancing_robot.ino`, set the pin numbers, upload with the battery disconnected.

## Signal processing

`signal-processing/` has the Python learning code behind the balancing: FFT analysis of the tilt signal, digital filtering and the complementary filter. It runs on synthetic data so far — the next step is feeding it real MPU-6050 data from the robot.

- Week 1: maths tools and time-domain signals.
- Week 2: FFT (`week2_fft.py`).
- Week 3: digital filters and the complementary filter (`week3_filters.py`).
- Week 4: Kalman filter tilt fusion (next).
- Week 5: PID control (next).

## PCB

`pcb/` is where the KiCad schematic and board files live. See `pcb/README.md` for the revision notes.

## Repository layout

```
├── README.md
├── LICENSE
├── .gitignore
├── firmware/
│   └── self_balancing_robot.ino
├── pcb/
│   └── README.md          # KiCad files go here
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

## Licence

MIT — see `LICENSE`.
