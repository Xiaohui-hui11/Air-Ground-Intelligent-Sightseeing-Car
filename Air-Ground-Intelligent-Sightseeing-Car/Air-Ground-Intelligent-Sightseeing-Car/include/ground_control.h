#ifndef GROUND_CONTROL_H
#define GROUND_CONTROL_H

#include "config.h"

void ground_control_follow_path(const SensorData *data);
void ground_control_stop(void);

#endif
