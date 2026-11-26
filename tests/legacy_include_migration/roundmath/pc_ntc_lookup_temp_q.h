#ifndef RM_NTC_LOOKUP_TEMP_Q_H
#define RM_NTC_LOOKUP_TEMP_Q_H
#include <stdbool.h>
#include <stdint.h>

typedef struct pc_ntc_temp_point_q {
    uint32_t resistance_ohm;
    int32_t temperature_q16;
} pc_ntc_temp_point_q;

/* Piecewise-linear NTC calibration. Points must have strictly increasing
 * resistance and nonincreasing signed Q16.16 Celsius. Out-of-range resistance
 * clamps to an endpoint. count must be 2..255; failure preserves output. */
bool pc_ntc_lookup_temp_q(const pc_ntc_temp_point_q *points, uint8_t count,
                          uint32_t resistance_ohm, int32_t *temperature_q16);
#endif
