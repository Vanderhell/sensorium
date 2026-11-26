#ifndef SENSORIUM_IMU_AXIS_SIGN_FLIP_I32_H
#define SENSORIUM_IMU_AXIS_SIGN_FLIP_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Negate one selected component of a three-axis vector. Axis must be 0..2.
 * Input/output may alias. INT32_MIN on the selected axis fails atomically. */
bool sensorium_imu_axis_sign_flip_i32(const int32_t input[3], uint8_t axis,
                               int32_t output[3]);
#ifdef __cplusplus
}
#endif

#endif
