#include <sensorium/sensorium.h>
#include <cstdint>
int main(){ std::int32_t mv=0; return sensorium_adc_code_to_mv_i32(0u,3300u,12u,&mv)?0:1; }
