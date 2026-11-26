#include "sensorium/sensorium_pressure_altitude_hint_q.h"
#include <stddef.h>

#define PRESSURE_MIN_PA UINT32_C(22633)
#define PRESSURE_MAX_PA UINT32_C(101325)
#define TABLE_PRESSURE_ORIGIN_PA UINT32_C(22632)
#define PRESSURE_STEP_PA UINT32_C(500)
#define REGULAR_INTERVALS 157u

static const int32_t altitude_mm[] = {
    11000011, 10861145, 10724689, 10590550, 10458644, 10328888, 10201206, 10075525,
    9951777, 9829895, 9709819, 9591490, 9474851, 9359851, 9246437, 9134563,
    9024182, 8915251, 8807727, 8701571, 8596743, 8493209, 8390932, 8289879,
    8190018, 8091317, 7993747, 7897280, 7801887, 7707544, 7614223, 7521901,
    7430554, 7340160, 7250695, 7162141, 7074475, 6987678, 6901732, 6816617,
    6732316, 6648813, 6566089, 6484129, 6402918, 6322441, 6242682, 6163627,
    6085264, 6007578, 5930556, 5854186, 5778456, 5703354, 5628868, 5554987,
    5481701, 5408998, 5336869, 5265303, 5194291, 5123823, 5053890, 4984483,
    4915593, 4847211, 4779330, 4711941, 4645037, 4578609, 4512650, 4447153,
    4382111, 4317516, 4253362, 4189642, 4126350, 4063479, 4001023, 3938975,
    3877331, 3816084, 3755229, 3694759, 3634671, 3574957, 3515613, 3456635,
    3398016, 3339752, 3281839, 3224271, 3167045, 3110155, 3053597, 2997367,
    2941461, 2885875, 2830604, 2775644, 2720992, 2666644, 2612596, 2558844,
    2505385, 2452215, 2399331, 2346730, 2294407, 2242360, 2190586, 2139080,
    2087842, 2036866, 1986150, 1935692, 1885487, 1835535, 1785831, 1736373,
    1687158, 1638183, 1589447, 1540946, 1492678, 1444640, 1396830, 1349245,
    1301884, 1254744, 1207822, 1161116, 1114624, 1068345, 1022275, 976412,
    930756, 885302, 840051, 794998, 750144, 705485, 661019, 616746,
    572662, 528767, 485058, 441534, 398193, 355032, 312052, 269249,
    226623, 184171, 141892, 99785, 57847, 16078, 0
};

static int64_t divide_round_even(int64_t numerator, uint32_t denominator)
{
    uint64_t magnitude = numerator < 0 ? (uint64_t)(-numerator)
                                       : (uint64_t)numerator;
    uint64_t divisor = (uint64_t)denominator;
    uint64_t quotient = magnitude / divisor;
    uint64_t remainder = magnitude % divisor;
    if (remainder > divisor - remainder ||
        (remainder == divisor - remainder && (quotient & UINT64_C(1)) != 0u)) {
        ++quotient;
    }
    return numerator < 0 ? -(int64_t)quotient : (int64_t)quotient;
}

bool sensorium_pressure_altitude_hint_q(uint32_t pressure_pa, int32_t *output)
{
    uint32_t relative, index, offset, span;
    int64_t delta, correction, result;
    if (output == NULL || pressure_pa < PRESSURE_MIN_PA ||
        pressure_pa > PRESSURE_MAX_PA) {
        return false;
    }
    if (pressure_pa == PRESSURE_MAX_PA) {
        *output = 0;
        return true;
    }
    relative = pressure_pa - TABLE_PRESSURE_ORIGIN_PA;
    index = relative / PRESSURE_STEP_PA;
    offset = relative % PRESSURE_STEP_PA;
    span = PRESSURE_STEP_PA;
    if (index >= REGULAR_INTERVALS) {
        index = REGULAR_INTERVALS;
        offset = pressure_pa - (TABLE_PRESSURE_ORIGIN_PA +
                                REGULAR_INTERVALS * PRESSURE_STEP_PA);
        span = PRESSURE_MAX_PA - (TABLE_PRESSURE_ORIGIN_PA +
                                  REGULAR_INTERVALS * PRESSURE_STEP_PA);
    }
    delta = (int64_t)altitude_mm[index + 1u] -
            (int64_t)altitude_mm[index];
    correction = divide_round_even(delta * (int64_t)offset, span);
    result = (int64_t)altitude_mm[index] + correction;
    *output = (int32_t)result;
    return true;
}
