#include <stdint.h>
#include <sensorium/sensorium_dac_ramp_step_u32.h>
#define C(x) do { if (!(x)) return __LINE__; } while (0)
int main(void){uint32_t x,i;
 C(sensorium_dac_ramp_step_u32(0,10,0)==0);
 C(sensorium_dac_ramp_step_u32(0,10,9)==9);
 C(sensorium_dac_ramp_step_u32(0,10,10)==10);
 C(sensorium_dac_ramp_step_u32(10,0,9)==1);
 C(sensorium_dac_ramp_step_u32(10,0,10)==0);
 C(sensorium_dac_ramp_step_u32(7,7,UINT32_MAX)==7);
 C(sensorium_dac_ramp_step_u32(0,UINT32_MAX,UINT32_MAX)==UINT32_MAX);
 C(sensorium_dac_ramp_step_u32(UINT32_MAX,0,UINT32_MAX)==0);
 x=0;for(i=0;i<100;i++)x=sensorium_dac_ramp_step_u32(x,100,3);C(x==100);
 x=UINT32_MAX;for(i=0;i<100;i++)x=sensorium_dac_ramp_step_u32(x,0,3);C(x==UINT32_MAX-300u);return 0;}
