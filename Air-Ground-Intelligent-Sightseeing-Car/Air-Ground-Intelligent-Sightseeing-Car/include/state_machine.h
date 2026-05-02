#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include "config.h"

typedef struct {
    SystemMode mode;
    unsigned int flight_ticks;
    int mission_finished;
} SystemContext;

void state_machine_init(SystemContext *ctx);
void state_machine_update(SystemContext *ctx, const SensorData *data);
const char *state_machine_mode_name(SystemMode mode);

#endif
