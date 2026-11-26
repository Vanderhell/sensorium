#ifndef RM_SENSOR_HOLD_LAST_VALID_I32_H
#define RM_SENSOR_HOLD_LAST_VALID_I32_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int32_t last_value;
    bool has_value;
} pc_sensor_hold_last_valid_i32_state;

typedef enum {
    RM_SENSOR_HOLD_ERROR = 0,
    RM_SENSOR_HOLD_NO_VALUE = 1,
    RM_SENSOR_HOLD_VALUE = 2
} pc_sensor_hold_last_valid_i32_result;

/* Initialize with {0, false}. A valid sample replaces the held value.
 * Invalid samples preserve it. If no valid value has ever been received,
 * return NO_VALUE and leave output unchanged. Null pointers return ERROR
 * without modifying state or output. State and output storage must not overlap. */
pc_sensor_hold_last_valid_i32_result pc_sensor_hold_last_valid_i32(
    pc_sensor_hold_last_valid_i32_state *state, bool sample_valid,
    int32_t sample, int32_t *output);

#endif
