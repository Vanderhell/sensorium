#include "sensorium/sensorium_ntc_supply_comp_q.h"
#include <stddef.h>

static uint64_t divide_round_even(uint64_t numerator, uint64_t denominator)
{
    uint64_t quotient = numerator / denominator;
    uint64_t remainder = numerator % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & UINT64_C(1)) != 0u))
        ++quotient;
    return quotient;
}

bool sensorium_ntc_supply_comp_q(uint16_t adc_code, uint16_t adc_full_scale,
                          uint16_t adc_reference_mv,
                          uint16_t divider_supply_mv,
                          uint32_t *divider_ratio_q16)
{
    uint64_t numerator, denominator, ratio;
    if (divider_ratio_q16 == NULL || adc_full_scale == 0u ||
        adc_code > adc_full_scale || adc_reference_mv == 0u ||
        divider_supply_mv == 0u) return false;
    numerator = (uint64_t)adc_code * adc_reference_mv * UINT64_C(65536);
    denominator = (uint64_t)adc_full_scale * divider_supply_mv;
    if (numerator > denominator * UINT64_C(65536)) return false;
    ratio = divide_round_even(numerator, denominator);
    if (ratio > UINT32_C(65536)) return false;
    *divider_ratio_q16 = (uint32_t)ratio;
    return true;
}
