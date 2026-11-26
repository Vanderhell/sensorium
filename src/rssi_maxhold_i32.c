#include "sensorium/sensorium_rssi_maxhold_i32.h"

#include <stddef.h>

bool sensorium_rssi_maxhold_i32(int32_t sample, int32_t *maximum)
{
    if (maximum == NULL) return false;
    if (sample > *maximum) *maximum = sample;
    return true;
}
