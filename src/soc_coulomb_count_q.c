#include "sensorium/sensorium_soc_coulomb_count_q.h"

#define SENSORIUM_SOC_MAX_CAPACITY_MAH UINT32_C(1000000)
#define SENSORIUM_SOC_MAX_CURRENT_MA INT32_C(1000000)
#define SENSORIUM_SOC_MAX_DT_MS UINT32_C(60000)
#define SENSORIUM_SOC_DENOM_SCALE INT64_C(3600000)
#define SENSORIUM_SOC_PERCENT_SCALE INT64_C(6553600)

bool sensorium_soc_coulomb_init(sensorium_soc_coulomb_state *state,
                         uint32_t initial_soc_q16_percent,
                         uint32_t capacity_mah)
{
    if (state == 0 || capacity_mah == 0 ||
        capacity_mah > SENSORIUM_SOC_MAX_CAPACITY_MAH ||
        initial_soc_q16_percent > SENSORIUM_SOC_Q16_FULL) return false;
    state->soc_q16_percent = initial_soc_q16_percent;
    state->capacity_mah = capacity_mah;
    state->remainder = 0;
    return true;
}

bool sensorium_soc_coulomb_step(sensorium_soc_coulomb_state *state, int32_t current_ma,
                         uint32_t dt_ms)
{
    int64_t numerator;
    int64_t denominator;
    int64_t increment;
    int64_t remainder;
    int64_t next_soc;

    if (state == 0 || state->soc_q16_percent > SENSORIUM_SOC_Q16_FULL ||
        state->capacity_mah == 0 ||
        state->capacity_mah > SENSORIUM_SOC_MAX_CAPACITY_MAH ||
        current_ma < -SENSORIUM_SOC_MAX_CURRENT_MA ||
        current_ma > SENSORIUM_SOC_MAX_CURRENT_MA || dt_ms > SENSORIUM_SOC_MAX_DT_MS)
        return false;
    denominator = (int64_t)state->capacity_mah * SENSORIUM_SOC_DENOM_SCALE;
    if (state->remainder <= -denominator || state->remainder >= denominator)
        return false;
    numerator = (int64_t)current_ma * (int64_t)dt_ms * SENSORIUM_SOC_PERCENT_SCALE;
    numerator += state->remainder;
    increment = numerator / denominator;
    remainder = numerator % denominator;
    next_soc = (int64_t)state->soc_q16_percent + increment;
    if (next_soc <= 0 && numerator < 0) {
        state->soc_q16_percent = 0;
        state->remainder = 0;
    } else if (next_soc >= (int64_t)SENSORIUM_SOC_Q16_FULL && numerator > 0) {
        state->soc_q16_percent = SENSORIUM_SOC_Q16_FULL;
        state->remainder = 0;
    } else {
        state->soc_q16_percent = (uint32_t)next_soc;
        state->remainder = remainder;
    }
    return true;
}
