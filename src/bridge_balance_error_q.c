#include "sensorium/sensorium_bridge_balance_error_q.h"
#include <stddef.h>

static uint64_t divide_round_even_u64(uint64_t numerator, uint64_t denominator)
{
    uint64_t quotient = numerator / denominator;
    uint64_t remainder = numerator % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }
    return quotient;
}

bool sensorium_bridge_balance_error_q(uint16_t r1_ohm, uint16_t r2_ohm,
                               uint16_t r3_ohm, uint16_t r4_ohm,
                               int32_t *balance_q16)
{
    uint64_t left_sum, right_sum, denominator, magnitude, scaled, rounded;
    int64_t numerator;
    int64_t result;
    if (balance_q16 == NULL || r1_ohm == 0u || r2_ohm == 0u ||
        r3_ohm == 0u || r4_ohm == 0u) return false;
    left_sum = (uint64_t)r1_ohm + r2_ohm;
    right_sum = (uint64_t)r3_ohm + r4_ohm;
    denominator = left_sum * right_sum;
    numerator = (int64_t)r2_ohm * r4_ohm - (int64_t)r1_ohm * r3_ohm;
    magnitude = (uint64_t)(numerator < 0 ? -numerator : numerator);
    scaled = magnitude * UINT64_C(65536);
    rounded = divide_round_even_u64(scaled, denominator);
    result = numerator < 0 ? -(int64_t)rounded : (int64_t)rounded;
    if (result < -INT64_C(65536) || result > INT64_C(65536)) return false;
    *balance_q16 = (int32_t)result;
    return true;
}
