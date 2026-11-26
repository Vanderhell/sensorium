#include "sensorium/sensorium_sensor_fault_isolate3_i32.h"
static uint32_t distance_i32(int32_t a, int32_t b)
{
    if (a >= b) return (uint32_t)a - (uint32_t)b;
    return (uint32_t)b - (uint32_t)a;
}
bool sensorium_sensor_fault_isolate3_i32(int32_t value0, int32_t value1, int32_t value2,
                                  uint32_t tolerance, uint8_t *faulty_index)
{
    unsigned close01, close02, close12, count;
    uint8_t isolated;
    if (faulty_index == 0) return false;
    close01 = distance_i32(value0,value1) <= tolerance;
    close02 = distance_i32(value0,value2) <= tolerance;
    close12 = distance_i32(value1,value2) <= tolerance;
    count = close01 + close02 + close12;
    if (count != 1u) return false;
    isolated = close01 ? 2u : (close02 ? 1u : 0u);
    *faulty_index = isolated;
    return true;
}
