# BoilerMaster S3 INDUSTRIAL

Industrial-oriented ESP-IDF project template for an ESP32-S3 boiler controller with a clean modular architecture in C.

## Highlights

- **ESP-IDF + FreeRTOS** using `app_main()` entry point.
- **FSM modes**: `OFF`, `IGNITION`, `HEATING`, `SUPPORT`, `ALARM`.
- **Fan control** via LEDC PWM with **inverted output** and **soft ramp** (`1% / 50 ms`).
- **Pump logic**:
  - Pump1 ON/OFF for heating circuit.
  - Pump2 PWM for return protection (mixing loop).
- **PZA weather compensation**:
  - `target = 50 - 0.8 * outdoor_temp`
  - clamped to practical range (`35..75°C`).
- **FreeRTOS tasks**:
  - `sensors_task`
  - `boiler_logic_task`
  - `fan_task`
  - `monitor_task`
- **Prepared interfaces (stubs)** for:
  - PID controller
  - DS18B20
  - Web server
  - MQTT

## Directory layout

```text
.
├── CMakeLists.txt
├── sdkconfig.defaults
├── README.md
└── main
    ├── CMakeLists.txt
    ├── main.c
    ├── boiler_logic.c
    ├── boiler_logic.h
    ├── fan_control.c
    ├── fan_control.h
    ├── pump1.c
    ├── pump1.h
    ├── pump2_mix.c
    ├── pump2_mix.h
    ├── sensors.c
    ├── sensors.h
    ├── pid_interface.c
    ├── pid_interface.h
    ├── ds18b20_interface.c
    ├── ds18b20_interface.h
    ├── web_server_interface.c
    ├── web_server_interface.h
    ├── mqtt_interface.c
    └── mqtt_interface.h
```

## Build and flash

1. Install ESP-IDF (v5.x recommended) and export environment.
2. Configure target:
   ```bash
   idf.py set-target esp32s3
   ```
3. Build:
   ```bash
   idf.py build
   ```
4. Flash + monitor:
   ```bash
   idf.py -p /dev/ttyUSB0 flash monitor
   ```

## Runtime behavior overview

- The **sensor task** updates mock values and stores a shared snapshot.
- The **logic task** computes PZA target, applies FSM transitions, and updates actuator targets.
- The **fan task** executes the soft ramp to avoid sudden airflow spikes.
- The **monitor task** logs state, temperatures, and actuator outputs.

> Note: Sensors are mocked right now to allow firmware architecture bring-up before hardware integration.

## Next iteration candidates

- Swap fan setpoint from FSM constants to PID output.
- Implement real DS18B20 and optional flue sensor input.
- Add HTTP/WebSocket dashboard, MQTT publishing, and NVS configuration storage.
- Add diagnostics for sensor fault, fan stall, and pump failure detection.
