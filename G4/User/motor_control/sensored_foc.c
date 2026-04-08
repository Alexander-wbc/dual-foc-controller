#include "sensored_foc.h"
#include "motor_control_t.h"
#include "LUT.h"
#include "foc_calculation.h"
#include "speed_calculation.h"
#include "filter.h"
#include "pid_control.h"

void Sensored_Control(MotorControl_t *MC)
{
	Calculate_Sin_Cos(MC->foc.theta_e, &MC->foc.sin_val, &MC->foc.cos_val);
	switch(MC->sensored_state)
	{
		case ENCODER_CALIB:
		{
			if(MC->encoder.encoder_calib == 0)
			{
				MC->foc.u_d += 0.0001f;
				MC->foc.u_q = 0;
				MC->foc.sin_val = 0;          // 0°
				MC->foc.cos_val = 1;

				if(MC->foc.u_d >= 1)
				{
					MC->encoder.encoder_val_0deg = MC->encoder.encoder_val;  // 记录0°位置
					MC->foc.u_d = 0;
					MC->encoder.encoder_calib = 1;
				}
			}

			if(MC->encoder.encoder_calib == 1)
			{
				MC->foc.u_d += 0.0001f;
				MC->foc.u_q = 0;
				MC->foc.sin_val = 1;          // 90°
				MC->foc.cos_val = 0;

				if(MC->foc.u_d >= 1)
				{
					if(MC->encoder.theta_m > MC->encoder.encoder_val_0deg && MC->encoder.theta_m < MC->encoder.encoder_val_0deg + MC->encoder.encoder_max/2)
					{
						MC->encoder.encoder_polarity = 1;    // 正方向
					}
					else
					{
						MC->encoder.encoder_polarity = 0;    // 反方向
					}

					MC->foc.u_d = 0;
					MC->encoder.encoder_calib = 2;
				}
			}


			if(MC->encoder.encoder_calib == 2)
			{
				MC->foc.u_d += 0.0001f;
				MC->foc.u_q = 0;
				MC->foc.sin_val = 0;          // 0°
				MC->foc.cos_val = 1;

				if(MC->foc.u_d >= 1)
				{
					MC->encoder.encoder_offset = MC->encoder.theta_m;
					MC->foc.u_d = 0;
					MC->encoder.encoder_calib = 0;
					MC->sensored_state = SPEED_CURRENT_LOOP;
				}
			}

			IPark_Transform(&MC->foc);

		}break;
		
		case CURRENT_LOOP:
		{
			
		}break;
		
		case SPEED_CURRENT_LOOP:
		{
			MC->speed.speed_loop_cnt++;
			if(MC->speed.speed_loop_cnt >= MC->speed.speed_loop_max)
			{
				MC->speed.speed_loop_cnt = 0;
				//speed loop control
				MC->speed.theta_m = MC->foc.theta_m;
				Speed_Calculation(&MC->speed);
				LowPassFilter_Update(&MC->filter.speed_lpf, MC->speed.speed);
				MC->pid.iq_pid.ref = PID_Controller_Update(&MC->pid.speed_pid, MC->filter.speed_lpf.output);
				MC->pid.id_pid.ref = 0; 

				//package iq,id and speed
				if (MC->task.uart.log_idx == 0)
				{

					if(MC->task.uart.log_buf_0.cnt < MC->task.uart.log_buf_0.cnt_max)
					{
//					MC->task.uart.log_buf_0.id[MC->task.uart.log_buf_0.cnt] = (int16_t)(MC->filter.id_lpf.output/MC->task.uart.log_buf_0.i_max* 32767.0f);
//					MC->task.uart.log_buf_0.iq[MC->task.uart.log_buf_0.cnt] = (int16_t)(MC->filter.iq_lpf.output/MC->task.uart.log_buf_0.i_max* 32767.0f);
						//test
						MC->task.uart.log_buf_0.id[MC->task.uart.log_buf_0.cnt] = (int16_t)(0.1*MC->task.uart.log_buf_0.cnt/I_MAX* 32767.0f);
						MC->task.uart.log_buf_0.iq[MC->task.uart.log_buf_0.cnt] = (int16_t)(0.1*MC->task.uart.log_buf_0.cnt/I_MAX* 32767.0f);					
//					MC->task.uart.log_buf_0.speed[MC->task.uart.log_buf_0.cnt] = (int16_t)(MC->filter.speed_lpf.output);
						MC->task.uart.log_buf_0.speed[MC->task.uart.log_buf_0.cnt] = (int16_t)(MC->task.uart.log_buf_0.cnt*0.1);
						MC->task.uart.log_buf_0.cnt++;					
						
					}

					
				}
				else
				{
					if(MC->task.uart.log_buf_1.cnt < MC->task.uart.log_buf_1.cnt_max)
					{
//					MC->task.uart.log_buf_1.id[MC->task.uart.log_buf_1.cnt] = (int16_t)(MC->filter.id_lpf.output/MC->task.uart.log_buf_1.i_max* 32767.0f);
//					MC->task.uart.log_buf_1.iq[MC->task.uart.log_buf_1.cnt] = (int16_t)(MC->filter.iq_lpf.output/MC->task.uart.log_buf_1.i_max* 32767.0f);
						//test
						MC->task.uart.log_buf_1.id[MC->task.uart.log_buf_1.cnt] = (int16_t)(0.1*MC->task.uart.log_buf_1.cnt/I_MAX* 32767.0f);
						MC->task.uart.log_buf_1.iq[MC->task.uart.log_buf_1.cnt] = (int16_t)(0.1*MC->task.uart.log_buf_1.cnt/I_MAX* 32767.0f);					
//					MC->task.uart.log_buf_1.speed[MC->task.uart.log_buf_1.cnt] = (int16_t)(MC->filter.speed_lpf.output);
						MC->task.uart.log_buf_1.speed[MC->task.uart.log_buf_1.cnt] = (int16_t)(MC->task.uart.log_buf_1.cnt*0.1);
						MC->task.uart.log_buf_1.cnt++;						
					}
				}
			}
			
			//current loop control
			Clark_Transform(&MC->foc);
			Park_Transform(&MC->foc);
			LowPassFilter_Update(&MC->filter.iq_lpf, MC->foc.i_q);
			LowPassFilter_Update(&MC->filter.id_lpf, MC->foc.i_d);
			MC->foc.u_q = PID_Controller_Update(&MC->pid.iq_pid, MC->filter.iq_lpf.output);
			MC->foc.u_d = PID_Controller_Update(&MC->pid.id_pid, MC->filter.id_lpf.output);
			IPark_Transform(&MC->foc);
		}break;
		
		default:
		{
		
		}break;
		
	}
	Calculate_SVPWM(&MC->foc);
}
