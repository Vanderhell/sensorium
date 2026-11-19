#ifndef PRIMITIVECORE_PEAK_DECAY_I32_H
#define PRIMITIVECORE_PEAK_DECAY_I32_H
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint32_t magnitude;
    bool initialized;
} pc_peak_decay_i32_state;

#define RM_PEAK_DECAY_I32_STATE_INIT { 0u, false }

/* Track abs(sample); lower held peaks by decay_per_update before comparing. */
bool pc_peak_decay_i32(int32_t sample, uint32_t decay_per_update, pc_peak_decay_i32_state *state);
#endif
