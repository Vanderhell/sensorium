#include "sensorium/sensorium_imu_axis_sign_flip_i32.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
bool sensorium_imu_axis_sign_flip_i32(const int32_t input[3], uint8_t axis,
                               int32_t output[3])
{
    int32_t staged[3];
    if (input == NULL || output == NULL || axis > 2u || input[axis] == INT32_MIN) return false;
    staged[0] = input[0]; staged[1] = input[1]; staged[2] = input[2];
    staged[axis] = -staged[axis];
    output[0] = staged[0]; output[1] = staged[1]; output[2] = staged[2];
    return true;
}
