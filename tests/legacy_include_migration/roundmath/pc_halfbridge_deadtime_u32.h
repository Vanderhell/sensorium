#ifndef RM_HALFBRIDGE_DEADTIME_U32_H
#define RM_HALFBRIDGE_DEADTIME_U32_H

#include <stdbool.h>
#include <stdint.h>

/* Convert deadtime_ns to timer ticks, rounding up. Output is unchanged on
 * null output or if the result does not fit uint32_t. */
bool pc_halfbridge_deadtime_u32(uint32_t deadtime_ns, uint32_t timer_hz,
                                uint32_t *out_ticks);

#endif
