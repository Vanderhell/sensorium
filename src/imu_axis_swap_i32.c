#include "sensorium/sensorium_imu_axis_swap_i32.h"
#include <stddef.h>
#include <stdint.h>
bool sensorium_imu_axis_swap_i32(const int32_t input[3], uint8_t axis_a,
                          uint8_t axis_b, int32_t output[3])
{
    int32_t staged[3];
    if (input == NULL || output == NULL || axis_a > 2u || axis_b > 2u) return false;
    staged[0] = input[0]; staged[1] = input[1]; staged[2] = input[2];
    { const int32_t t = staged[axis_a]; staged[axis_a] = staged[axis_b]; staged[axis_b] = t; }
    output[0] = staged[0]; output[1] = staged[1]; output[2] = staged[2];
    return true;
}
