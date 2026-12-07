# PCB

KiCad schematic and board files for the self-balancing robot go here (`*.kicad_sch`, `*.kicad_pcb`).

## Revisions

- **v1.0** (Dec 2026) — module carrier board: ESP32 devkit, DRV8833 module, GY-521 module. AMS1117-5.0 and AMS1117-3.3 linear regulators in SOT-223, Nidec CAS-120 slide switch for power.
- **v1.1** (Dec 2026) — U4 footprint changed to SOT-89 to match the parts on hand, and the power switch changed to a 6-pin latching push-button.

## Notes

- The DRV8833 motor supply (VM) comes from the 5 V rail only — the motors are 3–6 V, so never feed them 9 V straight from the battery.
- The 3.3 V regulator output capacitor (C3) should be 10 µF for stability.
- The power switch is a 6-pin DPDT latching push-button: wire the nets to a working common-plus-throw pair and check the pinout with a multimeter.

## Safety

Never connect USB and the battery at the same time — the devkit is powered from the 3.3 V rail via its 3V3 pin. Flash with the battery disconnected.
