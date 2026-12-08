#include <sensorium/sensorium_peak_hold_i32.h>
#include <assert.h>
#include <limits.h>
#include <stddef.h>

int main(void)
{
    sensorium_peak_hold_i32_state s = SENSORIUM_PEAK_HOLD_I32_STATE_INIT;
    sensorium_peak_hold_i32_state bad = { UINT32_MAX, true }, old = bad;
    assert(!s.initialized && s.peak_magnitude == 0u);
    assert(sensorium_peak_hold_i32(0, &s) && s.initialized && s.peak_magnitude == 0u);
    assert(sensorium_peak_hold_i32(-123, &s) && s.peak_magnitude == 123u);
    assert(sensorium_peak_hold_i32(100, &s) && s.peak_magnitude == 123u);
    assert(sensorium_peak_hold_i32(INT32_MIN, &s) && s.peak_magnitude == UINT32_C(0x80000000));
    assert(sensorium_peak_hold_i32(INT32_MAX, &s) && s.peak_magnitude == UINT32_C(0x80000000));
    s = (sensorium_peak_hold_i32_state)SENSORIUM_PEAK_HOLD_I32_STATE_INIT;
    assert(sensorium_peak_hold_i32(-1, &s) && s.peak_magnitude == 1u);
    s = (sensorium_peak_hold_i32_state)SENSORIUM_PEAK_HOLD_I32_STATE_INIT;
    assert(sensorium_peak_hold_i32(0, &s) && s.peak_magnitude == 0u);
    assert(!sensorium_peak_hold_i32(1, NULL));
    assert(!sensorium_peak_hold_i32(1, &bad) && bad.peak_magnitude == old.peak_magnitude && bad.initialized == old.initialized);
    return 0;
}
