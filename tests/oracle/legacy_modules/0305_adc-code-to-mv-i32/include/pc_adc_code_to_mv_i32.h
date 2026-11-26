#ifndef RM_ADC_CODE_TO_MV_I32_H
#define RM_ADC_CODE_TO_MV_I32_H
#include <stdbool.h>
#include <stdint.h>
/* Map an unsigned N-bit unipolar ADC code to [0,full_scale_mv].
 * Full scale voltage maps to max code. Round nearest, ties to even. */
bool pc_adc_code_to_mv_i32(uint32_t code, uint32_t full_scale_mv,
                            uint8_t bits, int32_t *millivolts);
#endif
