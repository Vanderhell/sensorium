#ifndef SENSORIUM_DAC_RAMP_STEP_U32_H
#define SENSORIUM_DAC_RAMP_STEP_U32_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Move current toward target by at most max_step; never overshoot. */
uint32_t sensorium_dac_ramp_step_u32(uint32_t current, uint32_t target, uint32_t max_step);
#ifdef __cplusplus
}
#endif

#endif
