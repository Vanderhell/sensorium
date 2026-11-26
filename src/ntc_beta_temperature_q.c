#include "sensorium/sensorium_ntc_beta_temperature_q.h"
#include <math.h>
#include <limits.h>

bool sensorium_ntc_beta_temperature_q(uint32_t resistance_ohm,
                               uint32_t reference_resistance_ohm,
                               uint32_t beta_kelvin,
                               int32_t *temperature_q16)
{
    const double t0_kelvin = 298.15;
    double inverse_kelvin;
    double kelvin;
    double celsius_q16;
    double rounded;

    if (temperature_q16 == 0 || resistance_ohm == 0 ||
        reference_resistance_ohm == 0 || beta_kelvin == 0) {
        return false;
    }
    inverse_kelvin = 1.0 / t0_kelvin +
        log((double)resistance_ohm / (double)reference_resistance_ohm) /
        (double)beta_kelvin;
    if (!(inverse_kelvin > 0.0)) {
        return false;
    }
    kelvin = 1.0 / inverse_kelvin;
    celsius_q16 = (kelvin - 273.15) * 65536.0;
    if (!(celsius_q16 >= (double)INT32_MIN - 0.5 &&
          celsius_q16 <= (double)INT32_MAX + 0.5)) {
        return false;
    }
    rounded = celsius_q16 < 0.0 ? ceil(celsius_q16 - 0.5) :
                                   floor(celsius_q16 + 0.5);
    if (rounded < (double)INT32_MIN || rounded > (double)INT32_MAX) {
        return false;
    }
    *temperature_q16 = (int32_t)rounded;
    return true;
}
