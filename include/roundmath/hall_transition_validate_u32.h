#ifndef RM_HALL_TRANSITION_VALIDATE_U32_H
#define RM_HALL_TRANSITION_VALIDATE_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Valid conventional 3-bit Hall codes may stay unchanged or change one bit. */
bool pc_hall_transition_validate_u32(uint32_t previous, uint32_t current);
#endif
