#include "sensorium/sensorium_ntc_table_validate_q.h"

bool sensorium_ntc_table_validate_q(const sensorium_ntc_table_point_q *points,
                             uint8_t count)
{
    uint16_t i;
    if (points == 0 || count < 2u) return false;
    for (i = 1u; i < count; ++i) {
        if (points[i - 1u].resistance_ohm >= points[i].resistance_ohm ||
            points[i - 1u].temperature_q16 < points[i].temperature_q16)
            return false;
    }
    return true;
}
