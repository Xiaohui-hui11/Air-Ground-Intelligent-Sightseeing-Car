#include <stdio.h>
#include "video_module.h"

void video_module_start_capture(void) {
    printf("[Video] Start camera capture and wireless streaming.\n");
}

void video_module_stream_frame(void) {
    printf("[Video] Streaming sightseeing frame.\n");
}

void video_module_stop_capture(void) {
    printf("[Video] Stop camera capture.\n");
}
