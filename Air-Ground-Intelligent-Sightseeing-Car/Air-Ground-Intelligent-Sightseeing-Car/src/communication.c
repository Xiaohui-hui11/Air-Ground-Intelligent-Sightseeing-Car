#include <stdio.h>
#include "communication.h"

void communication_init(void) {
    printf("[Comm] Wireless telemetry and video link initialized.\n");
}

void communication_send_telemetry(const SystemContext *ctx, const SensorData *data) {
    if (ctx == 0 || data == 0) {
        return;
    }

    printf("[Comm] mode=%s battery=%.1f%% altitude=%.2fm\n",
           state_machine_mode_name(ctx->mode),
           data->battery_percent,
           data->altitude_m);
}
