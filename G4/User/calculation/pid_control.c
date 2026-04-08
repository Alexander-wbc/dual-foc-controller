#include "pid_control.h"

float PID_Controller_Update(PID_Controller_t *pid, float measurement)
{
    // 当前误差
    float error = pid->ref - measurement;

    /* ================= 积分项 ================= */
    pid->integral += error * pid->Ki * pid->dt;

    // 积分限幅（防止积分饱和）
    if (pid->integral > pid->output_max) pid->integral = pid->output_max;
    if (pid->integral < pid->output_min) pid->integral = pid->output_min;

    /* ================= 微分项 ================= */
    float derivative = (error - pid->prev_error) / pid->dt;

    /* ================= PID 输出 ================= */
    pid->output = pid->Kp * error
                + pid->integral
                + pid->Kd * derivative;

    // 输出限幅
    if (pid->output > pid->output_max) pid->output = pid->output_max;
    if (pid->output < pid->output_min) pid->output = pid->output_min;

    // 保存误差
    pid->prev_error = error;

    return pid->output;
}

void PID_Param_Update(MotorControl_t *p)
{
    /* -------- d 轴电流环 -------- */
    p->pid.id_pid.Kp = p->task.uart.pid_rx.id_kp;
    p->pid.id_pid.Ki = p->task.uart.pid_rx.id_ki;
    p->pid.id_pid.Kd = p->task.uart.pid_rx.id_kd;

    /* -------- q 轴电流环 -------- */
    p->pid.iq_pid.Kp = p->task.uart.pid_rx.iq_kp;
    p->pid.iq_pid.Ki = p->task.uart.pid_rx.iq_ki;
    p->pid.iq_pid.Kd = p->task.uart.pid_rx.iq_kd;

    /* -------- 速度环 -------- */
    p->pid.speed_pid.Kp = p->task.uart.pid_rx.speed_kp;
    p->pid.speed_pid.Ki = p->task.uart.pid_rx.speed_ki;
    p->pid.speed_pid.Kd = p->task.uart.pid_rx.speed_kd;
}
