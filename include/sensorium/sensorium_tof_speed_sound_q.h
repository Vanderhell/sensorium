/* Dry-air approximation: speed_mm_per_s = 331000 + 6 * temperature_centi_c.
 * Valid temperature is -4000..8500 centi-degrees Celsius. */
#ifndef SENSORIUM_TOF_SPEED_SOUND_Q_H
#define SENSORIUM_TOF_SPEED_SOUND_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
bool sensorium_tof_speed_sound_q(int32_t temp_centi_c,
                           uint32_t *speed_mm_per_s);
#ifdef __cplusplus
}
#endif

#endif
