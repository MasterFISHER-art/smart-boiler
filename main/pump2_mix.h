#ifndef PUMP2_MIX_H
#define PUMP2_MIX_H

#include <stdint.h>

void pump2_mix_init(void);
void pump2_mix_set_target(uint8_t percent);
uint8_t pump2_mix_get_target(void);

#endif // PUMP2_MIX_H
