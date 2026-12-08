#include <limits.h>
#include <stdint.h>
#include <sensorium/sensorium_adc_code_to_mv_i32.h>
#define C(x) do { if (!(x)) return __LINE__; } while (0)
int main(void){int32_t mv=77;
 C(sensorium_adc_code_to_mv_i32(0,3300,12,&mv)&&mv==0);
 C(sensorium_adc_code_to_mv_i32(4095,3300,12,&mv)&&mv==3300);
 C(sensorium_adc_code_to_mv_i32(2048,3300,12,&mv)&&mv==1650);
 C(sensorium_adc_code_to_mv_i32(UINT32_MAX,INT32_MAX,32,&mv)&&mv==INT32_MAX);
 C(sensorium_adc_code_to_mv_i32(UINT32_MAX-1,INT32_MAX,32,&mv)&&mv==INT32_MAX);
 mv=77; C(!sensorium_adc_code_to_mv_i32(4096,3300,12,&mv)&&mv==77);
 C(!sensorium_adc_code_to_mv_i32(0,0,12,&mv)&&mv==77);
 C(!sensorium_adc_code_to_mv_i32(0,(uint32_t)INT32_MAX+1u,12,&mv)&&mv==77);
 C(!sensorium_adc_code_to_mv_i32(0,1,0,&mv)&&mv==77);
 C(!sensorium_adc_code_to_mv_i32(0,1,33,&mv)&&mv==77);
 C(!sensorium_adc_code_to_mv_i32(0,1,12,0)); return 0;}
