#ifndef __MOTOR_CONTROL_T_H__
#define __MOTOR_CONTROL_T_H__

#include "stm32g4xx_hal.h"

#define POLAR 7
#define LOW_RESITOR        1.0f     //母线电压检测下端电阻
#define HIGH_RESITOR       10.0f   //母线电压检测上端电阻
#define SAMPLING_RESITOR   0.005f   //相电流采样电阻
#define MAGNIFICATION      20.0f    //采样放大倍数
#define ADC_RESOLUTION     4096.0f  //ADC分辨率
#define ADC_VREF           3.3f     //ADC基准电压
#define PWM_LIMLT          7800     //限制最大占空比
#define PWM_CYCLE          8500     //PWM周期占空比
#define ENCOSER_RESOLUTION 4096.0f //编码器分辨率
#define LOG_LEN	100
#define I_MAX 10.0					//电流最大值
#define VBUS_FACTOR            ((ADC_VREF / ADC_RESOLUTION) / (LOW_RESITOR / (LOW_RESITOR+HIGH_RESITOR))) // 母线电压计算系数
#define PHASE_CURRENT_FACTOR   ((ADC_VREF / ADC_RESOLUTION) / MAGNIFICATION / SAMPLING_RESITOR)           // 相电流计算系数
#define ENCODER_FACTOR (ENCOSER_RESOLUTION/360.0f)
//tx packet
#define DATA_LEN        100
#define FRAME_HEAD_SIZE 2
#define TAG_SIZE        1
#define DATA_BYTES      (DATA_LEN * 2)
#define TX_BUF_LEN     (FRAME_HEAD_SIZE + (TAG_SIZE + DATA_BYTES) * 3)
//rx packet
#define RX_BUF_LEN 64

typedef struct {
	float i_sample_proportion;
	float u_sample_proportion;
	uint16_t i_u;
	uint16_t i_w;
	uint16_t i_u_offset; 
	uint16_t i_w_offset;
	uint32_t i_u_sum;
	uint32_t i_w_sum;
	uint16_t u_bus;
	uint8_t adc_calib;
	uint16_t calib_cnt;
}MotorSample_t;


typedef struct {
    float iq_kp, iq_ki, iq_kd;
    float id_kp, id_ki, id_kd;
    float speed_kp, speed_ki, speed_kd;
} PID_RX_t;


typedef struct
{
	int16_t id[LOG_LEN];
	int16_t iq[LOG_LEN];
	int16_t speed[LOG_LEN];
}LogBuf_t;

typedef struct 
{
	uint16_t uart_cnt;
	uint16_t uart_max;
	uint8_t uart_begin;
	LogBuf_t log_buf_0;
	LogBuf_t log_buf_1;
	uint16_t cnt;
	uint16_t cnt_max;
	uint8_t log_idx;
	uint8_t tx_buf[TX_BUF_LEN];
	uint8_t rx_buf[RX_BUF_LEN];
	PID_RX_t pid_rx;
}UART_t;

typedef struct 
{
	UART_t uart;
}Task_t;

typedef struct {
	uint16_t encoder_val_0deg;
	uint16_t encoder_val;
	uint8_t encoder_calib;
	uint16_t encoder_offset;
	uint8_t encoder_polarity;
	uint16_t encoder_max;
	int16_t theta_m;
	int16_t theta_e;
	uint8_t polar;
}MotorEncoder_t;

typedef struct {
    float alpha;    // 滤波系数 (0 < alpha < 1)
    float output;   // 滤波后的输出
    float input;    // 当前输入
}LowPassFilter_t;

typedef struct {
	LowPassFilter_t speed_lpf;
	LowPassFilter_t id_lpf;
	LowPassFilter_t iq_lpf;
}FilterGroup_t; 

typedef struct
{
    float Kp;
    float Ki;
    float Kd;
    float dt;
    float ref;          // 参考值
    float integral;     // 积分项
    float prev_error;   // 上一次误差
    float output;
    float output_max;
    float output_min;
} PID_Controller_t;

typedef struct {
	PID_Controller_t speed_pid;
	PID_Controller_t iq_pid;
	PID_Controller_t id_pid;
}PIDGroup_t; 

typedef struct {
	uint16_t duty_cycle_A;
	uint16_t duty_cycle_B;
	uint16_t duty_cycle_C;
	float cos_val;
	float sin_val;
	uint16_t theta_m;	//机械角度
	uint16_t theta_e;	//电角度
	float u_d;
	float u_q;
	float i_q;
	float i_d;
	float i_u;
	float i_v;
	float i_w;
	float i_alpha;
	float i_beta;
	float u_alpha;
	float u_beta;
	float u_bus;
	uint16_t pwm_cycle;
	uint16_t pwm_limit;
}MotorFoc_t;

typedef struct{
	float dt;
	uint16_t speed_loop_cnt;
	uint16_t speed_loop_max;
	uint16_t theta_m;
	uint16_t theta_m_post;
	uint16_t theta_m_max;
	float speed;
}MotorSpeedLoop_t;

typedef enum {
	ENCODER_CALIB = 0,
	CURRENT_LOOP,
	SPEED_CURRENT_LOOP
}MotorSensoredState_t;

typedef enum {
	ADC_CALIB = 0,
	ENCODERCALIB,
	MOTOR_SENSORED,
}MotorRunState_t;

typedef struct {
	MotorSample_t sample;
	MotorEncoder_t encoder;
	MotorFoc_t foc;
	MotorSensoredState_t sensored_state;
	MotorRunState_t run_state;
	MotorSpeedLoop_t speed;
	FilterGroup_t filter;
	PIDGroup_t pid;
	Task_t task;
}MotorControl_t;


extern MotorControl_t MC_A;
extern MotorControl_t MC_B;

void Motor_Init(MotorControl_t *p);
#endif
