#ifndef SENSORIUM_NTC_TABLE_INVERSE_Q_H
#define SENSORIUM_NTC_TABLE_INVERSE_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct sensorium_ntc_inverse_point_q {
    uint32_t resistance_ohm;
    int32_t temperature_q16;
} sensorium_ntc_inverse_point_q;

/* Invert a validated monotone NTC table: temperature Q16.16 Celsius to
 * nearest-even whole-ohm resistance. Clamp outside endpoints; exact plateaus
 * select the lowest resistance knot. */
bool sensorium_ntc_table_inverse_q(const sensorium_ntc_inverse_point_q *points, uint8_t count,
                            int32_t temperature_q16, uint32_t *resistance_ohm);
#ifdef __cplusplus
}
#endif

#endif
