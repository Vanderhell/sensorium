#ifndef SENSORIUM_SENSOR_HOLD_LAST_VALID_I32_H
#define SENSORIUM_SENSOR_HOLD_LAST_VALID_I32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int32_t last_value;
    bool has_value;
} sensorium_sensor_hold_last_valid_i32_state;

typedef enum {
    SENSORIUM_SENSOR_HOLD_ERROR = 0,
    SENSORIUM_SENSOR_HOLD_NO_VALUE = 1,
    SENSORIUM_SENSOR_HOLD_VALUE = 2
} sensorium_sensor_hold_last_valid_i32_result;

/* Initialize with {0, false}. A valid sample replaces the held value.
 * Invalid samples preserve it. If no valid value has ever been received,
 * return NO_VALUE and leave output unchanged. Null pointers return ERROR
 * without modifying state or output. State and output storage must not overlap. */
sensorium_sensor_hold_last_valid_i32_result sensorium_sensor_hold_last_valid_i32(
    sensorium_sensor_hold_last_valid_i32_state *state, bool sample_valid,
    int32_t sample, int32_t *output);

#ifdef __cplusplus
}
#endif

#endif
