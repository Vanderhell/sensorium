#ifndef SENSORIUM_H
#define SENSORIUM_H
#ifdef __cplusplus
extern "C" {
#endif
#include "sensorium_adc_code_to_mv_i32.h"
#include "sensorium_battery_soc_linear_q.h"
#include "sensorium_bldc_hall_validate_u32.h"
#include "sensorium_bridge_balance_error_q.h"
#include "sensorium_bridge_resistance_delta_q.h"
#include "sensorium_dac_ramp_step_u32.h"
#include "sensorium_halfbridge_deadtime_u32.h"
#include "sensorium_hall_transition_validate_u32.h"
#include "sensorium_humidity_abs_hint_q.h"
#include "sensorium_imu_axis_sign_flip_i32.h"
#include "sensorium_imu_axis_swap_i32.h"
#include "sensorium_ntc_beta_temperature_q.h"
#include "sensorium_ntc_lookup_adc_u32.h"
#include "sensorium_ntc_lookup_temp_q.h"
#include "sensorium_ntc_resistance_from_adc_q.h"
#include "sensorium_ntc_supply_comp_q.h"
#include "sensorium_ntc_table_inverse_q.h"
#include "sensorium_ntc_table_validate_q.h"
#include "sensorium_parallel_resistance_u32.h"
#include "sensorium_peak_decay_i32.h"
#include "sensorium_peak_hold_i32.h"
#include "sensorium_pressure_altitude_hint_q.h"
#include "sensorium_rssi_maxhold_i32.h"
#include "sensorium_rssi_minhold_i32.h"
#include "sensorium_sensor_excitation_comp_q.h"
#include "sensorium_sensor_fault_isolate3_i32.h"
#include "sensorium_sensor_hold_last_valid_i32.h"
#include "sensorium_sensor_vote_majority_i32.h"
#include "sensorium_soc_coulomb_count_q.h"
#include "sensorium_tof_speed_sound_q.h"
#ifdef __cplusplus
}
#endif
#endif
