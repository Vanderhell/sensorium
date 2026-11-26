#ifndef RM_NTC_TABLE_INVERSE_Q_H
#define RM_NTC_TABLE_INVERSE_Q_H
#include <stdbool.h>
#include <stdint.h>

typedef struct pc_ntc_inverse_point_q {
    uint32_t resistance_ohm;
    int32_t temperature_q16;
} pc_ntc_inverse_point_q;

/* Invert a validated monotone NTC table: temperature Q16.16 Celsius to
 * nearest-even whole-ohm resistance. Clamp outside endpoints; exact plateaus
 * select the lowest resistance knot. */
bool pc_ntc_table_inverse_q(const pc_ntc_inverse_point_q *points, uint8_t count,
                            int32_t temperature_q16, uint32_t *resistance_ohm);
#endif
