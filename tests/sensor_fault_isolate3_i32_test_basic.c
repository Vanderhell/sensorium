#include <stdint.h>
#include <sensorium/sensorium_sensor_fault_isolate3_i32.h>
int main(void){uint8_t ix=99;
 if(!sensorium_sensor_fault_isolate3_i32(10,11,100,1,&ix)||ix!=2)return 1;
 if(sensorium_sensor_fault_isolate3_i32(0,5,10,5,&ix))return 2;
 ix=99;if(sensorium_sensor_fault_isolate3_i32(1,2,3,0,&ix)||ix!=99)return 3;
 if(!sensorium_sensor_fault_isolate3_i32(INT32_MIN,INT32_MIN+1,INT32_MAX,1,&ix)||ix!=2)return 4;
 if(sensorium_sensor_fault_isolate3_i32(1,1,2,1,0))return 5;
 return 0;}
