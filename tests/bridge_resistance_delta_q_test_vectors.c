#include <sensorium/sensorium_bridge_resistance_delta_q.h>
#include <stdint.h>
int main(void){int32_t x=77;
 if(!sensorium_bridge_resistance_delta_q(120,131072,500,&x)||x!=120)return 1;
 if(!sensorium_bridge_resistance_delta_q(3,32768,1000,&x)||x!=2)return 2;
 if(!sensorium_bridge_resistance_delta_q(3,32768,-1000,&x)||x!=-2)return 3;
 x=77;if(sensorium_bridge_resistance_delta_q(0,1,1,&x)||x!=77)return 4;
 return 0;}
