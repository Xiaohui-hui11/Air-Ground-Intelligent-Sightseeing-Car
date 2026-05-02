#ifndef FLIGHT_CONTROL_H
#define FLIGHT_CONTROL_H

#include "config.h"

void flight_control_takeoff(const SensorData *data);
void flight_control_hover_cruise(const SensorData *data);
void flight_control_land(const SensorData *data);
void flight_control_emergency_stop(void);

#endif
