#include <sensorium/sensorium_peak_decay_i32.h>
#include <inttypes.h>
#include <stdio.h>
#include <limits.h>
#ifdef ESP_PLATFORM
int main(void)
{
    sensorium_peak_decay_i32_state state = SENSORIUM_PEAK_DECAY_I32_STATE_INIT;
    if (!sensorium_peak_decay_i32(INT32_MIN, 0u, &state)) return 1;
    if (!state.initialized || state.magnitude != UINT32_C(2147483648)) return 2;
    if (!sensorium_peak_decay_i32(1, 1u, &state)) return 3;
    return state.magnitude == UINT32_C(2147483647) ? 0 : 4;
}
#else
int main(void)
{
    uint32_t initialized, held, decay, count, i;
    int32_t sample;
    sensorium_peak_decay_i32_state state;
    while (scanf("%u %" SCNu32 " %" SCNu32 " %" SCNu32, &initialized, &held, &decay, &count) == 4) {
        if (initialized > 1u) return 2;
        state.initialized = initialized != 0u;
        state.magnitude = held;
        for (i = 0u; i < count; ++i) {
            if (scanf("%" SCNd32, &sample) != 1) return 3;
            if (!sensorium_peak_decay_i32(sample, decay, &state)) break;
        }
        if (i != count) printf("invalid:%u:%" PRIu32 "\n", state.initialized ? 1u : 0u, state.magnitude);
        else printf("ok:%u:%" PRIu32 "\n", state.initialized ? 1u : 0u, state.magnitude);
    }
    return 0;
}
#endif
