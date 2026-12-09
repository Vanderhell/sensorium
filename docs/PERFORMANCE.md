# Performance measurements

## ESP32-S3 validation build (2026-12-08)

- Target: ESP32-S3 at 240 MHz.
- Toolchain: ESP-IDF 5.5.1, Xtensa GCC 14.2.0.
- Optimization: `-O3`; test checks retained.
- Hardware test programs: 37/37 passed.
- Validation application image: 240,624 bytes, including ESP-IDF runtime and validation harness; this is not isolated Sensorium library size.
- Per-operation cycle counts: NOT MEASURED.
- Isolated library flash, static RAM and stack usage: NOT MEASURED.
- Main-task stack configured at 24,576 bytes; this is not measured consumption or a proven bound.

## ESP32-S3 API profiling - 2026-12-09

Measured on the ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0 (`-O3`). Profiling is opt-in in the hardware project (`-D HW_PROFILE_MODE=ON`); the normal hardware test build does not compile profiler hooks or skip test cases. The profile build applied `-finstrument-functions` to library translation units. Values are observed cycles per call (mean, minimum and maximum) for calls reached by those tests. The instrumentation excludes each function's own entry/exit hook work from its local interval, but nested library calls are included and their profiler hook work can affect the caller interval. Maximum values are observations, not worst-case execution-time bounds. A call count of zero means the profile test set did not reach that API.

The uninstrumented validation link map attributes **5856 bytes of linked flash sections** and **0 bytes of linked static RAM sections** to `30` production source objects. These are source-object contributions from the test-linked build, not a universal full-library package size. Runtime, test harness and profiler sections are excluded. Stack usage was not measured.

| Public API | Calls | Mean cycles | Minimum | Maximum |
|---|---:|---:|---:|---:|
| `sensorium_adc_code_to_mv_i32` | 100819 | 272 | 46 | 1896 |
| `sensorium_battery_soc_linear_q` | 9 | 208 | 36 | 887 |
| `sensorium_bldc_hall_validate_u32` | 1000011 | 32 | 32 | 225 |
| `sensorium_bridge_balance_error_q` | 101302 | 476 | 46 | 2654 |
| `sensorium_bridge_resistance_delta_q` | 100120 | 523 | 48 | 2542 |
| `sensorium_dac_ramp_step_u32` | 209 | 42 | 39 | 455 |
| `sensorium_halfbridge_deadtime_u32` | 7 | 304 | 36 | 976 |
| `sensorium_hall_transition_validate_u32` | 1000257 | 38 | 38 | 1448 |
| `sensorium_humidity_abs_hint_q` | 1 | 7547 | 7547 | 7547 |
| `sensorium_imu_axis_sign_flip_i32` | 5 | 235 | 47 | 985 |
| `sensorium_imu_axis_swap_i32` | 4 | 245 | 45 | 845 |
| `sensorium_ntc_beta_temperature_q` | 8 | 3004 | 43 | 10334 |
| `sensorium_ntc_lookup_adc_u32` | 10 | 853 | 41 | 3284 |
| `sensorium_ntc_lookup_temp_q` | 10 | 952 | 40 | 4529 |
| `sensorium_ntc_resistance_from_adc_q` | 1 | 2125 | 2125 | 2125 |
| `sensorium_ntc_supply_comp_q` | 7 | 700 | 46 | 2546 |
| `sensorium_ntc_table_inverse_q` | 9 | 1119 | 42 | 4335 |
| `sensorium_ntc_table_validate_q` | 6 | 1279 | 47 | 3819 |
| `sensorium_parallel_resistance_u32` | 100004 | 288 | 39 | 1760 |
| `sensorium_peak_decay_i32` | 12 | 120 | 39 | 599 |
| `sensorium_peak_hold_i32` | 12 | 89 | 36 | 568 |
| `sensorium_pressure_altitude_hint_q` | 1 | 1655 | 1655 | 1655 |
| `sensorium_rssi_maxhold_i32` | 165543 | 41 | 36 | 1503 |
| `sensorium_rssi_minhold_i32` | 165543 | 41 | 37 | 1417 |
| `sensorium_sensor_excitation_comp_q` | 6 | 434 | 49 | 2187 |
| `sensorium_sensor_fault_isolate3_i32` | 2064 | 635 | 37 | 2739 |
| `sensorium_sensor_hold_last_valid_i32` | 1000007 | 51 | 42 | 1520 |
| `sensorium_sensor_vote_majority_i32` | 134 | 50 | 36 | 482 |
| `sensorium_soc_coulomb_init` | 7 | 306 | 47 | 1115 |
| `sensorium_soc_coulomb_step` | 9 | 499 | 38 | 2648 |
| `sensorium_tof_speed_sound_q` | 12508 | 52 | 42 | 815 |
