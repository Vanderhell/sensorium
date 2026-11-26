#include "sensorium/sensorium_ntc_resistance_from_adc_q.h"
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

bool sensorium_ntc_resistance_from_adc_q(uint32_t adc_code,
                                  uint32_t adc_full_scale,
                                  uint32_t fixed_resistor_ohm,
                                  uint32_t *ntc_resistance_ohm)
{
    uint32_t denominator;
    uint64_t numerator, rounded;
    if (ntc_resistance_ohm == NULL || adc_full_scale == 0u ||
        adc_code > adc_full_scale || fixed_resistor_ohm == 0u ||
        adc_code == adc_full_scale) return false;
    denominator = adc_full_scale - adc_code;
    numerator = (uint64_t)fixed_resistor_ohm * adc_code;
    rounded = divide_round_even_u64(numerator, denominator);
    if (rounded > UINT32_MAX) return false;
    *ntc_resistance_ohm = (uint32_t)rounded;
    return true;
}
