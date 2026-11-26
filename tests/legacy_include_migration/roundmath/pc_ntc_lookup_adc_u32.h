#ifndef RM_NTC_LOOKUP_ADC_U32_H
#define RM_NTC_LOOKUP_ADC_U32_H
#include <stdbool.h>
#include <stdint.h>

typedef struct pc_ntc_adc_point_u32 {
    int32_t temperature_q16;
    uint32_t adc_code;
} pc_ntc_adc_point_u32;

/* Invert a calibrated NTC temperature-to-ADC table. Temperatures must strictly
 * increase and ADC codes must not increase. Outside temperatures clamp to an
 * endpoint. count is 2..255; invalid tables preserve output. */
bool pc_ntc_lookup_adc_u32(const pc_ntc_adc_point_u32 *points, uint8_t count,
                           int32_t temperature_q16, uint32_t *adc_code);
#endif
