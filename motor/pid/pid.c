#include "pid.h"
#include <math.h>

// pid.c
PID_t pid_left = {
    .Kp = 10.0f,     // 大比例，快速响应
    .Ki = 0.9f,      // 小积分，避免超调
    .Kd = 0.6f,      // 大微分，强力抑制抖动
    
    .setpoint = 0.0f,
    
    .out_min = -2000.0f,
    .out_max = 2000.0f,
    
    .integral = 0.0f,
    .prev_error = 0.0f,
    .output = 0.0f
};

PID_t pid_right = {
    .Kp = 9.0f,
    .Ki = 0.9f,
    .Kd = 0.6f,
    
    .setpoint = 0.0f,
    
    .out_min = -2000.0f,
    .out_max = 2000.0f,
    
    .integral = 0.0f,
    .prev_error = 0.0f,
    .output = 0.0f
};

// PID更新函数（传入指针，不再使用全局pid）
void PID_Update(PID_t *pid, float measurement) {
    float error = pid->setpoint - measurement;
    
    // 积分（带限幅，防饱和）
    pid->integral += error;
    if (pid->integral > 500.0f) pid->integral = 500.0f;
    if (pid->integral < -500.0f) pid->integral = -500.0f;
    
    // 计算输出
    pid->output = pid->Kp * error + pid->Ki * pid->integral + pid->Kd * (error - pid->prev_error);
    
    // 钳位
    if (pid->output > pid->out_max) pid->output = pid->out_max;
    if (pid->output < pid->out_min) pid->output = pid->out_min;
    
    // 保存误差
    pid->prev_error = error;
}