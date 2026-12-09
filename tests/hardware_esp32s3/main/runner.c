#ifdef HW_PROFILE_MODE
void hw_trace_dump(void);
#endif
#include <stdio.h>
#include <stddef.h>
typedef int (*hw_test_fn)(void);
typedef struct { const char *name; hw_test_fn run; } hw_test_case;
int hw_test_0(void);
static int invoke_0(void) { return hw_test_0(); }
int hw_test_1(void);
static int invoke_1(void) { return hw_test_1(); }
int hw_test_2(void);
static int invoke_2(void) { return hw_test_2(); }
int hw_test_3(void);
static int invoke_3(void) { return hw_test_3(); }
int hw_test_4(void);
static int invoke_4(void) { return hw_test_4(); }
int hw_test_5(void);
static int invoke_5(void) { return hw_test_5(); }
int hw_test_6(void);
static int invoke_6(void) { return hw_test_6(); }
int hw_test_7(void);
static int invoke_7(void) { return hw_test_7(); }
int hw_test_8(void);
static int invoke_8(void) { return hw_test_8(); }
int hw_test_9(void);
static int invoke_9(void) { return hw_test_9(); }
int hw_test_10(void);
static int invoke_10(void) { return hw_test_10(); }
int hw_test_11(void);
static int invoke_11(void) { return hw_test_11(); }
int hw_test_12(void);
static int invoke_12(void) { return hw_test_12(); }
int hw_test_13(void);
static int invoke_13(void) { return hw_test_13(); }
int hw_test_14(void);
static int invoke_14(void) { return hw_test_14(); }
int hw_test_15(void);
static int invoke_15(void) { return hw_test_15(); }
int hw_test_16(void);
static int invoke_16(void) { return hw_test_16(); }
int hw_test_17(void);
static int invoke_17(void) { return hw_test_17(); }
int hw_test_18(void);
static int invoke_18(void) { return hw_test_18(); }
int hw_test_19(void);
static int invoke_19(void) { return hw_test_19(); }
int hw_test_20(void);
static int invoke_20(void) { return hw_test_20(); }
int hw_test_21(void);
static int invoke_21(void) { return hw_test_21(); }
int hw_test_22(void);
static int invoke_22(void) { return hw_test_22(); }
int hw_test_23(void);
static int invoke_23(void) { return hw_test_23(); }
int hw_test_24(void);
static int invoke_24(void) { return hw_test_24(); }
int hw_test_25(void);
static int invoke_25(void) { return hw_test_25(); }
int hw_test_26(void);
static int invoke_26(void) { return hw_test_26(); }
int hw_test_27(void);
static int invoke_27(void) { return hw_test_27(); }
int hw_test_28(void);
static int invoke_28(void) { return hw_test_28(); }
int hw_test_29(void);
static int invoke_29(void) { return hw_test_29(); }
int hw_test_30(void);
static int invoke_30(void) { return hw_test_30(); }
int hw_test_31(void);
static int invoke_31(void) { return hw_test_31(); }
int hw_test_32(void);
static int invoke_32(void) { return hw_test_32(); }
int hw_test_33(void);
static int invoke_33(void) { return hw_test_33(); }
int hw_test_34(void);
static int invoke_34(void) { return hw_test_34(); }
int hw_test_35(void);
static int invoke_35(void) { return hw_test_35(); }
int hw_test_36(void);
static int invoke_36(void) { return hw_test_36(); }
static const hw_test_case tests[] = {
  { "adc_code_to_mv_differential", invoke_0 },
  { "adc_code_to_mv_i32_test", invoke_1 },
  { "battery_soc_linear_q_test_basic", invoke_2 },
  { "bldc_hall_validate_u32_test_c", invoke_3 },
  { "bridge_arithmetic_differential", invoke_4 },
  { "bridge_balance_error_q_test_vectors", invoke_5 },
  { "bridge_resistance_delta_q_test_vectors", invoke_6 },
  { "dac_ramp_step_u32_test", invoke_7 },
  { "direct_api_coverage", invoke_8 },
  { "halfbridge_deadtime_u32_test", invoke_9 },
  { "hall_transition_validate_u32_test_c", invoke_10 },
  { "imu_axis_sign_flip_i32_api_boundaries", invoke_11 },
  { "imu_axis_sign_flip_i32_driver", invoke_12 },
  { "imu_axis_swap_i32_api_boundaries", invoke_13 },
  { "imu_axis_swap_i32_driver", invoke_14 },
  { "ntc_beta_temperature_q_runner", invoke_15 },
  { "ntc_beta_temperature_q_test_basic", invoke_16 },
  { "ntc_lookup_adc_u32_test_basic", invoke_17 },
  { "ntc_lookup_temp_q_test_basic", invoke_18 },
  { "ntc_supply_comp_q_test_basic", invoke_19 },
  { "ntc_table_inverse_q_test_basic", invoke_20 },
  { "ntc_table_validate_q_test_basic", invoke_21 },
  { "peak_decay_i32_test_driver", invoke_22 },
  { "peak_decay_i32_test_peak_decay_i32", invoke_23 },
  { "peak_hold_i32_test_driver", invoke_24 },
  { "peak_hold_i32_test_peak_hold_i32", invoke_25 },
  { "rssi_maxhold_i32_test_maxhold_c", invoke_26 },
  { "rssi_minhold_i32_test_minhold_c", invoke_27 },
  { "sensor_excitation_comp_q_test", invoke_28 },
  { "sensor_fault_isolate3_i32_test_basic", invoke_29 },
  { "sensor_fault_isolate3_i32_test_edge_grid", invoke_30 },
  { "sensor_hold_last_valid_state_test", invoke_31 },
  { "sensor_vote_majority_i32_test_basic", invoke_32 },
  { "sensor_vote_majority_i32_test_edge_grid", invoke_33 },
  { "soc_coulomb_count_q_test", invoke_34 },
  { "main", invoke_35 },
  { "main", invoke_36 },
};
void app_main(void) {
  unsigned passed=0u, first_failed=0u;
  const unsigned total=(unsigned)(sizeof(tests)/sizeof(tests[0]));
  printf("HW_RUNNING|total=%u\n",total);
  for (unsigned i=0u; i<total; ++i) {
    const int rc=tests[i].run();
    if (rc==0) { ++passed; printf("HW_TEST_PASS|index=%u|test=%s\n",i+1u,tests[i].name); }
    else { if(first_failed==0u) first_failed=i+1u; printf("HW_FAIL|index=%u|test=%s|rc=%d\n",i+1u,tests[i].name,rc); }
  }
  if (passed==total) printf("SENSORIUM_HW_ALL_PASS|passed=%u/%u|first_failed=0\n",passed,total);
  else printf("SENSORIUM_HW_FAIL|passed=%u/%u|first_failed=%u\n",passed,total,first_failed);
#ifdef HW_PROFILE_MODE
  hw_trace_dump();
#endif
}
