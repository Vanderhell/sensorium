#include <sensorium/sensorium_bldc_hall_validate_u32.h>
#include <stdint.h>

static uint32_t rng_state = UINT32_C(0x2745B1DC);

static uint32_t next_u32(void)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}

static int expected(uint32_t code)
{
    switch (code) {
    case 1u: case 2u: case 3u: case 4u: case 5u: case 6u:
        return 1;
    default:
        return 0;
    }
}

int main(void)
{
    uint32_t code;
    uint32_t i;
    for (code = 0u; code < 8u; ++code) {
        if (sensorium_bldc_hall_validate_u32(code) != (expected(code) != 0)) return 1;
    }
    if (sensorium_bldc_hall_validate_u32(UINT32_MAX)) return 2;
    if (sensorium_bldc_hall_validate_u32(UINT32_C(0x80000001))) return 3;
    for (i = 0u; i < UINT32_C(1000000); ++i) {
        code = next_u32();
        if (sensorium_bldc_hall_validate_u32(code) != (expected(code) != 0)) return 4;
    }
    return 0;
}
