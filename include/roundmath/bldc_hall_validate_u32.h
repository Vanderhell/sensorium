#ifndef PRIMITIVECORE_RM_BLDC_HALL_VALIDATE_U32_H
#define PRIMITIVECORE_RM_BLDC_HALL_VALIDATE_U32_H

#include <stdbool.h>
#include <stdint.h>

/* Return true only for conventional three-bit Hall codes 001 through 110.
 * Upper bits must be zero; 000 and 111 are invalid sensor combinations. */
bool pc_bldc_hall_validate_u32(uint32_t hall_code);

#endif
