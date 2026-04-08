#ifndef __FOC_CALCULATION_H__
#define __FOC_CALCULATION_H__

#include "motor_control_t.h"

/* Clarke 变换 */
void Clark_Transform(MotorFoc_t *p);

/* Park 变换 */
void Park_Transform(MotorFoc_t *p);

/* 反 Park 变换 */
void IPark_Transform(MotorFoc_t *p);

/* 计算 SVPWM 占空比 */
void Calculate_SVPWM(MotorFoc_t *p);

#endif
