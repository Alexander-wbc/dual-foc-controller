#ifndef __PID_CONTROL_H__
#define __PID_CONTROL_H__
#include "motor_control_t.h"

void PID_Param_Update(MotorControl_t *p);
float PID_Controller_Update(PID_Controller_t *pi, float measurement);
#endif
