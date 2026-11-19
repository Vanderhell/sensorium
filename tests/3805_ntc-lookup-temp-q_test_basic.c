#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include "pc_ntc_lookup_temp_q.h"

int main(void)
{
    int32_t out;
    const pc_ntc_temp_point_q ties_even[] = {{0u, 0}, {2u, -1}};
    const pc_ntc_temp_point_q ties_odd[] = {{0u, 0}, {2u, -3}};
    const pc_ntc_temp_point_q wide[] = {{0u, INT32_MAX}, {UINT32_MAX, INT32_MIN}};
    const pc_ntc_temp_point_q invalid_x[] = {{1u, 10}, {1u, 0}};
    const pc_ntc_temp_point_q invalid_y[] = {{1u, 0}, {2u, 1}};
    if (!pc_ntc_lookup_temp_q(ties_even, 2u, 1u, &out) || out != 0 ||
        !pc_ntc_lookup_temp_q(ties_odd, 2u, 1u, &out) || out != -2 ||
        !pc_ntc_lookup_temp_q(wide, 2u, UINT32_C(0x80000000), &out) || out != -1 ||
        !pc_ntc_lookup_temp_q(wide, 2u, 0u, &out) || out != INT32_MAX ||
        !pc_ntc_lookup_temp_q(wide, 2u, UINT32_MAX, &out) || out != INT32_MIN)
        return 1;
    out = 123;
    if (pc_ntc_lookup_temp_q(invalid_x, 2u, 1u, &out) || out != 123 ||
        pc_ntc_lookup_temp_q(invalid_y, 2u, 1u, &out) || out != 123 ||
        pc_ntc_lookup_temp_q(wide, 1u, 1u, &out) || out != 123 ||
        pc_ntc_lookup_temp_q(wide, 2u, 1u, NULL)) return 2;
    puts("NTC lookup full-range, tie, clamp, and invalid-table cases PASS");
    return 0;
}
