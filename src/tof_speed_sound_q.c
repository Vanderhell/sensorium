#include "sensorium/sensorium_tof_speed_sound_q.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

/* Estimate sound speed in dry air using c[m/s] = 331 + 0.6*T[Â°C].
 * Temperature is centi-degrees Celsius and accepted from -40Â°C through 85Â°C.
 * Output is millimetres/second. False for out-of-domain temperature or null
 * output; failure leaves output unchanged. */
bool sensorium_tof_speed_sound_q(int32_t temp_centi_c,
                           uint32_t *speed_mm_per_s)
{
    int64_t speed;
    if (speed_mm_per_s == 0 || temp_centi_c < -4000 || temp_centi_c > 8500) {
        return false;
    }
    speed = INT64_C(331000) + (int64_t)temp_centi_c * INT64_C(6);
    if (speed <= 0 || speed > UINT32_MAX) return false;
    *speed_mm_per_s = (uint32_t)speed;
    return true;
}
