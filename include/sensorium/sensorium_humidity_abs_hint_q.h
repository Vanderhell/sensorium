#ifndef SENSORIUM_HUMIDITY_ABS_HINT_Q_H
#define SENSORIUM_HUMIDITY_ABS_HINT_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Buck water-vapor model: RH basis points, temperature centi-C, pressure Pa;
 * output absolute humidity mg/m^3. False on invalid domain/null, preserving output. */
bool sensorium_humidity_abs_hint_q(uint16_t relative_humidity_bp,
                            int16_t temperature_centi_c,
                            uint32_t pressure_pa,
                            uint32_t *absolute_humidity_mg_m3);
#ifdef __cplusplus
}
#endif

#endif
