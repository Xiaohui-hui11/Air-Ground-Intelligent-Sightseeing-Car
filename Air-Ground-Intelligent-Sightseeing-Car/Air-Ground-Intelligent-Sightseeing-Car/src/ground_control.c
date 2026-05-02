#include <stdio.h>
#include "ground_control.h"

void ground_control_follow_path(const SensorData *data) {
    if (data == 0) {
        return;
    }

    if (data->obstacle_distance_m < OBSTACLE_SAFE_DISTANCE_M) {
        printf("[Ground] Obstacle detected. Slowing down and avoiding.\n");
    } else {
        printf("[Ground] Following sightseeing path.\n");
    }
}

void ground_control_stop(void) {
    printf("[Ground] Stop ground motors.\n");
}
