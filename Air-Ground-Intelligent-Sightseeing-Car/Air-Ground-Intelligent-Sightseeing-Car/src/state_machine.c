#include <stdio.h>
#include "state_machine.h"
#include "safety_manager.h"
#include "video_module.h"

void state_machine_init(SystemContext *ctx) {
    if (ctx == 0) {
        return;
    }

    ctx->mode = MODE_GROUND;
    ctx->flight_ticks = 0;
    ctx->mission_finished = 0;
}

const char *state_machine_mode_name(SystemMode mode) {
    switch (mode) {
        case MODE_GROUND:
            return "GROUND_MODE";
        case MODE_TAKEOFF:
            return "TAKEOFF_MODE";
        case MODE_FLIGHT:
            return "FLIGHT_MODE";
        case MODE_LANDING:
            return "LANDING_MODE";
        case MODE_SAFE:
            return "SAFE_MODE";
        default:
            return "UNKNOWN_MODE";
    }
}

void state_machine_update(SystemContext *ctx, const SensorData *data) {
    if (ctx == 0 || data == 0) {
        return;
    }

    if (!safety_manager_is_safe_for_operation(data)) {
        safety_manager_print_warning(data);
        ctx->mode = MODE_SAFE;
        return;
    }

    switch (ctx->mode) {
        case MODE_GROUND:
            if (data->flight_area_reached && safety_manager_is_safe_for_takeoff(data)) {
                printf("[StateMachine] Flight area reached. Switching to TAKEOFF_MODE.\n");
                ctx->mode = MODE_TAKEOFF;
            }
            break;

        case MODE_TAKEOFF:
            if (data->altitude_m >= TAKEOFF_TARGET_ALTITUDE_M) {
                printf("[StateMachine] Target altitude reached. Switching to FLIGHT_MODE.\n");
                video_module_start_capture();
                ctx->mode = MODE_FLIGHT;
                ctx->flight_ticks = 0;
            }
            break;

        case MODE_FLIGHT:
            ctx->flight_ticks++;
            if (ctx->flight_ticks >= FLIGHT_CRUISE_TICKS || data->battery_percent < 35.0f) {
                printf("[StateMachine] Cruise task completed. Switching to LANDING_MODE.\n");
                video_module_stop_capture();
                ctx->mode = MODE_LANDING;
            }
            break;

        case MODE_LANDING:
            if (data->altitude_m <= LANDING_ALTITUDE_THRESHOLD_M) {
                printf("[StateMachine] Landing completed. Returning to GROUND_MODE.\n");
                ctx->mode = MODE_GROUND;
                ctx->mission_finished = 1;
            }
            break;

        case MODE_SAFE:
        default:
            break;
    }
}
