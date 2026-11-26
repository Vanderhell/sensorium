#include <sensorium/sensorium_tof_speed_sound_q.h>
#include <stdint.h>
int main(void){uint32_t speed=0;return sensorium_tof_speed_sound_q(0,&speed)&&speed==331000u?0:1;}
