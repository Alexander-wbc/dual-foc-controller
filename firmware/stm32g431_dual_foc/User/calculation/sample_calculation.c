#include "sample_calculation.h"

void Sample_Calculate(MotorSample_t sample, MotorFoc_t *foc)
{
	foc->i_u = (sample.i_u - sample.i_u_offset)*sample.i_sample_proportion;
	foc->i_w = (sample.i_w - sample.i_w_offset)*sample.i_sample_proportion;
	foc->i_v = - foc->i_u - foc->i_w;
	foc->u_bus = sample.u_bus*sample.u_sample_proportion;
}

void ADC_Calib(MotorSample_t *p)
{
	if (p->calib_cnt < 1024)
	{
		p->i_u_sum += p->i_u;
		p->i_w_sum += p->i_w;
		p->calib_cnt ++;
	}
	else
	{
		p->i_u_offset = p->i_u_sum >> 10;
		p->i_w_offset = p->i_w_sum >> 10;
		p->calib_cnt = 0;
		p->adc_calib = 1;
	}
}
