#include "sensorium/sensorium_rssi_minhold_i32.h"

#include <stddef.h>

bool sensorium_rssi_minhold_i32(int32_t sample, int32_t *minimum)
{
    if (minimum == NULL) return false;
    if (sample < *minimum) *minimum = sample;
    return true;
}
