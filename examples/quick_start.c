#include <sensorium/sensorium_adc_code_to_mv_i32.h>
#include <stdint.h>
int main(void){int32_t mv; return sensorium_adc_code_to_mv_i32(2048u,3300u,12u,&mv)?0:1;}
