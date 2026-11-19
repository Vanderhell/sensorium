#ifndef RM_RSSI_MAXHOLD_I32_H
#define RM_RSSI_MAXHOLD_I32_H

#include <stdbool.h>
#include <stdint.h>

/* Retain the highest calibrated RSSI code in caller-owned window state.
 * Seed *maximum with the first valid sample. On NULL, return false unchanged. */
bool pc_rssi_maxhold_i32(int32_t sample, int32_t *maximum);

#endif
