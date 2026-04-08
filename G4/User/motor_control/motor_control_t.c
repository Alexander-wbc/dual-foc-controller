#include "motor_control_t.h"

/* 全局电机控制对象 */
MotorControl_t MC_A;
MotorControl_t MC_B;

void Motor_Init(MotorControl_t *p)
{
    /* =================== 采样参数 =================== */
    p->sample.i_sample_proportion = PHASE_CURRENT_FACTOR;
    p->sample.u_sample_proportion = VBUS_FACTOR;
    p->sample.i_u = 0;
    p->sample.i_w = 0;
    p->sample.i_u_offset = 0;
    p->sample.i_w_offset = 0;
    p->sample.i_u_sum = 0;
    p->sample.i_w_sum = 0;
    p->sample.u_bus = 0;
    p->sample.adc_calib = 0;
    p->sample.calib_cnt = 0;

    /* =================== 编码器 =================== */
    p->encoder.encoder_val_0deg = 0;
    p->encoder.encoder_val = 0;
    p->encoder.encoder_calib = 0;
    p->encoder.encoder_offset = 0;
    p->encoder.encoder_polarity = 1;     // 正方向
    p->encoder.encoder_max = 4096;       // 12bit
    p->encoder.theta_m = 0;
    p->encoder.theta_e = 0;
    p->encoder.polar = POLAR;             // 极对数

    /* =================== FOC =================== */
    p->foc.duty_cycle_A = 0;
    p->foc.duty_cycle_B = 0;
    p->foc.duty_cycle_C = 0;

    p->foc.cos_val = 1.0f;
    p->foc.sin_val = 0.0f;

    p->foc.theta_m = 0;
    p->foc.theta_e = 0;

    p->foc.u_d = 0.0f;
    p->foc.u_q = 0.0f;
    p->foc.i_d = 0.0f;
    p->foc.i_q = 0.0f;

    p->foc.i_u = 0.0f;
    p->foc.i_v = 0.0f;
    p->foc.i_w = 0.0f;

    p->foc.i_alpha = 0.0f;
    p->foc.i_beta  = 0.0f;
    p->foc.u_alpha = 0.0f;
    p->foc.u_beta  = 0.0f;

    p->foc.u_bus = 0.0f;

    p->foc.pwm_cycle = PWM_CYCLE;              
    p->foc.pwm_limit = PWM_LIMLT;              

    /* =================== 速度环 =================== */
    p->speed.dt = 0.001f;                 // 1kHz
    p->speed.speed_loop_cnt = 0;
    p->speed.speed_loop_max = 19;          //1kHz
    p->speed.theta_m = 0;
    p->speed.theta_m_post = 0;
    p->speed.theta_m_max = 4096;
    p->speed.speed = 0.0f;

    /* =================== 滤波器 =================== */
    p->filter.speed_lpf.alpha = 0.1f;
    p->filter.speed_lpf.output = 0.0f;

    p->filter.id_lpf.alpha = 0.1f;
    p->filter.id_lpf.output = 0.0f;

    p->filter.iq_lpf.alpha = 0.1f;
    p->filter.iq_lpf.output = 0.0f;

    /* =================== PID 控制器 =================== */
    // 速度 PID
    p->pid.speed_pid.Kp = 0.1f;
    p->pid.speed_pid.Ki = 0.01f;
		p->pid.speed_pid.Kd = 0.0f;
    p->pid.speed_pid.integral = 0.0f;
		p->pid.speed_pid.prev_error = 0.0f;
    p->pid.speed_pid.output = 0.0f;
    p->pid.speed_pid.output_max = 1.0f;
    p->pid.speed_pid.output_min = -1.0f;
    p->pid.speed_pid.ref = 10000*ENCODER_FACTOR;
    p->pid.speed_pid.dt = 0.001f;

    // Iq PID
    p->pid.iq_pid.Kp = 0.5f;
    p->pid.iq_pid.Ki = 0.01f;
		p->pid.iq_pid.Kd = 0.0f;
    p->pid.iq_pid.integral = 0.0f;
		p->pid.iq_pid.prev_error = 0.0f;
    p->pid.iq_pid.output = 0.0f;
    p->pid.iq_pid.output_max = 2.0f;
    p->pid.iq_pid.output_min = -2.0f;
    p->pid.iq_pid.ref = 0.0f;
    p->pid.iq_pid.dt = 0.00005f;             // 20kHz

    // Id PID
    p->pid.id_pid.Kp = 0.5f;
    p->pid.id_pid.Ki = 0.01f;
		p->pid.id_pid.Kd = 0.0f;
    p->pid.id_pid.integral = 0.0f;
		p->pid.id_pid.prev_error = 0.0f;
    p->pid.id_pid.output = 0.0f;
    p->pid.id_pid.output_max = 2.0f;
    p->pid.id_pid.output_min = -2.0f;
    p->pid.id_pid.ref = 0.0f;
    p->pid.id_pid.dt = 0.00005f;   // 20kHz

    /* =================== 任务 =================== */
		p->task.uart.uart_begin = 0;
    p->task.uart.log_idx = 0;
		p->task.uart.uart_cnt = 0;
		p->task.uart.uart_max = 19999;
    //buf_0
    p->task.uart.log_buf_0.cnt = 0;
    p->task.uart.log_buf_0.cnt_max = 99;
    //buf_1
    p->task.uart.log_buf_1.cnt = 0;
    p->task.uart.log_buf_1.cnt_max = 99;
    /* =================== 状态机 =================== */
    p->run_state = ADC_CALIB;
    p->sensored_state = ENCODER_CALIB;
}
