#ifndef SENSORIUM_BRIDGE_BALANCE_ERROR_Q_H
#define SENSORIUM_BRIDGE_BALANCE_ERROR_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Normalized Wheatstone output: R2/(R1+R2) - R3/(R3+R4),
 * returned as signed Q16.16 nearest-even. All arm resistances must be nonzero.
 * False preserves output. */
bool sensorium_bridge_balance_error_q(uint16_t r1_ohm, uint16_t r2_ohm,
                               uint16_t r3_ohm, uint16_t r4_ohm,
                               int32_t *balance_q16);
#ifdef __cplusplus
}
#endif

#endif
