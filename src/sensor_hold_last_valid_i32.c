#include "sensorium/sensorium_sensor_hold_last_valid_i32.h"

sensorium_sensor_hold_last_valid_i32_result sensorium_sensor_hold_last_valid_i32(
    sensorium_sensor_hold_last_valid_i32_state *state, bool sample_valid,
    int32_t sample, int32_t *output)
{
    if (state == 0 || output == 0) {
        return SENSORIUM_SENSOR_HOLD_ERROR;
    }
    if (sample_valid) {
        state->last_value = sample;
        state->has_value = true;
    }
    if (!state->has_value) {
        return SENSORIUM_SENSOR_HOLD_NO_VALUE;
    }
    *output = state->last_value;
    return SENSORIUM_SENSOR_HOLD_VALUE;
}
