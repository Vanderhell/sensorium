#ifndef SENSORIUM_SENSOR_EXCITATION_COMP_Q_H
#define SENSORIUM_SENSOR_EXCITATION_COMP_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Correct a signed Q16.16 sensor value by nominal/actual positive excitation.
 * Uses one nearest-even rounding. Failure preserves *compensated_q16_16. */
bool sensorium_sensor_excitation_comp_q(int32_t sensor_q16_16,
                                 int32_t nominal_excitation_q16_16,
                                 int32_t actual_excitation_q16_16,
                                 int32_t *compensated_q16_16);
#ifdef __cplusplus
}
#endif

#endif
