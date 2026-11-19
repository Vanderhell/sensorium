#ifndef PRIMITIVECORE_PEAK_HOLD_I32_H
#define PRIMITIVECORE_PEAK_HOLD_I32_H
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint32_t peak_magnitude;
    bool initialized;
} pc_peak_hold_i32_state;

#define RM_PEAK_HOLD_I32_STATE_INIT { 0u, false }

/* Track max(abs(sample)) until the caller resets state. INT32_MIN maps to 2^31. */
bool pc_peak_hold_i32(int32_t sample, pc_peak_hold_i32_state *state);
#endif
