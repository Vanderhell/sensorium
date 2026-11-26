#include "sensorium/sensorium_sensor_vote_majority_i32.h"
bool sensorium_sensor_vote_majority_i32(int32_t a, int32_t b, int32_t c, int32_t *out)
{
    int32_t result;
    if (out == 0) return false;
    if (a == b || a == c) result = a;
    else if (b == c) result = b;
    else return false;
    *out = result;
    return true;
}
