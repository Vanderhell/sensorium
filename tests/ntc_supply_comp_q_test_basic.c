#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <sensorium/sensorium_ntc_supply_comp_q.h>

int main(void)
{
    uint32_t out = UINT32_C(0xA5A5A5A5);
    if (!sensorium_ntc_supply_comp_q(2048u, 4095u, 3300u, 3300u, &out) ||
        out != 32776u ||
        !sensorium_ntc_supply_comp_q(1861u, 4095u, 3300u, 3000u, &out) ||
        out != 32762u ||
        !sensorium_ntc_supply_comp_q(4095u, 4095u, 3000u, 3000u, &out) ||
        out != 65536u) return 1;
    out = UINT32_C(0xA5A5A5A5);
    if (sensorium_ntc_supply_comp_q(1u, 1u, 2u, 1u, &out) ||
        out != UINT32_C(0xA5A5A5A5) ||
        sensorium_ntc_supply_comp_q(0u, 0u, 1u, 1u, &out) ||
        out != UINT32_C(0xA5A5A5A5) ||
        sensorium_ntc_supply_comp_q(1u, 1u, 1u, 1u, NULL)) return 2;
    puts("NTC supply correction Q16 boundaries, non-ratiometric and invalid cases PASS");
    return 0;
}
