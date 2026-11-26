#include "sensorium/sensorium_peak_hold_i32.h"
#include <stddef.h>

bool sensorium_peak_hold_i32(int32_t sample, sensorium_peak_hold_i32_state *state)
{
    uint32_t magnitude;
    if (state == NULL || (state->initialized && state->peak_magnitude > UINT32_C(0x80000000))) return false;
    magnitude = sample < 0 ? UINT32_C(0) - (uint32_t)sample : (uint32_t)sample;
    if (!state->initialized || magnitude > state->peak_magnitude) {
        state->peak_magnitude = magnitude;
        state->initialized = true;
    }
    return true;
}
