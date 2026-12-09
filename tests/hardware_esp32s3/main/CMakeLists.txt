set(ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")
set(HW_TEST_SOURCES
"${ROOT}/tests/adc_code_to_mv_differential.c"
"${ROOT}/tests/adc_code_to_mv_i32_test.c"
"${ROOT}/tests/battery_soc_linear_q_test_basic.c"
"${ROOT}/tests/bldc_hall_validate_u32_test_c.c"
"${ROOT}/tests/bridge_arithmetic_differential.c"
"${ROOT}/tests/bridge_balance_error_q_test_vectors.c"
"${ROOT}/tests/bridge_resistance_delta_q_test_vectors.c"
"${ROOT}/tests/dac_ramp_step_u32_test.c"
"${ROOT}/tests/direct_api_coverage.c"
"${ROOT}/tests/halfbridge_deadtime_u32_test.c"
"${ROOT}/tests/hall_transition_validate_u32_test_c.c"
"${ROOT}/tests/imu_axis_sign_flip_i32_api_boundaries.c"
"${ROOT}/tests/imu_axis_sign_flip_i32_driver.c"
"${ROOT}/tests/imu_axis_swap_i32_api_boundaries.c"
"${ROOT}/tests/imu_axis_swap_i32_driver.c"
"${ROOT}/tests/ntc_beta_temperature_q_runner.c"
"${ROOT}/tests/ntc_beta_temperature_q_test_basic.c"
"${ROOT}/tests/ntc_lookup_adc_u32_test_basic.c"
"${ROOT}/tests/ntc_lookup_temp_q_test_basic.c"
"${ROOT}/tests/ntc_supply_comp_q_test_basic.c"
"${ROOT}/tests/ntc_table_inverse_q_test_basic.c"
"${ROOT}/tests/ntc_table_validate_q_test_basic.c"
"${ROOT}/tests/peak_decay_i32_test_driver.c"
"${ROOT}/tests/peak_decay_i32_test_peak_decay_i32.c"
"${ROOT}/tests/peak_hold_i32_test_driver.c"
"${ROOT}/tests/peak_hold_i32_test_peak_hold_i32.c"
"${ROOT}/tests/rssi_maxhold_i32_test_maxhold_c.c"
"${ROOT}/tests/rssi_minhold_i32_test_minhold_c.c"
"${ROOT}/tests/sensor_excitation_comp_q_test.c"
"${ROOT}/tests/sensor_fault_isolate3_i32_test_basic.c"
"${ROOT}/tests/sensor_fault_isolate3_i32_test_edge_grid.c"
"${ROOT}/tests/sensor_hold_last_valid_state_test.c"
"${ROOT}/tests/sensor_vote_majority_i32_test_basic.c"
"${ROOT}/tests/sensor_vote_majority_i32_test_edge_grid.c"
"${ROOT}/tests/soc_coulomb_count_q_test.c"
"${ROOT}/tests/consumers/add_subdirectory/main.c"
"${ROOT}/tests/consumers/find_package/main.c"
)
set(HW_LIBRARY_SOURCES
"${ROOT}/src/adc_code_to_mv_i32.c"
"${ROOT}/src/battery_soc_linear_q.c"
"${ROOT}/src/bldc_hall_validate_u32.c"
"${ROOT}/src/bridge_balance_error_q.c"
"${ROOT}/src/bridge_resistance_delta_q.c"
"${ROOT}/src/dac_ramp_step_u32.c"
"${ROOT}/src/halfbridge_deadtime_u32.c"
"${ROOT}/src/hall_transition_validate_u32.c"
"${ROOT}/src/humidity_abs_hint_q.c"
"${ROOT}/src/imu_axis_sign_flip_i32.c"
"${ROOT}/src/imu_axis_swap_i32.c"
"${ROOT}/src/ntc_beta_temperature_q.c"
"${ROOT}/src/ntc_lookup_adc_u32.c"
"${ROOT}/src/ntc_lookup_temp_q.c"
"${ROOT}/src/ntc_resistance_from_adc_q.c"
"${ROOT}/src/ntc_supply_comp_q.c"
"${ROOT}/src/ntc_table_inverse_q.c"
"${ROOT}/src/ntc_table_validate_q.c"
"${ROOT}/src/parallel_resistance_u32.c"
"${ROOT}/src/peak_decay_i32.c"
"${ROOT}/src/peak_hold_i32.c"
"${ROOT}/src/pressure_altitude_hint_q.c"
"${ROOT}/src/rssi_maxhold_i32.c"
"${ROOT}/src/rssi_minhold_i32.c"
"${ROOT}/src/sensor_excitation_comp_q.c"
"${ROOT}/src/sensor_fault_isolate3_i32.c"
"${ROOT}/src/sensor_hold_last_valid_i32.c"
"${ROOT}/src/sensor_vote_majority_i32.c"
"${ROOT}/src/soc_coulomb_count_q.c"
"${ROOT}/src/tof_speed_sound_q.c"
)
option(HW_PROFILE_MODE "Enable library cycle profiling" OFF)
set(HW_PROFILE_SOURCES)
if(HW_PROFILE_MODE)
  list(APPEND HW_PROFILE_SOURCES "hw_trace.c")
endif()
idf_component_register(SRCS "runner.c" ${HW_PROFILE_SOURCES} ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  INCLUDE_DIRS "${ROOT}/include" "${ROOT}/src" "${ROOT}/tests")
if(HW_PROFILE_MODE)
  set_source_files_properties("runner.c" PROPERTIES COMPILE_DEFINITIONS "HW_PROFILE_MODE")
endif()
set_source_files_properties("runner.c" ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG")
if(HW_PROFILE_MODE)
  set_source_files_properties(${HW_LIBRARY_SOURCES}
    PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG;-finstrument-functions")
endif()
set_source_files_properties("${ROOT}/tests/adc_code_to_mv_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_0)
set_source_files_properties("${ROOT}/tests/adc_code_to_mv_i32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_1)
set_source_files_properties("${ROOT}/tests/battery_soc_linear_q_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_2)
set_source_files_properties("${ROOT}/tests/bldc_hall_validate_u32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_3)
set_source_files_properties("${ROOT}/tests/bridge_arithmetic_differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_4)
set_source_files_properties("${ROOT}/tests/bridge_balance_error_q_test_vectors.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_5)
set_source_files_properties("${ROOT}/tests/bridge_resistance_delta_q_test_vectors.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_6)
set_source_files_properties("${ROOT}/tests/dac_ramp_step_u32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_7)
set_source_files_properties("${ROOT}/tests/direct_api_coverage.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_8)
set_source_files_properties("${ROOT}/tests/halfbridge_deadtime_u32_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_9)
set_source_files_properties("${ROOT}/tests/hall_transition_validate_u32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_10)
set_source_files_properties("${ROOT}/tests/imu_axis_sign_flip_i32_api_boundaries.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_11)
set_source_files_properties("${ROOT}/tests/imu_axis_sign_flip_i32_driver.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_12)
set_source_files_properties("${ROOT}/tests/imu_axis_swap_i32_api_boundaries.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_13)
set_source_files_properties("${ROOT}/tests/imu_axis_swap_i32_driver.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_14)
set_source_files_properties("${ROOT}/tests/ntc_beta_temperature_q_runner.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_15)
set_source_files_properties("${ROOT}/tests/ntc_beta_temperature_q_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_16)
set_source_files_properties("${ROOT}/tests/ntc_lookup_adc_u32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_17)
set_source_files_properties("${ROOT}/tests/ntc_lookup_temp_q_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_18)
set_source_files_properties("${ROOT}/tests/ntc_supply_comp_q_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_19)
set_source_files_properties("${ROOT}/tests/ntc_table_inverse_q_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_20)
set_source_files_properties("${ROOT}/tests/ntc_table_validate_q_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_21)
set_source_files_properties("${ROOT}/tests/peak_decay_i32_test_driver.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_22)
set_source_files_properties("${ROOT}/tests/peak_decay_i32_test_peak_decay_i32.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_23)
set_source_files_properties("${ROOT}/tests/peak_hold_i32_test_driver.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_24)
set_source_files_properties("${ROOT}/tests/peak_hold_i32_test_peak_hold_i32.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_25)
set_source_files_properties("${ROOT}/tests/rssi_maxhold_i32_test_maxhold_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_26)
set_source_files_properties("${ROOT}/tests/rssi_minhold_i32_test_minhold_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_27)
set_source_files_properties("${ROOT}/tests/sensor_excitation_comp_q_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_28)
set_source_files_properties("${ROOT}/tests/sensor_fault_isolate3_i32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_29)
set_source_files_properties("${ROOT}/tests/sensor_fault_isolate3_i32_test_edge_grid.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_30)
set_source_files_properties("${ROOT}/tests/sensor_hold_last_valid_state_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_31)
set_source_files_properties("${ROOT}/tests/sensor_vote_majority_i32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_32)
set_source_files_properties("${ROOT}/tests/sensor_vote_majority_i32_test_edge_grid.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_33)
set_source_files_properties("${ROOT}/tests/soc_coulomb_count_q_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_34)
set_source_files_properties("${ROOT}/tests/consumers/add_subdirectory/main.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_35)
set_source_files_properties("${ROOT}/tests/consumers/find_package/main.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_36)
