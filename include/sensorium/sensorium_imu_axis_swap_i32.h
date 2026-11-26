#ifndef SENSORIUM_IMU_AXIS_SWAP_I32_H
#define SENSORIUM_IMU_AXIS_SWAP_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Swap two axes in a three-element vector. Indices must be 0..2.
 * Input/output may alias. Invalid pointers/indices leave output unchanged. */
bool sensorium_imu_axis_swap_i32(const int32_t input[3], uint8_t axis_a,
                          uint8_t axis_b, int32_t output[3]);
#ifdef __cplusplus
}
#endif

#endif
