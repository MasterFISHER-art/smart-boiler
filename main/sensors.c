#include "sensors.h"

#include <string.h>

// Mock temperatures for desktop-free bring-up before real sensors.
static sensor_snapshot_t s_mock = {
    .boiler_temp_c = 40.0f,
    .return_temp_c = 42.0f,
    .outdoor_temp_c = 0.0f,
};

void sensors_init(void)
{
    // In next iterations this is where DS18B20/MAX6675 buses are initialized.
}

void sensors_mock_update(void)
{
    // Generate simple deterministic dynamics.
    s_mock.boiler_temp_c += 0.4f;
    if (s_mock.boiler_temp_c > 95.0f) {
        s_mock.boiler_temp_c = 38.0f;
    }

    s_mock.return_temp_c = s_mock.boiler_temp_c - 8.0f;

    s_mock.outdoor_temp_c += 0.2f;
    if (s_mock.outdoor_temp_c > 12.0f) {
        s_mock.outdoor_temp_c = -20.0f;
    }
}

void sensors_get_snapshot(sensor_snapshot_t *out)
{
    if (out == NULL) {
        return;
    }

    memcpy(out, &s_mock, sizeof(s_mock));
}
