#include "sensorium/sensorium_adc_code_to_mv_i32.h"
#include <stddef.h>
#include <stdint.h>
bool sensorium_adc_code_to_mv_i32(uint32_t code, uint32_t full_scale_mv,
                            uint8_t bits, int32_t *millivolts)
{
    uint32_t maximum;
    uint64_t scaled, quotient, remainder;
    if (millivolts == NULL || full_scale_mv == 0u ||
        full_scale_mv > INT32_MAX || bits == 0u || bits > 32u) return false;
    maximum = bits == 32u ? UINT32_MAX : (UINT32_C(1) << bits) - 1u;
    if (code > maximum) return false;
    scaled = (uint64_t)code * full_scale_mv;
    quotient = scaled / maximum;
    remainder = scaled % maximum;
    if (remainder > (uint64_t)maximum - remainder ||
        (remainder == (uint64_t)maximum - remainder && (quotient & 1u) != 0u)) ++quotient;
    if (quotient > INT32_MAX) return false;
    *millivolts = (int32_t)quotient;
    return true;
}
