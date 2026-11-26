#ifndef RM_DAC_RAMP_STEP_U32_H
#define RM_DAC_RAMP_STEP_U32_H
#include <stdint.h>
/* Move current toward target by at most max_step; never overshoot. */
uint32_t pc_dac_ramp_step_u32(uint32_t current, uint32_t target, uint32_t max_step);
#endif
