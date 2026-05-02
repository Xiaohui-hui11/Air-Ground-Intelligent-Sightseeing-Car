#ifndef COMMUNICATION_H
#define COMMUNICATION_H

#include "config.h"
#include "state_machine.h"

void communication_init(void);
void communication_send_telemetry(const SystemContext *ctx, const SensorData *data);

#endif
