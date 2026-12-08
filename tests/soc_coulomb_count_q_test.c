#include <sensorium/sensorium_soc_coulomb_count_q.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    sensorium_soc_coulomb_state s;
#ifndef ESP_PLATFORM
    unsigned int reset;
    int32_t current;
    uint32_t initial_soc, capacity, dt, expected_soc;
    long long expected_rem;
#endif

    if (!sensorium_soc_coulomb_init(&s, UINT32_C(50) << 16, 1000)) return 1;
    if (s.soc_q16_percent != (UINT32_C(50) << 16) || s.remainder != 0) return 2;
    if (sensorium_soc_coulomb_init(&s, SENSORIUM_SOC_Q16_FULL + 1u, 1000)) return 3;
    if (sensorium_soc_coulomb_init(&s, 0, 0)) return 4;
    if (!sensorium_soc_coulomb_init(&s, 0, 1000)) return 5;
    if (!sensorium_soc_coulomb_step(&s, 1, 1)) return 6;
    if (s.soc_q16_percent != 0 || s.remainder != 6553600) return 7;
    if (!sensorium_soc_coulomb_step(&s, -1, 1)) return 8;
    if (s.soc_q16_percent != 0 || s.remainder != 0) return 9;
    if (!sensorium_soc_coulomb_init(&s, SENSORIUM_SOC_Q16_FULL, 1000)) return 10;
    if (!sensorium_soc_coulomb_step(&s, 1, 1)) return 11;
    if (s.soc_q16_percent != SENSORIUM_SOC_Q16_FULL || s.remainder != 0) return 12;
    if (!sensorium_soc_coulomb_init(&s, UINT32_C(50) << 16, 1000)) return 13;
    if (sensorium_soc_coulomb_step(&s, 1000001, 1)) return 14;
    if (s.soc_q16_percent != (UINT32_C(50) << 16) || s.remainder != 0) return 15;
    if (sensorium_soc_coulomb_step(&s, 1, 60001)) return 16;
    s.soc_q16_percent = SENSORIUM_SOC_Q16_FULL + 1u;
    if (sensorium_soc_coulomb_step(&s, 0, 0)) return 20;
    s.soc_q16_percent = 0;
    s.remainder = INT64_C(3600000000);
    if (sensorium_soc_coulomb_step(&s, 0, 0)) return 21;
    if (sensorium_soc_coulomb_step(0, 0, 0)) return 22;
#ifndef ESP_PLATFORM
    while (scanf("%u %u %u %d %u %u %lld", &reset, &initial_soc,
                 &capacity, &current, &dt, &expected_soc, &expected_rem) == 7) {
        if (reset && !sensorium_soc_coulomb_init(&s, initial_soc, capacity)) return 17;
        if (!sensorium_soc_coulomb_step(&s, current, dt)) return 18;
        if (s.soc_q16_percent != expected_soc ||
            s.remainder != (int64_t)expected_rem)
            return 19;
    }
#endif
    puts("PASS: coulomb state boundaries and oracle vectors");
    return 0;
}
