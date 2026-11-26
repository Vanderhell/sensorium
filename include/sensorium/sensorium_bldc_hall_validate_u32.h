#ifndef SENSORIUM_BLDC_HALL_VALIDATE_U32_H
#define SENSORIUM_BLDC_HALL_VALIDATE_U32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return true only for conventional three-bit Hall codes 001 through 110.
 * Upper bits must be zero; 000 and 111 are invalid sensor combinations. */
bool sensorium_bldc_hall_validate_u32(uint32_t hall_code);

#ifdef __cplusplus
}
#endif

#endif
