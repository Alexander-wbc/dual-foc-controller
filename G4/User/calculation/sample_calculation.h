#ifndef __SAMPLE_CALCULATION_H__
#define __SAMPLE_CALCULATION_H__

#include "motor_control_t.h"

void ADC_Calib(MotorSample_t *p);
void Sample_Calculate(MotorSample_t sample, MotorFoc_t *foc);

#endif

