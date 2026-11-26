#ifndef RM_NTC_RESISTANCE_FROM_ADC_Q_H
#define RM_NTC_RESISTANCE_FROM_ADC_Q_H
#include <stdbool.h>
#include <stdint.h>

/* Ratiometric divider: fixed resistor to excitation, NTC to ground, ADC at
 * the midpoint. adc_full_scale is the maximum ADC code (not 2^N). Returns
 * resistance in whole ohms, nearest-even. Open-end code and overflow fail. */
bool pc_ntc_resistance_from_adc_q(uint32_t adc_code,
                                  uint32_t adc_full_scale,
                                  uint32_t fixed_resistor_ohm,
                                  uint32_t *ntc_resistance_ohm);
#endif
