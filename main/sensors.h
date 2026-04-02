#ifndef SENSORS_H
#define SENSORS_H

#include "system_state.h"

void sensors_init(void);
void sensors_update(system_state_t *state);

#endif // SENSORS_H
