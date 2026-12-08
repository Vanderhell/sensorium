#include <sensorium/sensorium_imu_axis_swap_i32.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
int main(void){int32_t in[3],out[3];unsigned a,b,alias;while(scanf("%" SCNd32 " %" SCNd32 " %" SCNd32 " %u %u %u",&in[0],&in[1],&in[2],&a,&b,&alias)==6){out[0]=71;out[1]=72;out[2]=73;if(alias){if(a<=2u&&b<=2u){int32_t x[3]={in[0],in[1],in[2]};int ok=sensorium_imu_axis_swap_i32(x,(uint8_t)a,(uint8_t)b,x);printf("%d %" PRId32 " %" PRId32 " %" PRId32 "\n",ok,x[0],x[1],x[2]);}else printf("0 71 72 73\n");}else{int ok=sensorium_imu_axis_swap_i32(in,(uint8_t)a,(uint8_t)b,out);printf("%d %" PRId32 " %" PRId32 " %" PRId32 "\n",ok,out[0],out[1],out[2]);}}return 0;}
