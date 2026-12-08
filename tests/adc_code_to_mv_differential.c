#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <sensorium/sensorium_adc_code_to_mv_i32.h>

#define CHECK(condition) do { if (!(condition)) return __LINE__; } while (0)

static uint32_t next_u32(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

/* Independent exact oracle: binary-search the floor of numerator/denominator,
 * then compare distances to the adjacent integer instead of dividing. */
static uint32_t reference_round_ratio(uint32_t code, uint32_t full_scale,
                                      uint32_t maximum)
{
    const uint64_t numerator = (uint64_t)code * full_scale;
    uint64_t low = 0u;
    uint64_t high = (uint64_t)full_scale + 1u;
    uint64_t remainder;
    uint64_t upper_distance;

    while (low + 1u < high) {
        const uint64_t middle = low + (high - low) / 2u;
        if (middle * maximum <= numerator) low = middle;
        else high = middle;
    }
    remainder = numerator - low * maximum;
    upper_distance = (uint64_t)maximum - remainder;
    if (remainder > upper_distance ||
        (remainder == upper_distance && (low & 1u) != 0u)) {
        ++low;
    }
    return (uint32_t)low;
}

static uint32_t width_max(uint8_t bits)
{
    return bits == 32u ? UINT32_MAX : (UINT32_C(1) << bits) - 1u;
}

int main(void)
{
    uint32_t seed = UINT32_C(0x7f4a7c15);
    unsigned iteration;
    uint8_t bits;
    int32_t output;

    for (bits = 1u; bits <= 32u; ++bits) {
        const uint32_t maximum = width_max(bits);
        const uint32_t full_scales[] = {1u, 2u, 3u, 32767u,
                                        (uint32_t)INT32_MAX};
        size_t scale_index;
        for (scale_index = 0u;
             scale_index < sizeof(full_scales) / sizeof(full_scales[0]);
             ++scale_index) {
            const uint32_t full_scale = full_scales[scale_index];
            const uint32_t codes[] = {0u, 1u, maximum / 2u,
                                       maximum > 0u ? maximum - 1u : 0u,
                                       maximum};
            size_t code_index;
            for (code_index = 0u;
                 code_index < sizeof(codes) / sizeof(codes[0]);
                 ++code_index) {
                const uint32_t code = codes[code_index];
                output = -1;
                CHECK(sensorium_adc_code_to_mv_i32(code, full_scale, bits,
                                                   &output));
                CHECK(output == (int32_t)reference_round_ratio(
                                    code, full_scale, maximum));
            }
        }
    }

    for (iteration = 0u; iteration < 100000u; ++iteration) {
        const uint8_t width = (uint8_t)(iteration % 32u + 1u);
        const uint32_t maximum = width_max(width);
        const uint32_t code = next_u32(&seed) & maximum;
        uint32_t full_scale = next_u32(&seed) & (uint32_t)INT32_MAX;
        if (full_scale == 0u) full_scale = 1u;
        output = -123;
        CHECK(sensorium_adc_code_to_mv_i32(code, full_scale, width, &output));
        CHECK(output == (int32_t)reference_round_ratio(
                            code, full_scale, maximum));
    }

    output = 91;
    CHECK(!sensorium_adc_code_to_mv_i32(0u, 1u, 0u, &output) && output == 91);
    CHECK(!sensorium_adc_code_to_mv_i32(0u, 1u, 33u, &output) && output == 91);
    CHECK(!sensorium_adc_code_to_mv_i32(0u, 0u, 1u, &output) && output == 91);
    CHECK(!sensorium_adc_code_to_mv_i32(0u, (uint32_t)INT32_MAX + 1u,
                                        1u, &output) && output == 91);
    CHECK(!sensorium_adc_code_to_mv_i32(2u, 1u, 1u, &output) && output == 91);
    CHECK(!sensorium_adc_code_to_mv_i32(0u, 1u, 1u, NULL));
    return 0;
}
