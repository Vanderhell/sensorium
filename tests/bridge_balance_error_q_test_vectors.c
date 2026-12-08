#include <sensorium/sensorium_bridge_balance_error_q.h>
#include <stdint.h>
int main(void){int32_t x=7;if(!sensorium_bridge_balance_error_q(1000,1000,1000,1000,&x)||x!=0)return 1;if(!sensorium_bridge_balance_error_q(1,2,1,2,&x)||x!=21845)return 2;x=7;if(sensorium_bridge_balance_error_q(0,1,1,1,&x)||x!=7)return 3;return 0;}
