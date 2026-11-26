#include "sensorium/sensorium_dac_ramp_step_u32.h"
uint32_t sensorium_dac_ramp_step_u32(uint32_t current, uint32_t target, uint32_t max_step)
{
    if (current < target) {
        uint32_t distance = target - current;
        return max_step >= distance ? target : current + max_step;
    }
    if (current > target) {
        uint32_t distance = current - target;
        return max_step >= distance ? target : current - max_step;
    }
    return current;
}
