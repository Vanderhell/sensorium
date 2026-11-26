#include "sensorium/sensorium_peak_decay_i32.h"
#include <stddef.h>

bool sensorium_peak_decay_i32(int32_t sample, uint32_t decay_per_update, sensorium_peak_decay_i32_state *state)
{
    uint32_t magnitude, decayed;
    if (state == NULL || (state->initialized && state->magnitude > UINT32_C(0x80000000))) return false;
    magnitude = sample < 0 ? UINT32_C(0) - (uint32_t)sample : (uint32_t)sample;
    if (!state->initialized) {
        state->magnitude = magnitude;
        state->initialized = true;
    } else {
        decayed = state->magnitude > decay_per_update ? state->magnitude - decay_per_update : 0u;
        if (magnitude > decayed) decayed = magnitude;
        state->magnitude = decayed;
    }
    return true;
}
