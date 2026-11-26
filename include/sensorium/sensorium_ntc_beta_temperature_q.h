#ifndef SENSORIUM_NTC_BETA_TEMPERATURE_Q_H
#define SENSORIUM_NTC_BETA_TEMPERATURE_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Convert NTC resistance to Celsius Q16.16 using the Beta model, T0=25 C.
 * Resistance values are positive integer ohms; beta_kelvin is positive.
 * Returns false and preserves *temperature_q16 on invalid input or range error.
 * Requires the C math library. */
bool sensorium_ntc_beta_temperature_q(uint32_t resistance_ohm,
                               uint32_t reference_resistance_ohm,
                               uint32_t beta_kelvin,
                               int32_t *temperature_q16);
#ifdef __cplusplus
}
#endif

#endif
