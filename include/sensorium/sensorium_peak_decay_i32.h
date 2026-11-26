#ifndef SENSORIUM_PEAK_DECAY_I32_H
#define SENSORIUM_PEAK_DECAY_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint32_t magnitude;
    bool initialized;
} sensorium_peak_decay_i32_state;

#define SENSORIUM_PEAK_DECAY_I32_STATE_INIT { 0u, false }

/* Track abs(sample); lower held peaks by decay_per_update before comparing. */
bool sensorium_peak_decay_i32(int32_t sample, uint32_t decay_per_update, sensorium_peak_decay_i32_state *state);
#ifdef __cplusplus
}
#endif

#endif
