#include <sensorium/sensorium_hall_transition_validate_u32.h>

static const uint32_t cycle[6] = { 1u, 5u, 4u, 6u, 2u, 3u };

static int expected(uint32_t previous, uint32_t current)
{
    uint32_t i, p = 6u, c = 6u;
    if (previous < 1u || previous > 6u || current < 1u || current > 6u)
        return 0;
    for (i = 0u; i < 6u; ++i) {
        if (cycle[i] == previous) p = i;
        if (cycle[i] == current) c = i;
    }
    return p == c || (c + 1u) % 6u == p || (p + 1u) % 6u == c;
}

static uint32_t random_state = UINT32_C(0x3923C0DE);

static uint32_t next_u32(void)
{
    random_state ^= random_state << 13;
    random_state ^= random_state >> 17;
    random_state ^= random_state << 5;
    return random_state;
}

int main(void)
{
    uint32_t a, b, i;
    for (a = 0u; a < 16u; ++a)
        for (b = 0u; b < 16u; ++b)
            if (sensorium_hall_transition_validate_u32(a, b) != (expected(a, b) != 0))
                return 1;
    for (i = 0u; i < UINT32_C(1000000); ++i) {
        a = next_u32();
        b = next_u32();
        if (sensorium_hall_transition_validate_u32(a, b) != (expected(a, b) != 0))
            return 2;
    }
    return 0;
}
