# BoilerMaster-S3-Industrial

BoilerMaster-S3-Industrial is an ESP-IDF firmware scaffold for an industrial coal boiler controller running on ESP32-S3.

## Hardware overview

- ESP32-S3 MCU
- Forced-air fan (PWM, WPA-120 class)
- Pump1 for heating circuit (ON/OFF)
- Pump2 for mixing/return protection (PWM)
- Temperature sensors: boiler, return, outdoor

## Architecture summary

The project is split into focused modules under `main/`:

- `system_state`: shared runtime model and synchronization object
- `sensors`: sensor acquisition/update entry points
- `boiler_logic`: control decision entry point
- `fan_control`: fan PWM command interface
- `pump1`: on/off output interface
- `pump2_mix`: PWM output interface
- `monitor`: diagnostics and runtime reporting interface
- `main.c`: task creation and lifecycle management

This phase provides compile-safe stubs and task scaffolding without business logic.

## Build instructions

```bash
idf.py set-target esp32s3
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```
