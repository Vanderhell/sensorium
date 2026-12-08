#include <assert.h>
#include <limits.h>
#include <sensorium/sensorium_sensor_vote_majority_i32.h>
int main(void) {
 int32_t out=99;
 assert(sensorium_sensor_vote_majority_i32(1,1,2,&out)&&out==1);
 assert(sensorium_sensor_vote_majority_i32(1,2,1,&out)&&out==1);
 assert(sensorium_sensor_vote_majority_i32(2,1,1,&out)&&out==1);
 assert(sensorium_sensor_vote_majority_i32(4,4,4,&out)&&out==4);
 out=99; assert(!sensorium_sensor_vote_majority_i32(1,2,3,&out)&&out==99);
 assert(!sensorium_sensor_vote_majority_i32(1,1,1,0));
 assert(sensorium_sensor_vote_majority_i32(INT32_MIN,INT32_MIN,INT32_MAX,&out)&&out==INT32_MIN);
 assert(sensorium_sensor_vote_majority_i32(INT32_MAX,INT32_MIN,INT32_MAX,&out)&&out==INT32_MAX);
 return 0;
}
