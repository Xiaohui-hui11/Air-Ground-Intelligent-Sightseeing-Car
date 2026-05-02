#include <stdio.h>
#include "state_machine.h"
#include "sensor_fusion.h"
#include "communication.h"
#include "ground_control.h"
#include "flight_control.h"
#include "video_module.h"

static void execute_mode_action(const SystemContext *ctx, const SensorData *data) {
    switch (ctx->mode) {
        case MODE_GROUND:
            ground_control_follow_path(data);
            break;
        case MODE_TAKEOFF:
            flight_control_takeoff(data);
            break;
        case MODE_FLIGHT:
            video_module_stream_frame();
            flight_control_hover_cruise(data);
            break;
        case MODE_LANDING:
            flight_control_land(data);
            break;
        case MODE_SAFE:
        default:
            ground_control_stop();
            flight_control_emergency_stop();
            break;
    }
}

int main(void) {
    SystemContext ctx;

    printf("Air-Ground Intelligent Sightseeing Flying Car Demo\n");
    printf("Core MCU: Stellar SR6 P3\n\n");

    communication_init();
    state_machine_init(&ctx);

    for (unsigned int tick = 0; tick < 32 && !ctx.mission_finished; ++tick) {
        SensorData data = sensor_fusion_read_mock(tick);

        sensor_fusion_print(&data);
        state_machine_update(&ctx, &data);
        execute_mode_action(&ctx, &data);
        communication_send_telemetry(&ctx, &data);

        printf("--------------------------------------------------\n");
    }

    printf("Mission demo finished.\n");
    return 0;
}
