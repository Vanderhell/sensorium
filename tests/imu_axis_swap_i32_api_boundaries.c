#include <sensorium/sensorium_imu_axis_swap_i32.h>
#include <stdint.h>
#include <stddef.h>
int main(void){const int32_t in[3]={1,2,3};int32_t out[3]={7,8,9};if(sensorium_imu_axis_swap_i32(NULL,0,1,out)||out[0]!=7||out[1]!=8||out[2]!=9)return 1;if(sensorium_imu_axis_swap_i32(in,0,1,NULL))return 2;if(sensorium_imu_axis_swap_i32(in,3,1,out)||out[0]!=7||out[1]!=8||out[2]!=9)return 3;return 0;}
