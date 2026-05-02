#include <stdio.h>
#include "sensor_fusion.h"

SensorData sensor_fusion_read_mock(unsigned int tick) {
    SensorData data;

    data.tick = tick;
    data.battery_percent = 95.0f - (float)tick * 1.6f;
    data.pitch_deg = 2.0f;
    data.roll_deg = 1.5f;
    data.yaw_deg = (float)(tick * 5);
    data.obstacle_distance_m = tick == 4 ? 0.45f : 1.50f;
    data.communication_ok = 1;
    data.emergency_stop = 0;
    data.flight_area_reached = tick >= 6;

    if (tick < 8) {
        data.altitude_m = 0.0f;
    } else if (tick < 12) {
        data.altitude_m = (float)(tick - 7) * 0.55f;
    } else if (tick < 24) {
        data.altitude_m = 2.2f;
    } else {
        float alt = 2.2f - (float)(tick - 23) * 0.45f;
        data.altitude_m = alt > 0.0f ? alt : 0.0f;
    }

    return data;
}

void sensor_fusion_print(const SensorData *data) {
    if (data == 0) {
        return;
    }

    printf("[Sensor] tick=%u battery=%.1f%% altitude=%.2fm obstacle=%.2fm comm=%d\n",
           data->tick,
           data->battery_percent,
           data->altitude_m,
           data->obstacle_distance_m,
           data->communication_ok);
}
