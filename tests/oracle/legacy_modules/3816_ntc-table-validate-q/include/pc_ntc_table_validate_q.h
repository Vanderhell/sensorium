#ifndef RM_NTC_TABLE_VALIDATE_Q_H
#define RM_NTC_TABLE_VALIDATE_Q_H
#include <stdbool.h>
#include <stdint.h>

typedef struct pc_ntc_table_point_q {
    uint32_t resistance_ohm;
    int32_t temperature_q16;
} pc_ntc_table_point_q;

/* Validate a resistance-to-temperature NTC table: 2..255 entries,
 * resistance strictly increasing and temperature nonincreasing. */
bool pc_ntc_table_validate_q(const pc_ntc_table_point_q *points,
                             uint8_t count);
#endif
