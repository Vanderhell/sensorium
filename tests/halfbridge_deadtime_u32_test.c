#include <sensorium/sensorium_halfbridge_deadtime_u32.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    uint32_t out = 77;
    if (!sensorium_halfbridge_deadtime_u32(0, 0, &out) || out != 0) return 1;
    if (!sensorium_halfbridge_deadtime_u32(1, 1, &out) || out != 1) return 2;
    if (!sensorium_halfbridge_deadtime_u32(100, 10000000, &out) || out != 1) return 3;
    if (!sensorium_halfbridge_deadtime_u32(101, 10000000, &out) || out != 2) return 4;
    out = 77;
    if (sensorium_halfbridge_deadtime_u32(UINT32_MAX, UINT32_MAX, &out) || out != 77) return 5;
    if (sensorium_halfbridge_deadtime_u32(1, 1, 0)) return 6;
#ifndef ESP_PLATFORM
    {
        uint32_t deadtime_ns, timer_hz, expected, actual;
        unsigned int valid;
        while (scanf("%u %u %u %u", &deadtime_ns, &timer_hz,
                     &valid, &expected) == 4) {
            actual = UINT32_C(0xA5A5A5A5);
            if (sensorium_halfbridge_deadtime_u32(deadtime_ns, timer_hz, &actual)
                != (valid != 0)) return 7;
            if (valid && actual != expected) return 8;
        }
    }
#endif
    puts("PASS: deadtime conversion edges");
    return 0;
}
