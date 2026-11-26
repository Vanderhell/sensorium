#ifndef SENSORIUM_PARALLEL_RESISTANCE_U32_H
#define SENSORIUM_PARALLEL_RESISTANCE_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Equivalent whole-ohm resistance of two ideal resistors in parallel,
 * nearest-even. A zero resistor yields zero; null output fails atomically. */
bool sensorium_parallel_resistance_u32(uint32_t resistor_a_ohm,
                                uint32_t resistor_b_ohm,
                                uint32_t *equivalent_ohm);
#ifdef __cplusplus
}
#endif

#endif
