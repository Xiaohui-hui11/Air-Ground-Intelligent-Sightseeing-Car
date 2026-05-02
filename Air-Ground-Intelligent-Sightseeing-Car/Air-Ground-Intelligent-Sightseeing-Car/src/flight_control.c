#include <stdio.h>
#include "flight_control.h"

void flight_control_takeoff(const SensorData *data) {
    if (data == 0) {
        return;
    }

    printf("[Flight] Taking off. Current altitude: %.2f m\n", data->altitude_m);
}

void flight_control_hover_cruise(const SensorData *data) {
    if (data == 0) {
        return;
    }

    printf("[Flight] Hovering and cruising. Altitude: %.2f m, yaw: %.2f deg\n",
           data->altitude_m,
           data->yaw_deg);
}

void flight_control_land(const SensorData *data) {
    if (data == 0) {
        return;
    }

    printf("[Flight] Landing. Current altitude: %.2f m\n", data->altitude_m);
}

void flight_control_emergency_stop(void) {
    printf("[Flight] Emergency stop and safe landing command issued.\n");
}
