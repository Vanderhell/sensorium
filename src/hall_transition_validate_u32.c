#include "sensorium/sensorium_hall_transition_validate_u32.h"

bool sensorium_hall_transition_validate_u32(uint32_t previous, uint32_t current)
{
    uint32_t changed;
    if (previous < UINT32_C(1) || previous > UINT32_C(6) ||
        current < UINT32_C(1) || current > UINT32_C(6)) {
        return false;
    }
    changed = previous ^ current;
    return changed == 0u || (changed & (changed - 1u)) == 0u;
}
