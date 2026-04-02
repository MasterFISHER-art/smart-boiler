idf_component_register(
    SRCS
        "main.c"
        "boiler_logic.c"
        "fan_control.c"
        "pump1.c"
        "pump2_mix.c"
        "sensors.c"
        "pid_interface.c"
        "ds18b20_interface.c"
        "web_server_interface.c"
        "mqtt_interface.c"
    INCLUDE_DIRS "."
)
