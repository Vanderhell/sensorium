#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <sensorium/sensorium_bridge_balance_error_q.h>
#include <sensorium/sensorium_bridge_resistance_delta_q.h>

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

static uint64_t magnitude_i64(int64_t value)
{
    return value < 0 ? (uint64_t)(-(value + 1)) + 1u : (uint64_t)value;
}

/* Independent quotient oracle: binary-search the integer result, then round
 * by exact distances to the neighboring representable integers. */
static int32_t reference_balance(uint16_t r1, uint16_t r2,
                                 uint16_t r3, uint16_t r4)
{
    const uint64_t left = (uint64_t)r1 + r2;
    const uint64_t right = (uint64_t)r3 + r4;
    const uint64_t denominator = left * right;
    const int64_t signed_numerator = (int64_t)r2 * r4 - (int64_t)r1 * r3;
    const uint64_t numerator = magnitude_i64(signed_numerator) * 65536u;
    uint64_t low = 0u;
    uint64_t high = 65537u;
    uint64_t remainder;
    const bool negative = signed_numerator < 0;

    while (low + 1u < high) {
        const uint64_t middle = low + (high - low) / 2u;
        if (middle * denominator <= numerator) low = middle;
        else high = middle;
    }
    remainder = numerator - low * denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (low & 1u) != 0u)) {
        ++low;
    }
    return negative ? -(int32_t)low : (int32_t)low;
}

static bool reference_resistance_delta(uint16_t nominal, uint32_t gauge,
                                       int16_t strain, int32_t *result)
{
    const uint64_t denominator = UINT64_C(65536000);
    const bool negative = strain < 0;
    const uint64_t strain_magnitude = negative
        ? (uint64_t)(-(int32_t)strain) : (uint64_t)strain;
    const uint64_t numerator = (uint64_t)nominal * gauge * strain_magnitude;
    const uint64_t limit = negative ? UINT64_C(2147483648)
                                    : UINT64_C(2147483647);
    uint64_t low = 0u;
    uint64_t high = limit + 1u;
    uint64_t remainder;

    if (numerator >= (limit + 1u) * denominator) return false;
    while (low + 1u < high) {
        const uint64_t middle = low + (high - low) / 2u;
        if (middle * denominator <= numerator) low = middle;
        else high = middle;
    }
    remainder = numerator - low * denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (low & 1u) != 0u)) {
        ++low;
    }
    if (low > limit) return false;
    *result = (int32_t)(negative ? -(int64_t)low : (int64_t)low);
    return true;
}

static void check_balance(uint16_t r1, uint16_t r2,
                          uint16_t r3, uint16_t r4, int *failure)
{
    int32_t output = INT32_C(0x13579bdf);
    const int32_t expected = reference_balance(r1, r2, r3, r4);
    if (!sensorium_bridge_balance_error_q(r1, r2, r3, r4, &output) ||
        output != expected) *failure = 1;
}

static void check_delta(uint16_t nominal, uint32_t gauge, int16_t strain,
                        int *failure)
{
    int32_t expected = 0;
    int32_t output = INT32_C(0x13579bdf);
    const bool expected_ok = reference_resistance_delta(
        nominal, gauge, strain, &expected);
    const bool actual_ok = sensorium_bridge_resistance_delta_q(
        nominal, gauge, strain, &output);
    if (actual_ok != expected_ok ||
        (actual_ok && output != expected) ||
        (!actual_ok && output != INT32_C(0x13579bdf))) *failure = 1;
}

int main(void)
{
    static const uint16_t arm_values[] = {1u, 2u, 3u, 32767u,
                                         65534u, UINT16_MAX};
    static const uint16_t nominal_values[] = {1u, 3u, 120u, UINT16_MAX};
    static const uint32_t gauge_values[] = {1u, 32768u, 65536u, UINT32_MAX};
    static const int16_t strain_values[] = {INT16_MIN, -1000, -1, 0, 1, 1000,
                                           INT16_MAX};
    uint32_t seed = UINT32_C(0x3c6ef372);
    unsigned iteration;
    size_t i, j, k, m;
    int failure = 0;
    int32_t output;

    for (i = 0u; i < sizeof(arm_values) / sizeof(arm_values[0]); ++i)
        for (j = 0u; j < sizeof(arm_values) / sizeof(arm_values[0]); ++j)
            for (k = 0u; k < sizeof(arm_values) / sizeof(arm_values[0]); ++k)
                for (m = 0u; m < sizeof(arm_values) / sizeof(arm_values[0]); ++m)
                    check_balance(arm_values[i], arm_values[j],
                                  arm_values[k], arm_values[m], &failure);

    for (i = 0u; i < sizeof(nominal_values) / sizeof(nominal_values[0]); ++i)
        for (j = 0u; j < sizeof(gauge_values) / sizeof(gauge_values[0]); ++j)
            for (k = 0u; k < sizeof(strain_values) / sizeof(strain_values[0]); ++k)
                check_delta(nominal_values[i], gauge_values[j],
                            strain_values[k], &failure);
    CHECK(failure == 0);

    for (iteration = 0u; iteration < 100000u; ++iteration) {
        uint16_t arms[4];
        uint16_t nominal = (uint16_t)next_u32(&seed);
        uint32_t gauge = next_u32(&seed);
        const uint16_t raw_strain = (uint16_t)next_u32(&seed);
        const int32_t signed_strain = raw_strain <= (uint16_t)INT16_MAX
            ? (int32_t)raw_strain : (int32_t)raw_strain - INT32_C(65536);
        const int16_t strain = (int16_t)signed_strain;
        for (i = 0u; i < 4u; ++i) {
            arms[i] = (uint16_t)next_u32(&seed);
            if (arms[i] == 0u) arms[i] = 1u;
        }
        if (nominal == 0u) nominal = 1u;
        if (gauge == 0u) gauge = 1u;
        check_balance(arms[0], arms[1], arms[2], arms[3], &failure);
        check_delta(nominal, gauge, strain, &failure);
        CHECK(failure == 0);
    }

    output = 71;
    CHECK(!sensorium_bridge_balance_error_q(0u, 1u, 1u, 1u, &output) &&
          output == 71);
    CHECK(!sensorium_bridge_balance_error_q(1u, 1u, 1u, 1u, NULL));
    CHECK(!sensorium_bridge_resistance_delta_q(0u, 1u, 1, &output) &&
          output == 71);
    CHECK(!sensorium_bridge_resistance_delta_q(1u, 0u, 1, &output) &&
          output == 71);
    CHECK(!sensorium_bridge_resistance_delta_q(1u, 1u, 1, NULL));
    return 0;
}
