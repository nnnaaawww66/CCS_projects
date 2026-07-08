#include "pid.h"
#include <math.h>

// ========== 左电机PID ==========
PID_t pid_left = {
    .Kp = 6.0f,
    .Ki = 1.2f,
    .Kd = 0.3f,
    
    .setpoint = 0.0f,
    
    .out_min = -2000.0f,
    .out_max = 2000.0f,
    
    .integral = 0.0f,
    .prev_error = 0.0f,
    .output = 0.0f
};

// ========== 右电机PID ==========
PID_t pid_right = {
    .Kp = 6.0f,
    .Ki = 1.2f,
    .Kd = 0.3f,
    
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
    if (pid->integral > 2000.0f) pid->integral = 2000.0f;
    if (pid->integral < -2000.0f) pid->integral = -2000.0f;
    
    // 计算输出
    pid->output = pid->Kp * error + pid->Ki * pid->integral + pid->Kd * (error - pid->prev_error);
    
    // 钳位
    if (pid->output > pid->out_max) pid->output = pid->out_max;
    if (pid->output < pid->out_min) pid->output = pid->out_min;
    
    // 保存误差
    pid->prev_error = error;
}