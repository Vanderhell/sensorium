#include "sensorium/sensorium_ntc_lookup_temp_q.h"
#include <stddef.h>

static int valid_table(const sensorium_ntc_temp_point_q *points, uint8_t count)
{
    uint16_t i;
    if (points == NULL || count < 2u) return 0;
    for (i = 1u; i < count; ++i) {
        if (points[i - 1u].resistance_ohm >= points[i].resistance_ohm ||
            points[i - 1u].temperature_q16 < points[i].temperature_q16)
            return 0;
    }
    return 1;
}

static int32_t interpolate(int32_t y0, int32_t y1,
                           uint32_t offset, uint32_t span)
{
    uint64_t magnitude = y0 >= y1 ? (uint64_t)((int64_t)y0 - y1)
                                  : (uint64_t)((int64_t)y1 - y0);
    uint64_t product = magnitude * offset;
    uint64_t q = product / span;
    uint64_t rem = product % span;
    int64_t value = y0 >= y1 ? (int64_t)y0 - (int64_t)q
                             : (int64_t)y0 + (int64_t)q;
    if (rem > (uint64_t)span - rem ||
        (rem == (uint64_t)span - rem && (value % 2) != 0))
        value += y0 >= y1 ? -1 : 1;
    return (int32_t)value;
}

bool sensorium_ntc_lookup_temp_q(const sensorium_ntc_temp_point_q *points, uint8_t count,
                          uint32_t resistance_ohm, int32_t *temperature_q16)
{
    uint16_t lo, hi;
    uint8_t segment;
    if (temperature_q16 == NULL || !valid_table(points, count)) return false;
    if (resistance_ohm <= points[0].resistance_ohm) {
        *temperature_q16 = points[0].temperature_q16;
        return true;
    }
    if (resistance_ohm >= points[count - 1u].resistance_ohm) {
        *temperature_q16 = points[count - 1u].temperature_q16;
        return true;
    }
    lo = 0u;
    hi = count;
    while (lo < hi) {
        uint16_t mid = (uint16_t)(lo + (hi - lo) / 2u);
        if (points[mid].resistance_ohm <= resistance_ohm) lo = mid + 1u;
        else hi = mid;
    }
    segment = (uint8_t)(lo - 1u);
    *temperature_q16 = interpolate(
        points[segment].temperature_q16, points[segment + 1u].temperature_q16,
        resistance_ohm - points[segment].resistance_ohm,
        points[segment + 1u].resistance_ohm - points[segment].resistance_ohm);
    return true;
}
