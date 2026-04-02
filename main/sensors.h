#ifndef SENSORS_H
#define SENSORS_H

#include "boiler_logic.h"

void sensors_init(void);
void sensors_mock_update(void);
void sensors_get_snapshot(sensor_snapshot_t *out);

#endif // SENSORS_H
