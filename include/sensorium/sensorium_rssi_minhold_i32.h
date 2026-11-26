#ifndef SENSORIUM_RSSI_MINHOLD_I32_H
#define SENSORIUM_RSSI_MINHOLD_I32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Retain the lowest calibrated RSSI code in the caller-owned window state.
 * Seed *minimum with the first valid sample. On NULL, return false unchanged. */
bool sensorium_rssi_minhold_i32(int32_t sample, int32_t *minimum);

#ifdef __cplusplus
}
#endif

#endif
