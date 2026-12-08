#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <sensorium/sensorium_ntc_table_validate_q.h>

int main(void)
{
    sensorium_ntc_table_point_q points[255];
    uint16_t i;
    for (i = 0u; i < 255u; ++i) {
        points[i].resistance_ohm = i == 0u ? 0u : (uint32_t)i;
        points[i].temperature_q16 = (int32_t)(127 - i);
    }
    points[0].temperature_q16 = INT32_MAX;
    points[254].resistance_ohm = UINT32_MAX;
    points[254].temperature_q16 = INT32_MIN;
    if (!sensorium_ntc_table_validate_q(points, 255u) ||
        sensorium_ntc_table_validate_q(points, 1u) ||
        sensorium_ntc_table_validate_q(NULL, 2u)) return 1;
    points[100].resistance_ohm = points[99].resistance_ohm;
    if (sensorium_ntc_table_validate_q(points, 255u)) return 2;
    points[100].resistance_ohm = 100u;
    points[100].temperature_q16 = points[99].temperature_q16 + 1;
    if (sensorium_ntc_table_validate_q(points, 255u)) return 3;
    puts("NTC table validator maximum count, uint32 boundaries, and invalid order PASS");
    return 0;
}
