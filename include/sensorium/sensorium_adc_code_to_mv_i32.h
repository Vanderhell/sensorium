#ifndef SENSORIUM_ADC_CODE_TO_MV_I32_H
#define SENSORIUM_ADC_CODE_TO_MV_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Map an unsigned N-bit unipolar ADC code to [0,full_scale_mv].
 * Full scale voltage maps to max code. Round nearest, ties to even. */
bool sensorium_adc_code_to_mv_i32(uint32_t code, uint32_t full_scale_mv,
                            uint8_t bits, int32_t *millivolts);
#ifdef __cplusplus
}
#endif

#endif
