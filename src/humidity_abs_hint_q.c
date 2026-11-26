#include "sensorium/sensorium_humidity_abs_hint_q.h"
#include <stddef.h>

#define TEMP_MAX_CENTI_C INT16_C(5000)
#define TEMP_STEP_CENTI_C UINT32_C(50)
#define PRESSURE_MIN_PA UINT32_C(80000)
#define PRESSURE_MAX_PA UINT32_C(110000)
#define RH_MAX_BP UINT16_C(10000)
#define RHO_V_NUMERATOR UINT64_C(1000000)
#define R_VAPOR_NUMERATOR UINT64_C(4615305)
#define ENHANCEMENT_DENOMINATOR UINT64_C(10000000000)

/* Base Buck saturation pressure over pure water, centi-Pa, at 0.5 C steps. */
static const uint32_t saturation_centi_pa[] = {
    61121, 63377, 65706, 68110, 70592, 73154, 75798, 78526,
    81340, 84243, 87237, 90325, 93509, 96792, 100175, 103663,
    107258, 110962, 114778, 118710, 122760, 126931, 131226, 135649,
    140203, 144890, 149715, 154681, 159790, 165048, 170457, 176021,
    181744, 187630, 193683, 199906, 206304, 212881, 219641, 226589,
    233728, 241064, 248601, 256343, 264296, 272463, 280851, 289464,
    298307, 307385, 316703, 326268, 336084, 346157, 356493, 367097,
    377975, 389133, 400578, 412315, 424351, 436692, 449344, 462314,
    475610, 489236, 503202, 517513, 532177, 547200, 562591, 578357,
    594506, 611044, 627981, 645324, 663081, 681260, 699870, 718920,
    738418, 758372, 778791, 799686, 821064, 842935, 865309, 888194,
    911602, 935541, 960021, 985054, 1010648, 1036815, 1063566, 1090909,
    1118858, 1147422, 1176614, 1206443, 1236923
};

static uint64_t divide_round_even_u64(uint64_t numerator, uint64_t denominator)
{
    uint64_t quotient = numerator / denominator;
    uint64_t remainder = numerator % denominator;
    if (remainder > denominator - remainder ||
        (remainder == denominator - remainder && (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }
    return quotient;
}

bool sensorium_humidity_abs_hint_q(uint16_t relative_humidity_bp,
                            int16_t temperature_centi_c,
                            uint32_t pressure_pa,
                            uint32_t *output)
{
    uint32_t index, offset, base_centi_pa, enhanced_centi_pa;
    uint64_t enhancement_q1e10, temperature_kelvin_centi;
    uint64_t vapor_density_numerator, vapor_density_denominator, result;
    if (output == NULL || relative_humidity_bp > RH_MAX_BP ||
        temperature_centi_c < 0 || temperature_centi_c > TEMP_MAX_CENTI_C ||
        pressure_pa < PRESSURE_MIN_PA || pressure_pa > PRESSURE_MAX_PA) {
        return false;
    }
    index = (uint32_t)temperature_centi_c / TEMP_STEP_CENTI_C;
    offset = (uint32_t)temperature_centi_c % TEMP_STEP_CENTI_C;
    if (index == 100u) {
        base_centi_pa = saturation_centi_pa[index];
    } else {
        int64_t delta = (int64_t)saturation_centi_pa[index + 1u] -
                        (int64_t)saturation_centi_pa[index];
        uint64_t interpolated = (uint64_t)saturation_centi_pa[index] +
            divide_round_even_u64((uint64_t)(delta * (int64_t)offset),
                                  (uint64_t)TEMP_STEP_CENTI_C);
        base_centi_pa = (uint32_t)interpolated;
    }
    enhancement_q1e10 = UINT64_C(10007000000) +
                        UINT64_C(346) * (uint64_t)pressure_pa;
    enhanced_centi_pa = (uint32_t)divide_round_even_u64(
        (uint64_t)base_centi_pa * enhancement_q1e10,
        ENHANCEMENT_DENOMINATOR);
    temperature_kelvin_centi = (uint64_t)(uint16_t)temperature_centi_c +
                               UINT64_C(27315);
    vapor_density_numerator = (uint64_t)relative_humidity_bp *
                              (uint64_t)enhanced_centi_pa *
                              RHO_V_NUMERATOR;
    vapor_density_denominator = R_VAPOR_NUMERATOR *
                                temperature_kelvin_centi;
    result = divide_round_even_u64(vapor_density_numerator,
                                   vapor_density_denominator);
    *output = (uint32_t)result;
    return true;
}
