#ifndef SENSORIUM_HALL_TRANSITION_VALIDATE_U32_H
#define SENSORIUM_HALL_TRANSITION_VALIDATE_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* Valid conventional 3-bit Hall codes may stay unchanged or change one bit. */
bool sensorium_hall_transition_validate_u32(uint32_t previous, uint32_t current);
#ifdef __cplusplus
}
#endif

#endif
