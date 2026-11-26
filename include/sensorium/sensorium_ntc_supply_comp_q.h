#ifndef SENSORIUM_NTC_SUPPLY_COMP_Q_H
#define SENSORIUM_NTC_SUPPLY_COMP_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Correct a thermistor divider ratio when ADC reference and divider excitation
 * differ. Inputs use max-code full-scale and millivolts; output is UQ16.16. */
bool sensorium_ntc_supply_comp_q(uint16_t adc_code, uint16_t adc_full_scale,
                          uint16_t adc_reference_mv,
                          uint16_t divider_supply_mv,
                          uint32_t *divider_ratio_q16);
#ifdef __cplusplus
}
#endif

#endif
