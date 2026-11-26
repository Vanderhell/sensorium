#include "sensorium/sensorium_bridge_resistance_delta_q.h"
#include <stddef.h>

static uint64_t magnitude_i64(int64_t value)
{
    return (uint64_t)(value < 0 ? -value : value);
}

bool sensorium_bridge_resistance_delta_q(uint16_t nominal_resistance_ohm,
                                  uint32_t gauge_factor_q16_16,
                                  int16_t strain_microstrain,
                                  int32_t *delta_resistance_milliohm)
{
    const int64_t denominator = INT64_C(65536000);
    int64_t numerator;
    uint64_t magnitude, quotient, remainder;
    int64_t rounded;
    if (delta_resistance_milliohm == NULL || nominal_resistance_ohm == 0u ||
        gauge_factor_q16_16 == 0u) return false;
    numerator = (int64_t)nominal_resistance_ohm *
                (int64_t)gauge_factor_q16_16 * (int64_t)strain_microstrain;
    magnitude = magnitude_i64(numerator);
    quotient = magnitude / (uint64_t)denominator;
    remainder = magnitude % (uint64_t)denominator;
    if (remainder > (uint64_t)denominator - remainder ||
        (remainder == (uint64_t)denominator - remainder && (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }
    rounded = numerator < 0 ? -(int64_t)quotient : (int64_t)quotient;
    if (rounded < INT32_MIN || rounded > INT32_MAX) return false;
    *delta_resistance_milliohm = (int32_t)rounded;
    return true;
}
