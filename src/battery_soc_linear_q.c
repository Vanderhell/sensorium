#include "sensorium/sensorium_battery_soc_linear_q.h"
#include <stddef.h>
bool sensorium_battery_soc_linear_q(uint32_t voltage_mv, uint32_t empty_mv,
                             uint32_t full_mv, uint32_t *soc_q16)
{
    if (soc_q16 == NULL || empty_mv >= full_mv) return false;
    if (voltage_mv <= empty_mv) { *soc_q16 = 0u; return true; }
    if (voltage_mv >= full_mv) { *soc_q16 = 65536u; return true; }
    uint64_t numerator = (uint64_t)(voltage_mv - empty_mv) * 65536u;
    uint32_t denominator = full_mv - empty_mv;
    uint64_t quotient = numerator / denominator;
    uint64_t remainder = numerator % denominator;
    if (remainder > (uint64_t)denominator / 2u ||
        ((denominator & 1u) == 0u && remainder == denominator / 2u &&
         (quotient & 1u) != 0u)) ++quotient;
    *soc_q16 = (uint32_t)quotient;
    return true;
}
