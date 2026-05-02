#ifndef CONFIG_H
#define CONFIG_H

#define BATTERY_LOW_THRESHOLD_PERCENT 20.0f
#define OBSTACLE_SAFE_DISTANCE_M      0.60f
#define TAKEOFF_TARGET_ALTITUDE_M     2.00f
#define LANDING_ALTITUDE_THRESHOLD_M  0.10f
#define MAX_SAFE_ROLL_DEG             25.0f
#define MAX_SAFE_PITCH_DEG            25.0f
#define FLIGHT_CRUISE_TICKS           12

typedef enum {
    MODE_GROUND = 0,
    MODE_TAKEOFF,
    MODE_FLIGHT,
    MODE_LANDING,
    MODE_SAFE
} SystemMode;

typedef struct {
    float battery_percent;
    float pitch_deg;
    float roll_deg;
    float yaw_deg;
    float obstacle_distance_m;
    float altitude_m;
    int communication_ok;
    int flight_area_reached;
    int emergency_stop;
    unsigned int tick;
} SensorData;

#endif
