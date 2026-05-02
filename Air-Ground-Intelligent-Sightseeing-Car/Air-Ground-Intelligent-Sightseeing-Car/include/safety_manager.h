#ifndef SAFETY_MANAGER_H
#define SAFETY_MANAGER_H

#include "config.h"

int safety_manager_is_safe_for_operation(const SensorData *data);
int safety_manager_is_safe_for_takeoff(const SensorData *data);
void safety_manager_print_warning(const SensorData *data);

#endif
