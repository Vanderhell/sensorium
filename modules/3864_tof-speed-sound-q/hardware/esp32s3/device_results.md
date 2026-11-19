# ESP32-S3 device validation — rm_tof_speed_sound_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10. The isolated estimator and production `rm_tof_distance_from_time_q` were compiled and uploaded together. Arduino reported 278,707 bytes program storage and 21,436 bytes global/static RAM; the estimator itself has no table or heap.

The device verifier exhaustively checks the finite valid input domain against the exact integer formula `331000 + 6*T_centi_C`, plus out-of-range/int32 extremes and null-output cases. For every accepted temperature it also passes the computed speed into the production ToF distance primitive at 1000 µs and compares the resulting micrometre distance against an independently rounded integer oracle. Invalid paths must preserve sentinel `0x12345678`.

## Differential test

| Run | Cases | Mismatches | Mean estimator cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| Full valid domain -4000..8500 centi-C, 4 adjacent/int32 invalid values, 4 null-output valid values | 12,509 | 0 | 41.81 | 4,350 |

The complete valid domain and all boundary/composition cases passed. At 240 MHz, mean estimator execution was 0.174 microseconds. Maximum observed cycles are not a WCET guarantee. The helper was also exercised in sequence with `rm_tof_distance_from_time_q`; distance outputs matched the independent integer conversion for each tested temperature at 1000 µs.

## Embedded use

Useful for dry-air ultrasonic range firmware with an available temperature reading that needs a bounded first-order speed-of-sound estimate before ToF conversion. The estimate covers only -40..85 C and assumes the documented dry-air linear model. Humidity, gas composition, gradients, sensor latency and calibration can dominate; a constant application-calibrated speed or a more accurate environmental model may be preferable. Water and other media are outside the contract.
