#ifndef MONITOR_H
#define MONITOR_H

#include "system_state.h"

void monitor_init(void);
void monitor_update(const system_state_t *state);

#endif // MONITOR_H
