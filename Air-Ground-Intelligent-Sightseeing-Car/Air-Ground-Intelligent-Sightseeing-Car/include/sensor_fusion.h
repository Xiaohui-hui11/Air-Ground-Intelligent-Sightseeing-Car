#ifndef SENSOR_FUSION_H
#define SENSOR_FUSION_H

#include "config.h"

SensorData sensor_fusion_read_mock(unsigned int tick);
void sensor_fusion_print(const SensorData *data);

#endif
