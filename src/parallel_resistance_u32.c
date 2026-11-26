#include "sensorium/sensorium_parallel_resistance_u32.h"
#include <stddef.h>

bool sensorium_parallel_resistance_u32(uint32_t resistor_a_ohm,
                                uint32_t resistor_b_ohm,
                                uint32_t *equivalent_ohm)
{
    uint64_t numerator, denominator, quotient, remainder;
    if (equivalent_ohm == NULL) return false;
    if (resistor_a_ohm == 0u || resistor_b_ohm == 0u) {
        *equivalent_ohm = 0u;
        return true;
    }
    numerator = (uint64_t)resistor_a_ohm * resistor_b_ohm;
    denominator = (uint64_t)resistor_a_ohm + resistor_b_ohm;
    quotient = numerator / denominator;
    remainder = numerator % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & UINT64_C(1)) != 0u))
        ++quotient;
    if (quotient > UINT32_MAX) return false;
    *equivalent_ohm = (uint32_t)quotient;
    return true;
}
