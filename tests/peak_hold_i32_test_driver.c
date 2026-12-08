#include <sensorium/sensorium_peak_hold_i32.h>
#include <inttypes.h>
#include <stdio.h>

int main(void)
{
    uint32_t initialized, peak, count, i;
    int32_t sample;
    sensorium_peak_hold_i32_state state;
    while (scanf("%u %" SCNu32 " %u", &initialized, &peak, &count) == 3) {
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
