#ifndef SENSORIUM_SENSOR_FAULT_ISOLATE3_I32_H
#define SENSORIUM_SENSOR_FAULT_ISOLATE3_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Isolate the unpaired sensor only when exactly one pair is within tolerance. */
bool sensorium_sensor_fault_isolate3_i32(int32_t value0, int32_t value1, int32_t value2,
                                  uint32_t tolerance, uint8_t *faulty_index);
#ifdef __cplusplus
}
#endif

#endif
