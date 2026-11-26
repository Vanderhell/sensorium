#ifndef SENSORIUM_SENSOR_VOTE_MAJORITY_I32_H
#define SENSORIUM_SENSOR_VOTE_MAJORITY_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* 2-out-of-3 categorical vote: false if all three values differ; output is untouched. */
bool sensorium_sensor_vote_majority_i32(int32_t a, int32_t b, int32_t c, int32_t *out);
#ifdef __cplusplus
}
#endif

#endif
