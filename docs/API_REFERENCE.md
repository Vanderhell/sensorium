# Sensorium API Reference

## Scope and source of truth

This inventory is extracted from the public `include/` headers. It repeats the declaration and adjacent header description so consumers can locate each primitive. This generated reference does **not** invent range, rounding, aliasing, or failure guarantees absent from the header. A missing contract detail is a review item, not an implied guarantee.

Implemented public declarations in this tree: **31**. Candidate source packages assigned: **33**; candidate count is not API count.

An included declaration without a matching implementation in this project is not counted as an implemented public API. Such declarations are listed separately as dependencies or ownership gaps below.

## Declarations

### `pc_adc_code_to_mv_i32`

- Header: `include/pc_adc_code_to_mv_i32.h`
- Declaration: `bool pc_adc_code_to_mv_i32(uint32_t code, uint32_t full_scale_mv, uint8_t bits, int32_t *millivolts);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0305_adc-code-to-mv-i32_pc_adc_code_to_mv_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_battery_soc_linear_q`

- Header: `include/pc_battery_soc_linear_q.h`
- Declaration: `bool pc_battery_soc_linear_q(uint32_t voltage_mv, uint32_t empty_mv, uint32_t full_mv, uint32_t *soc_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0765_battery-soc-linear-q_pc_battery_soc_linear_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bldc_hall_validate_u32`

- Header: `include/pc_bldc_hall_validate_u32.h`
- Declaration: `bool pc_bldc_hall_validate_u32(uint32_t hall_code);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2745_bldc-hall-validate-u32_pc_bldc_hall_validate_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bridge_balance_error_q`

- Header: `include/pc_bridge_balance_error_q.h`
- Declaration: `bool pc_bridge_balance_error_q(uint16_t r1_ohm, uint16_t r2_ohm, uint16_t r3_ohm, uint16_t r4_ohm, int32_t *balance_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3832_bridge-balance-error-q_pc_bridge_balance_error_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_bridge_resistance_delta_q`

- Header: `include/pc_bridge_resistance_delta_q.h`
- Declaration: `bool pc_bridge_resistance_delta_q(uint16_t nominal_resistance_ohm, uint32_t gauge_factor_q16_16, int16_t strain_microstrain, int32_t *delta_resistance_milliohm);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3831_bridge-resistance-delta-q_pc_bridge_resistance_delta_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_dac_ramp_step_u32`

- Header: `include/pc_dac_ramp_step_u32.h`
- Declaration: `uint32_t pc_dac_ramp_step_u32(uint32_t current, uint32_t target, uint32_t max_step);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0316_dac-ramp-step-u32_pc_dac_ramp_step_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_halfbridge_deadtime_u32`

- Header: `include/pc_halfbridge_deadtime_u32.h`
- Declaration: `bool pc_halfbridge_deadtime_u32(uint32_t deadtime_ns, uint32_t timer_hz, uint32_t *out_ticks);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1481_halfbridge-deadtime-u32_pc_halfbridge_deadtime_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_hall_transition_validate_u32`

- Header: `include/pc_hall_transition_validate_u32.h`
- Declaration: `bool pc_hall_transition_validate_u32(uint32_t previous, uint32_t current);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3923_hall-transition-validate-u32_pc_hall_transition_validate_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_humidity_abs_hint_q`

- Header: `include/pc_humidity_abs_hint_q.h`
- Declaration: `bool pc_humidity_abs_hint_q(uint16_t relative_humidity_bp, int16_t temperature_centi_c, uint32_t pressure_pa, uint32_t *absolute_humidity_mg_m3);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3786_humidity-abs-hint-q_pc_humidity_abs_hint_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_imu_axis_sign_flip_i32`

- Header: `include/pc_imu_axis_sign_flip_i32.h`
- Declaration: `bool pc_imu_axis_sign_flip_i32(const int32_t input[3], uint8_t axis, int32_t output[3]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1420_imu-axis-sign-flip-i32_pc_imu_axis_sign_flip_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_imu_axis_swap_i32`

- Header: `include/pc_imu_axis_swap_i32.h`
- Declaration: `bool pc_imu_axis_swap_i32(const int32_t input[3], uint8_t axis_a, uint8_t axis_b, int32_t output[3]);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1419_imu-axis-swap-i32_pc_imu_axis_swap_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_ntc_beta_temperature_q`

- Header: `include/pc_ntc_beta_temperature_q.h`
- Declaration: `bool pc_ntc_beta_temperature_q(uint32_t resistance_ohm, uint32_t reference_resistance_ohm, uint32_t beta_kelvin, int32_t *temperature_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0771_ntc-beta-temperature-q_pc_ntc_beta_temperature_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_ntc_lookup_adc_u32`

- Header: `include/pc_ntc_lookup_adc_u32.h`
- Declaration: `bool pc_ntc_lookup_adc_u32(const pc_ntc_adc_point_u32 *points, uint8_t count, int32_t temperature_q16, uint32_t *adc_code);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3806_ntc-lookup-adc-u32_pc_ntc_lookup_adc_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_ntc_lookup_temp_q`

- Header: `include/pc_ntc_lookup_temp_q.h`
- Declaration: `bool pc_ntc_lookup_temp_q(const pc_ntc_temp_point_q *points, uint8_t count, uint32_t resistance_ohm, int32_t *temperature_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3805_ntc-lookup-temp-q_pc_ntc_lookup_temp_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_ntc_resistance_from_adc_q`

