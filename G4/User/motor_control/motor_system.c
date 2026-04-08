#include "motor_system.h"
#include "sensored_foc.h"
#include "encoder_calculation.h"
#include "sample_calculation.h"

void Motor_System_Run(MotorControl_t *MC)
{

	if (MC->sample.adc_calib == 1)
	{
		Sample_Calculate(MC->sample, &MC->foc);
	}	
	switch(MC->run_state)
	{
		case ADC_CALIB:
		{
			ADC_Calib(&MC->sample);
			if (MC->sample.adc_calib == 1)
			{
				MC->run_state = MOTOR_SENSORED;
			}
			
		}break;

		case MOTOR_SENSORED:
		{
			Encoder_Calculation(&MC->encoder);
			MC->foc.theta_e = MC->encoder.theta_e;
			MC->foc.theta_m = MC->encoder.theta_m;
			Sensored_Control(MC);
		}break;
		default:
		{
			
		}break;
	}
	
}
