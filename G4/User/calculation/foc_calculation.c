#include "foc_calculation.h"


/**
  * 函数功能:Clark变换 
  * 输入参数:
  * 返回参数:
  * 说    明:恒幅值变换 
  */
void Clark_Transform(MotorFoc_t *p)
{
	p->i_alpha = p->i_u;
	p->i_beta  = (p->i_u * 0.57735027f) + (p->i_v * 1.1547004f);     
}
	
/**
  * 函数功能:Pack变换 
  * 输入参数:
  * 返回参数:
  * 说    明: 
  */
void Park_Transform(MotorFoc_t *p)
{
	p->i_d =  (p->i_alpha * p->cos_val) + (p->i_beta * p->sin_val);
	p->i_q = (-p->i_alpha * p->sin_val) + (p->i_beta * p->cos_val);
}

/**
  * 函数功能:反Pack变换 
  * 输入参数:
  * 返回参数:
  * 说    明: 
  */
void IPark_Transform(MotorFoc_t *p)
{
	p->u_alpha = p->u_d * p->cos_val - p->u_q * p->sin_val;
	p->u_beta  = p->u_q * p->cos_val + p->u_d * p->sin_val;
}

/**
  * 函数功能:合成空间电压矢量 
  * 输入参数:
  * 返回参数:
  * 说    明:三相电机使用SVPWM 
  */
void Calculate_SVPWM(MotorFoc_t *p)
{
	float U1, U2, U3;
	float X, Y, Z;
	float T1, T2, T1Temp, T2Temp;
	uint8_t A, B, C, N;
	uint16_t Ta, Tb, Tc;

	U1 = p->u_beta;
	U2 = (0.866f * p->u_alpha) - (0.5f * p->u_beta);
	U3 = (-0.866f * p->u_alpha) - (0.5f * p->u_beta);

	A = (U1 > 0);
	B = (U2 > 0);
	C = (U3 > 0);
	N = (C << 2) | (B << 1) | A;

	X = (1.732f * p->pwm_cycle * p->u_beta) / p->u_bus;
	Y = (1.5f * p->u_alpha * p->pwm_cycle + 0.866f * p->u_beta * p->pwm_cycle) / p->u_bus;
	Z = (-1.5f * p->u_alpha * p->pwm_cycle + 0.866f * p->u_beta * p->pwm_cycle) / p->u_bus;

	switch (N)
	{
		case 3: T1 = -Z; T2 =  X; break;
		case 1: T1 =  Z; T2 =  Y; break;
		case 5: T1 =  X; T2 = -Y; break;
		case 4: T1 = -X; T2 =  Z; break;
		case 6: T1 = -Y; T2 = -Z; break;
		case 2: T1 =  Y; T2 = -X; break;
		default: T1 = 0; T2 = 0; break;
	}

	T1Temp = T1;
	T2Temp = T2;
	if ((T1 + T2) > p->pwm_limit)
	{
		T1 = p->pwm_limit * T1Temp / (T1Temp + T2Temp);
		T2 = p->pwm_limit * T2Temp / (T1Temp + T2Temp);
	}

	Ta = (p->pwm_cycle - T1 - T2) * 0.25f;
	Tb = Ta + T1 * 0.5f;
	Tc = Tb + T2 * 0.5f;

	switch (N)
	{
		case 3:
			p->duty_cycle_A = Ta;
			p->duty_cycle_B = Tb;
			p->duty_cycle_C = Tc;
			break;
		case 1:
			p->duty_cycle_A = Tb;
			p->duty_cycle_B = Ta;
			p->duty_cycle_C = Tc;
			break;
		case 5:
			p->duty_cycle_A = Tc;
			p->duty_cycle_B = Ta;
			p->duty_cycle_C = Tb;
			break;
		case 4:
			p->duty_cycle_A = Tc;
			p->duty_cycle_B = Tb;
			p->duty_cycle_C = Ta;
			break;
		case 6:
			p->duty_cycle_A = Tb;
			p->duty_cycle_B = Tc;
			p->duty_cycle_C = Ta;
			break;
		case 2:
			p->duty_cycle_A = Ta;
			p->duty_cycle_B = Tc;
			p->duty_cycle_C = Tb;
			break;
		default:
			p->duty_cycle_A = Ta;
			p->duty_cycle_B = Tb;
			p->duty_cycle_C = Tc;
			break;
	}
}
