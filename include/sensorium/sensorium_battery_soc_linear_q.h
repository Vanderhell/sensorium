#ifndef SENSORIUM_BATTERY_SOC_LINEAR_Q_H
#define SENSORIUM_BATTERY_SOC_LINEAR_Q_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
bool sensorium_battery_soc_linear_q(uint32_t voltage_mv, uint32_t empty_mv,
                             uint32_t full_mv, uint32_t *soc_q16);
#ifdef __cplusplus
}
#endif

#endif
