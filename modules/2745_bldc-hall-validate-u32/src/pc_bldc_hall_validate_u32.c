#include "pc_bldc_hall_validate_u32.h"

bool pc_bldc_hall_validate_u32(uint32_t hall_code)
{
    return hall_code >= UINT32_C(1) && hall_code <= UINT32_C(6);
}
