#ifndef SENSORIUM_PEAK_HOLD_I32_H
#define SENSORIUM_PEAK_HOLD_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint32_t peak_magnitude;
    bool initialized;
} sensorium_peak_hold_i32_state;

#define SENSORIUM_PEAK_HOLD_I32_STATE_INIT { 0u, false }

/* Track max(abs(sample)) until the caller resets state. INT32_MIN maps to 2^31. */
bool sensorium_peak_hold_i32(int32_t sample, sensorium_peak_hold_i32_state *state);
#ifdef __cplusplus
}
#endif

#endif
