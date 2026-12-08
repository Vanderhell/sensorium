#include <stddef.h>
#include <sensorium/sensorium_sensor_excitation_comp_q.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    int32_t sensor, nominal, actual, expected, output;
    int expected_ok, ok;
    while (scanf("%" SCNd32 " %" SCNd32 " %" SCNd32 " %d %" SCNd32,
                 &sensor, &nominal, &actual, &expected_ok, &expected) == 5) {
        output = INT32_C(0x12345678);
        ok = sensorium_sensor_excitation_comp_q(sensor, nominal, actual, &output) ? 1 : 0;
        if (ok != expected_ok || output != expected) return 1;
    }
    output = 123;
    if (sensorium_sensor_excitation_comp_q(1, 1, 1, NULL)) return 2;
    if (sensorium_sensor_excitation_comp_q(1, 0, 1, &output) || output != 123) return 3;
    if (sensorium_sensor_excitation_comp_q(1, 1, 0, &output) || output != 123) return 4;
    if (sensorium_sensor_excitation_comp_q(1, -1, 1, &output) || output != 123) return 5;
    if (sensorium_sensor_excitation_comp_q(1, 1, -1, &output) || output != 123) return 6;
    puts("PASS: excitation compensation validation and atomic failures");
    return 0;
}
