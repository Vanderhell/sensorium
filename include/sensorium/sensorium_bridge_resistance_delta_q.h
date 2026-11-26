#ifndef SENSORIUM_BRIDGE_RESISTANCE_DELTA_Q_H
#define SENSORIUM_BRIDGE_RESISTANCE_DELTA_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Strain-gauge model: deltaR_milliohm = Rnom_ohm * GF_Q16.16 *
 * strain_microstrain / (65536 * 1000), nearest-even. Requires positive
 * nominal resistance and gauge factor. False preserves output. */
bool sensorium_bridge_resistance_delta_q(uint16_t nominal_resistance_ohm,
                                  uint32_t gauge_factor_q16_16,
                                  int16_t strain_microstrain,
                                  int32_t *delta_resistance_milliohm);
#ifdef __cplusplus
}
#endif

#endif
