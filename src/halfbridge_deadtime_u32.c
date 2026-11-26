#include "sensorium/sensorium_halfbridge_deadtime_u32.h"

bool sensorium_halfbridge_deadtime_u32(uint32_t deadtime_ns, uint32_t timer_hz,
                                uint32_t *out_ticks)
{
    uint64_t product;
    uint64_t ticks;

    if (out_ticks == 0) return false;
    product = (uint64_t)deadtime_ns * (uint64_t)timer_hz;
    ticks = product / UINT64_C(1000000000);
    if (product % UINT64_C(1000000000) != 0) ++ticks;
    if (ticks > UINT32_MAX) return false;
    *out_ticks = (uint32_t)ticks;
    return true;
}
