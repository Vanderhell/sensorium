#include "sensorium/sensorium_ntc_table_inverse_q.h"
#include <stddef.h>

static int valid_table(const sensorium_ntc_inverse_point_q *points, uint8_t count)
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

static uint32_t interpolate(uint32_t r0, uint32_t r1,
                            uint32_t offset, uint32_t span)
{
    uint64_t magnitude = (uint64_t)r1 - r0;
    uint64_t product = magnitude * offset;
    uint64_t quotient = product / span;
    uint64_t remainder = product % span;
    uint64_t result = (uint64_t)r0 + quotient;
    if (remainder > (uint64_t)span - remainder ||
        (remainder == (uint64_t)span - remainder && (result & UINT64_C(1)) != 0u))
        ++result;
    return (uint32_t)result;
}

bool sensorium_ntc_table_inverse_q(const sensorium_ntc_inverse_point_q *points, uint8_t count,
                            int32_t temperature_q16, uint32_t *resistance_ohm)
{
    uint16_t lo, hi;
    if (resistance_ohm == NULL || !valid_table(points, count)) return false;
    if (temperature_q16 > points[0].temperature_q16) {
        *resistance_ohm = points[0].resistance_ohm;
        return true;
    }
    if (temperature_q16 < points[count - 1u].temperature_q16) {
        *resistance_ohm = points[count - 1u].resistance_ohm;
        return true;
    }
    /* Find the first knot whose temperature is <= the query. This makes an
     * exact repeated-temperature plateau choose its lowest resistance. */
    lo = 0u;
    hi = count;
    while (lo < hi) {
        uint16_t mid = (uint16_t)(lo + (hi - lo) / 2u);
        if (points[mid].temperature_q16 > temperature_q16) lo = mid + 1u;
        else hi = mid;
    }
    if (points[lo].temperature_q16 == temperature_q16) {
        *resistance_ohm = points[lo].resistance_ohm;
        return true;
    }
    {
        uint16_t left = (uint16_t)(lo - 1u);
        uint32_t offset = (uint32_t)((int64_t)points[left].temperature_q16 -
                                     temperature_q16);
        uint32_t span = (uint32_t)((int64_t)points[left].temperature_q16 -
                                   points[lo].temperature_q16);
        *resistance_ohm = interpolate(points[left].resistance_ohm,
                                      points[lo].resistance_ohm, offset, span);
    }
    return true;
}
