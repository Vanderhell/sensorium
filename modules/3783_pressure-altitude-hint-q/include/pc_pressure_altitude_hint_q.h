#ifndef RM_PRESSURE_ALTITUDE_HINT_Q_H
#define RM_PRESSURE_ALTITUDE_HINT_Q_H
#include <stdbool.h>
#include <stdint.h>
/* ISA troposphere pressure altitude for 22633..101325 Pa, returned in mm.
 * False for null output/out-of-range pressure; failure preserves output. */
bool pc_pressure_altitude_hint_q(uint32_t pressure_pa, int32_t *altitude_mm);
#endif
