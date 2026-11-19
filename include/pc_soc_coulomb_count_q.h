#ifndef RM_SOC_COULOMB_COUNT_Q_H
#define RM_SOC_COULOMB_COUNT_Q_H

#include <stdbool.h>
#include <stdint.h>

#define RM_SOC_Q16_FULL (UINT32_C(100) << 16)

typedef struct {
    uint32_t soc_q16_percent;
    uint32_t capacity_mah;
    int64_t remainder;
} pc_soc_coulomb_state;

/* Positive current charges. SOC uses Q16.16 percentage points [0,100].
 * Capacity is fixed for a state lifetime. Current magnitude <= 1,000,000 mA;
 * dt_ms <= 60,000. Fractional charge is carried in remainder. */
bool pc_soc_coulomb_init(pc_soc_coulomb_state *state,
                         uint32_t initial_soc_q16_percent,
                         uint32_t capacity_mah);
bool pc_soc_coulomb_step(pc_soc_coulomb_state *state, int32_t current_ma,
                         uint32_t dt_ms);

#endif
