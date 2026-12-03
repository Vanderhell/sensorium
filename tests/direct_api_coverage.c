#include "sensorium/sensorium.h"
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#x); return 1; } } while (0)

static uint32_t next_u32(uint32_t *state)
{
 uint32_t value=*state; value^=value<<13; value^=value>>17; value^=value<<5; *state=value; return value;
}
static uint32_t parallel_reference(uint32_t a,uint32_t b)
{
 uint64_t n=(uint64_t)a*b, d=(uint64_t)a+b, q=n/d, r=n%d;
 if(r>d-r || (r==d-r && (q&1u)!=0u)) ++q;
 return (uint32_t)q;
}
int main(void){
 uint32_t u=0; int32_t s=0,vec[3]={1,-2,3},outv[3]={0,0,0}; uint8_t ix=0;
 CHECK(sensorium_adc_code_to_mv_i32(128u,3300u,8u,&s));
 CHECK(sensorium_battery_soc_linear_q(1500u,1000u,2000u,&u));
 CHECK(sensorium_bldc_hall_validate_u32(1u));
 CHECK(sensorium_bridge_balance_error_q(100u,100u,100u,100u,&s));
 CHECK(sensorium_bridge_resistance_delta_q(100u,131072u,100,&s));
 CHECK(sensorium_dac_ramp_step_u32(0u,10u,3u)==3u);
 CHECK(sensorium_halfbridge_deadtime_u32(100u,1000000u,&u));
 CHECK(sensorium_hall_transition_validate_u32(1u,3u));
 CHECK(sensorium_humidity_abs_hint_q(5000u,2000,101325u,&u));
 CHECK(sensorium_imu_axis_sign_flip_i32(vec,0u,outv));
 CHECK(sensorium_imu_axis_swap_i32(vec,0u,1u,outv));
 CHECK(sensorium_ntc_beta_temperature_q(10000u,10000u,3950u,&s));
 {sensorium_ntc_adc_point_u32 a[2]={{0,100u},{65536,50u}}; CHECK(sensorium_ntc_lookup_adc_u32(a,2u,0,&u));}
 {sensorium_ntc_temp_point_q a[2]={{1000u,1638400},{2000u,0}}; CHECK(sensorium_ntc_lookup_temp_q(a,2u,1500u,&s));}
 CHECK(sensorium_ntc_resistance_from_adc_q(512u,1023u,10000u,&u));
 CHECK(sensorium_ntc_supply_comp_q(512u,1023u,3300u,3300u,&u));
 {sensorium_ntc_inverse_point_q a[2]={{1000u,1638400},{2000u,0}}; CHECK(sensorium_ntc_table_inverse_q(a,2u,819200,&u));}
 {sensorium_ntc_table_point_q a[2]={{1000u,1638400},{2000u,0}}; CHECK(sensorium_ntc_table_validate_q(a,2u));}
 CHECK(sensorium_parallel_resistance_u32(100u,100u,&u));
 {sensorium_peak_decay_i32_state st=SENSORIUM_PEAK_DECAY_I32_STATE_INIT; CHECK(sensorium_peak_decay_i32(-5,1u,&st));}
 {sensorium_peak_hold_i32_state st=SENSORIUM_PEAK_HOLD_I32_STATE_INIT; CHECK(sensorium_peak_hold_i32(INT32_MIN,&st));}
 CHECK(sensorium_pressure_altitude_hint_q(101325u,&s));
 CHECK(sensorium_rssi_maxhold_i32(-80,&s)); CHECK(sensorium_rssi_minhold_i32(-80,&s));
 CHECK(sensorium_sensor_excitation_comp_q(65536,65536,65536,&s));
 CHECK(sensorium_sensor_fault_isolate3_i32(0,0,10,0u,&ix));
 {sensorium_sensor_hold_last_valid_i32_state st={0,false}; CHECK(sensorium_sensor_hold_last_valid_i32(&st,true,42,&s)==SENSORIUM_SENSOR_HOLD_VALUE);}
 CHECK(sensorium_sensor_vote_majority_i32(4,4,8,&s));
 {sensorium_soc_coulomb_state st={0,0,0}; CHECK(sensorium_soc_coulomb_init(&st,50u*65536u,1000u)); CHECK(sensorium_soc_coulomb_step(&st,0,1u));}
 CHECK(sensorium_tof_speed_sound_q(2000,&u));
 {
  uint32_t state=UINT32_C(0x3815A91), i, out=77u;
  CHECK(sensorium_parallel_resistance_u32(0u,UINT32_MAX,&out) && out==0u);
  CHECK(sensorium_parallel_resistance_u32(UINT32_MAX,UINT32_MAX,&out) && out==UINT32_C(2147483648));
  CHECK(!sensorium_parallel_resistance_u32(1u,1u,NULL));
  for(i=0u;i<100000u;++i){
   uint32_t a=next_u32(&state), b=next_u32(&state);
   CHECK(sensorium_parallel_resistance_u32(a,b,&out));
   CHECK(out==parallel_reference(a,b));
  }
  out=77u;
  CHECK(sensorium_tof_speed_sound_q(-4000,&out) && out==307000u);
  CHECK(sensorium_tof_speed_sound_q(8500,&out) && out==382000u);
  for(i=0u;i<=12500u;++i){
   int32_t temperature=(int32_t)i-4000;
   const uint32_t expected=(uint32_t)(INT64_C(331000)+(int64_t)temperature*6);
   CHECK(sensorium_tof_speed_sound_q(temperature,&out) && out==expected);
  }
  out=77u;
  CHECK(!sensorium_tof_speed_sound_q(-4001,&out) && out==77u);
  CHECK(!sensorium_tof_speed_sound_q(8501,&out) && out==77u);
  CHECK(!sensorium_tof_speed_sound_q(0,NULL));
 }
 return 0;
}
