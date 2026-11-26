#include "sensorium/sensorium_sensor_excitation_comp_q.h"
#include <stddef.h>

bool sensorium_sensor_excitation_comp_q(int32_t sensor_q16_16,
                                 int32_t nominal_excitation_q16_16,
                                 int32_t actual_excitation_q16_16,
                                 int32_t *compensated_q16_16)
{
    int64_t numerator;
    uint64_t magnitude, denominator, quotient, remainder;
    bool negative;

    if (compensated_q16_16 == NULL || nominal_excitation_q16_16 <= 0 ||
        actual_excitation_q16_16 <= 0) return false;

    numerator = (int64_t)sensor_q16_16 * nominal_excitation_q16_16;
    negative = numerator < 0;
    magnitude = negative ? (uint64_t)(-numerator) : (uint64_t)numerator;
    denominator = (uint64_t)actual_excitation_q16_16;
    quotient = magnitude / denominator;
    remainder = magnitude % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & 1u) != 0u)) {
        ++quotient;
    }
    if ((!negative && quotient > (uint64_t)INT32_MAX) ||
        (negative && quotient > (uint64_t)INT32_MAX + 1u)) return false;
    *compensated_q16_16 = negative
        ? (int32_t)(-(int64_t)quotient) : (int32_t)quotient;
    return true;
}