- Header: `include/pc_ntc_resistance_from_adc_q.h`
- Declaration: `bool pc_ntc_resistance_from_adc_q(uint32_t adc_code, uint32_t adc_full_scale, uint32_t fixed_resistor_ohm, uint32_t *ntc_resistance_ohm);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3801_ntc-resistance-from-adc-q_pc_ntc_resistance_from_adc_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_ntc_supply_comp_q`

- Header: `include/pc_ntc_supply_comp_q.h`
- Declaration: `bool pc_ntc_supply_comp_q(uint16_t adc_code, uint16_t adc_full_scale, uint16_t adc_reference_mv, uint16_t divider_supply_mv, uint32_t *divider_ratio_q16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3813_ntc-supply-comp-q_pc_ntc_supply_comp_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_ntc_table_inverse_q`

- Header: `include/pc_ntc_table_inverse_q.h`
- Declaration: `bool pc_ntc_table_inverse_q(const pc_ntc_inverse_point_q *points, uint8_t count, int32_t temperature_q16, uint32_t *resistance_ohm);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3818_ntc-table-inverse-q_pc_ntc_table_inverse_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_ntc_table_validate_q`

- Header: `include/pc_ntc_table_validate_q.h`
- Declaration: `bool pc_ntc_table_validate_q(const pc_ntc_table_point_q *points, uint8_t count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3816_ntc-table-validate-q_pc_ntc_table_validate_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_parallel_resistance_u32`

- Header: `include/pc_parallel_resistance_u32.h`
- Declaration: `bool pc_parallel_resistance_u32(uint32_t resistor_a_ohm, uint32_t resistor_b_ohm, uint32_t *equivalent_ohm);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3815_ntc-parallel-resistor-q_pc_parallel_resistance_u32.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_peak_decay_i32`

- Header: `include/pc_peak_decay_i32.h`
- Declaration: `bool pc_peak_decay_i32(int32_t sample, uint32_t decay_per_update, pc_peak_decay_i32_state *state);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0442_peak-decay-i32_pc_peak_decay_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_peak_hold_i32`

- Header: `include/pc_peak_hold_i32.h`
- Declaration: `bool pc_peak_hold_i32(int32_t sample, pc_peak_hold_i32_state *state);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0441_peak-hold-i32_pc_peak_hold_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_pressure_altitude_hint_q`

- Header: `include/pc_pressure_altitude_hint_q.h`
- Declaration: `bool pc_pressure_altitude_hint_q(uint32_t pressure_pa, int32_t *altitude_mm);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3783_pressure-altitude-hint-q_pc_pressure_altitude_hint_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_rssi_maxhold_i32`

- Header: `include/pc_rssi_maxhold_i32.h`
- Declaration: `bool pc_rssi_maxhold_i32(int32_t sample, int32_t *maximum);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3225_rssi-maxhold-i32_pc_rssi_maxhold_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_rssi_minhold_i32`

- Header: `include/pc_rssi_minhold_i32.h`
- Declaration: `bool pc_rssi_minhold_i32(int32_t sample, int32_t *minimum);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3224_rssi-minhold-i32_pc_rssi_minhold_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_sensor_excitation_comp_q`

- Header: `include/pc_sensor_excitation_comp_q.h`
- Declaration: `bool pc_sensor_excitation_comp_q(int32_t sensor_q16_16, int32_t nominal_excitation_q16_16, int32_t actual_excitation_q16_16, int32_t *compensated_q16_16);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1549_sensor-excitation-comp-q_pc_sensor_excitation_comp_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_sensor_fault_isolate3_i32`

- Header: `include/pc_sensor_fault_isolate3_i32.h`
- Declaration: `bool pc_sensor_fault_isolate3_i32(int32_t value0, int32_t value1, int32_t value2, uint32_t tolerance, uint8_t *faulty_index);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0270_sensor-fault-isolate3-i32_pc_sensor_fault_isolate3_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_sensor_hold_last_valid_i32`

- Header: `include/pc_sensor_hold_last_valid_i32.h`
- Declaration: `pc_sensor_hold_last_valid_i32_result pc_sensor_hold_last_valid_i32( pc_sensor_hold_last_valid_i32_state *state, bool sample_valid, int32_t sample, int32_t *output);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2556_sensor-hold-last-valid-i32_pc_sensor_hold_last_valid_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_sensor_vote_majority_i32`

- Header: `include/pc_sensor_vote_majority_i32.h`
- Declaration: `bool pc_sensor_vote_majority_i32(int32_t a, int32_t b, int32_t c, int32_t *out);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0264_sensor-vote-majority-i32_pc_sensor_vote_majority_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_soc_coulomb_init`

- Header: `include/pc_soc_coulomb_count_q.h`
- Declaration: `bool pc_soc_coulomb_init(pc_soc_coulomb_state *state, uint32_t initial_soc_q16_percent, uint32_t capacity_mah);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1501_soc-coulomb-count-q_pc_soc_coulomb_count_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_soc_coulomb_step`

- Header: `include/pc_soc_coulomb_count_q.h`
- Declaration: `bool pc_soc_coulomb_step(pc_soc_coulomb_state *state, int32_t current_ma, uint32_t dt_ms);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1501_soc-coulomb-count-q_pc_soc_coulomb_count_q.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_tof_speed_sound_q`

- Header: `include/pc_tof_speed_sound_q.h`
- Declaration: `bool pc_tof_speed_sound_q(int32_t temp_centi_c, uint32_t *speed_mm_per_s);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/3864_tof-speed-sound-q_pc_tof_speed_sound_q.c`
- Test inventory: No direct call was located by the current source inventory scan.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.
