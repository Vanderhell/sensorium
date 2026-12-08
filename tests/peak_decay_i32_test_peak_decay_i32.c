#include <sensorium/sensorium_peak_decay_i32.h>
#include <assert.h>
#include <limits.h>
#include <stddef.h>

int main(void)
{
    sensorium_peak_decay_i32_state s = SENSORIUM_PEAK_DECAY_I32_STATE_INIT;
    sensorium_peak_decay_i32_state bad = { UINT32_MAX, true }, old = bad;
    assert(sensorium_peak_decay_i32(-10, 3u, &s) && s.magnitude == 10u);
    assert(sensorium_peak_decay_i32(0, 3u, &s) && s.magnitude == 7u);
    assert(sensorium_peak_decay_i32(-4, 3u, &s) && s.magnitude == 4u);
    assert(sensorium_peak_decay_i32(2, 9u, &s) && s.magnitude == 2u);
    assert(sensorium_peak_decay_i32(INT32_MIN, 1u, &s) && s.magnitude == UINT32_C(0x80000000));
    assert(sensorium_peak_decay_i32(0, UINT32_MAX, &s) && s.magnitude == 0u);
    s = (sensorium_peak_decay_i32_state)SENSORIUM_PEAK_DECAY_I32_STATE_INIT;
    assert(sensorium_peak_decay_i32(5, UINT32_MAX, &s) && s.magnitude == 5u);
    assert(!sensorium_peak_decay_i32(1, 0u, NULL));
    assert(!sensorium_peak_decay_i32(1, 1u, &bad) && bad.magnitude == old.magnitude && bad.initialized == old.initialized);
    return 0;
}
