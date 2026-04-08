#include "encoder_calculation.h"

void Encoder_Calculation(MotorEncoder_t *p)
{
	if(p->encoder_polarity == 0)	//·´×ª
	{
		p->theta_m = p->encoder_max - p->encoder_val;
	}
	else 
	{
		p->theta_m = p->encoder_val;
	}
	p->theta_e = ((p->theta_m - p->encoder_offset)*p->polar) % p->encoder_max;
	if(p->theta_e < 0)
	{
		p->theta_e = p->theta_e + p->encoder_max;
	}
}
