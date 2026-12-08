#include <assert.h>
#include <stdint.h>
#include <sensorium/sensorium_ntc_beta_temperature_q.h>
int main(void) {
    int32_t out = 7;
    assert(sensorium_ntc_beta_temperature_q(10000, 10000, 3950, &out));
    assert(out == 25 * 65536);
    assert(sensorium_ntc_beta_temperature_q(40000, 10000, 3950, &out));
    assert(out < 0);
    assert(!sensorium_ntc_beta_temperature_q(0, 10000, 3950, &out) && out < 0);
    assert(!sensorium_ntc_beta_temperature_q(10000, 0, 3950, &out) && out < 0);
    assert(!sensorium_ntc_beta_temperature_q(10000, 10000, 0, &out) && out < 0);
    assert(!sensorium_ntc_beta_temperature_q(1, 0xffffffffu, 2000, &out) && out < 0);
    assert(!sensorium_ntc_beta_temperature_q(10000, 10000, 3950, 0));
    return 0;
}
