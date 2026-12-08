#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sensorium/sensorium_ntc_beta_temperature_q.h>
int main(void) {
    unsigned long r, r0, beta;
    while (scanf("%lu %lu %lu", &r, &r0, &beta) == 3) {
        int32_t out = 1234567;
        int ok = sensorium_ntc_beta_temperature_q((uint32_t)r, (uint32_t)r0,
                                           (uint32_t)beta, &out);
        printf("%d %ld\n", ok, (long)out);
    }
    return 0;
}
