#include "system_state.h"

#include <string.h>

void system_state_init(system_state_t *state)
{
    if (state == NULL) {
        return;
    }

    memset(state, 0, sizeof(*state));
    state->fsm_state = BOILER_STATE_OFF;
    state->mutex = xSemaphoreCreateMutex();
}
