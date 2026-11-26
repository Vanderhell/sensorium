#include "sensorium/sensorium_ntc_lookup_adc_u32.h"
#include <stddef.h>

static int valid_table(const sensorium_ntc_adc_point_u32 *points, uint8_t count)
{
    uint16_t i;
    if (points == NULL || count < 2u) return 0;
    for (i = 1u; i < count; ++i) {
        if (points[i - 1u].temperature_q16 >= points[i].temperature_q16 ||
            points[i - 1u].adc_code < points[i].adc_code)
            return 0;
    }
    return 1;
}

static uint32_t interpolate(uint32_t y0, uint32_t y1,
                            uint32_t offset, uint32_t span)
{
    uint64_t magnitude = y0 >= y1 ? (uint64_t)y0 - y1 : (uint64_t)y1 - y0;
    uint64_t product = magnitude * offset;
    uint64_t q = product / span;
    uint64_t rem = product % span;
    uint64_t value = y0 >= y1 ? (uint64_t)y0 - q : (uint64_t)y0 + q;
    if (rem > (uint64_t)span - rem ||
        (rem == (uint64_t)span - rem && (value & UINT64_C(1)) != 0u)) {
        if (y0 >= y1) --value;
        else ++value;
    }
    return (uint32_t)value;
}

bool sensorium_ntc_lookup_adc_u32(const sensorium_ntc_adc_point_u32 *points, uint8_t count,
                           int32_t temperature_q16, uint32_t *adc_code)
{
    uint16_t lo, hi;
    uint8_t segment;
    if (adc_code == NULL || !valid_table(points, count)) return false;
    if (temperature_q16 <= points[0].temperature_q16) {
        *adc_code = points[0].adc_code;
        return true;
    }
    if (temperature_q16 >= points[count - 1u].temperature_q16) {
        *adc_code = points[count - 1u].adc_code;
        return true;
    }
    lo = 0u;
    hi = count;
    while (lo < hi) {
        uint16_t mid = (uint16_t)(lo + (hi - lo) / 2u);
        if (points[mid].temperature_q16 <= temperature_q16) lo = mid + 1u;
        else hi = mid;
    }
    segment = (uint8_t)(lo - 1u);
    *adc_code = interpolate(
        points[segment].adc_code, points[segment + 1u].adc_code,
        (uint32_t)((int64_t)temperature_q16 - points[segment].temperature_q16),
        (uint32_t)((int64_t)points[segment + 1u].temperature_q16 -
                   points[segment].temperature_q16));
    return true;
}
