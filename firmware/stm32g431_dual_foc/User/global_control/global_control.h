#ifndef __GLOBAL_CONTROL_H__
#define __GLOBAL_CONTROL_H__
#include "stm32g4xx_hal.h"
#include "tim.h"
#include "adc.h"

void Global_Init(void);
void Global_Loop(void);
#endif
