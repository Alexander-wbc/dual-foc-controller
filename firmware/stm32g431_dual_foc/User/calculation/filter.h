#ifndef __FILTER_H__
#define __FILTER_H__
#include "motor_control_t.h"
void LowPassFilter_Update(LowPassFilter_t *filter, float input);
#endif
