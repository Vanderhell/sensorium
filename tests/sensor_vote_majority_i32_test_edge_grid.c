#include <stdint.h>
#include <stdio.h>
#include <sensorium/sensorium_sensor_vote_majority_i32.h>
int main(void) {
 int32_t v[]={INT32_MIN,-1,0,1,INT32_MAX},o; unsigned i,j,k,n=0;
 for(i=0;i<5;i++) for(j=0;j<5;j++) for(k=0;k<5;k++) {
  int exp=(v[i]==v[j]||v[i]==v[k]||v[j]==v[k]);
  int32_t want=(v[i]==v[j]||v[i]==v[k])?v[i]:v[j]; o=123;
  int ok=sensorium_sensor_vote_majority_i32(v[i],v[j],v[k],&o);
  if(ok!=exp) return 1;
  if(ok && o!=want) return 2;
  if(!ok && o!=123) return 3;
  n++;
 }
 printf("PASS: %u full-width triples; majority and failure atomicity\n",n); return 0;
}
