#include <assert.h>
#include <stdint.h>
#include "../include/pc_battery_soc_linear_q.h"
int main(void){uint32_t q=77;
 assert(pc_battery_soc_linear_q(3000,3000,4200,&q)&&q==0);
 assert(pc_battery_soc_linear_q(4200,3000,4200,&q)&&q==65536);
 assert(pc_battery_soc_linear_q(3600,3000,4200,&q)&&q==32768);
 assert(pc_battery_soc_linear_q(2000,3000,4200,&q)&&q==0);
 assert(pc_battery_soc_linear_q(5000,3000,4200,&q)&&q==65536);
 q=77;assert(!pc_battery_soc_linear_q(3500,4000,4000,&q)&&q==77);
 assert(!pc_battery_soc_linear_q(3500,4001,4000,&q)&&q==77);
 assert(!pc_battery_soc_linear_q(1,0,2,0));return 0;}
