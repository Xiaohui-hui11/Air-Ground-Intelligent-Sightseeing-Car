#include <stdio.h>
#include <math.h>
#include "safety_manager.h"

int safety_manager_is_safe_for_operation(const SensorData *data) {
    if (data == 0) {
        return 0;
    }

    if (data->emergency_stop) {
        return 0;
    }

    if (!data->communication_ok) {
        return 0;
    }

    if (data->battery_percent < BATTERY_LOW_THRESHOLD_PERCENT) {
        return 0;
    }

    if (fabsf(data->pitch_deg) > MAX_SAFE_PITCH_DEG || fabsf(data->roll_deg) > MAX_SAFE_ROLL_DEG) {
        return 0;
    }

    return 1;
}

int safety_manager_is_safe_for_takeoff(const SensorData *data) {
    if (!safety_manager_is_safe_for_operation(data)) {
        return 0;
    }

    if (data->obstacle_distance_m < OBSTACLE_SAFE_DISTANCE_M) {
        return 0;
    }

    if (data->battery_percent < 40.0f) {
        return 0;
    }

    return 1;
}

void safety_manager_print_warning(const SensorData *data) {
    if (data == 0) {
        return;
    }

    printf("[Safety] Unsafe condition detected: battery=%.1f%% pitch=%.1f roll=%.1f comm=%d emergency=%d\n",
           data->battery_percent,
           data->pitch_deg,
           data->roll_deg,
           data->communication_ok,
           data->emergency_stop);
}
