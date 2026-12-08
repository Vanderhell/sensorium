#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <sensorium/sensorium_ntc_table_inverse_q.h>

int main(void)
{
    uint32_t out = UINT32_C(0xA5A5A5A5);
    const sensorium_ntc_inverse_point_q tie[] = {{0u, 10}, {3u, 0}};
    const sensorium_ntc_inverse_point_q plateau[] = {{0u, 10}, {1u, 10}, {3u, 0}};
    const sensorium_ntc_inverse_point_q full[] = {{0u, INT32_MAX},
                                           {UINT32_MAX, INT32_MIN}};
    const sensorium_ntc_inverse_point_q invalid[] = {{2u, 10}, {1u, 0}};
    if (!sensorium_ntc_table_inverse_q(tie, 2u, 5, &out) || out != 2u ||
        !sensorium_ntc_table_inverse_q(plateau, 3u, 10, &out) || out != 0u ||
        !sensorium_ntc_table_inverse_q(full, 2u, 0, &out) || out != UINT32_C(0x7FFFFFFF) ||
        !sensorium_ntc_table_inverse_q(full, 2u, INT32_MAX, &out) || out != 0u ||
        !sensorium_ntc_table_inverse_q(full, 2u, INT32_MIN, &out) || out != UINT32_MAX)
        return 1;
    out = UINT32_C(0xA5A5A5A5);
    if (sensorium_ntc_table_inverse_q(invalid, 2u, 5, &out) ||
        out != UINT32_C(0xA5A5A5A5) ||
        sensorium_ntc_table_inverse_q(tie, 1u, 5, &out) ||
        out != UINT32_C(0xA5A5A5A5) ||
        sensorium_ntc_table_inverse_q(tie, 2u, 5, NULL)) return 2;
    puts("NTC inverse table tie, plateau, clamp, and invalid cases PASS");
    return 0;
}
