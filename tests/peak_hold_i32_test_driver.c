#include <sensorium/sensorium_peak_hold_i32.h>
#include <inttypes.h>
#include <stdio.h>
#include <limits.h>
#ifdef ESP_PLATFORM
int main(void)
{
    sensorium_peak_hold_i32_state state = SENSORIUM_PEAK_HOLD_I32_STATE_INIT;
    if (!sensorium_peak_hold_i32(INT32_MIN, &state)) return 1;
    if (!state.initialized || state.peak_magnitude != UINT32_C(2147483648)) return 2;
    if (!sensorium_peak_hold_i32(1, &state)) return 3;
    return state.peak_magnitude == UINT32_C(2147483648) ? 0 : 4;
}
#else
int main(void)
{
    uint32_t initialized, peak, count, i;
    int32_t sample;
    sensorium_peak_hold_i32_state state;
    while (scanf("%u %" SCNu32 " %" SCNu32, &initialized, &peak, &count) == 3) {
        if (initialized > 1u) return 2;
        state.initialized = initialized != 0u;
        state.peak_magnitude = peak;
        for (i = 0u; i < count; ++i) {
            if (scanf("%" SCNd32, &sample) != 1) return 3;
            if (!sensorium_peak_hold_i32(sample, &state)) break;
        }
        if (i != count) printf("invalid:%u:%" PRIu32 "\n", state.initialized ? 1u : 0u, state.peak_magnitude);
        else printf("ok:%u:%" PRIu32 "\n", state.initialized ? 1u : 0u, state.peak_magnitude);
    }
    return 0;
}
#endif
