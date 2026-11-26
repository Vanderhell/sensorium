#include <sensorium/sensorium_adc_code_to_mv_i32.h>
#include <stdint.h>
int main(void){int32_t out=0;return sensorium_adc_code_to_mv_i32(4095u,3300u,12u,&out)&&out==3300?0:1;}
