#ifndef __PID_H__
#define __PID_H__

// ============== PID结构体定义 ==============
typedef struct {
    float Kp, Ki, Kd;
    float setpoint;
    float out_min, out_max;
    
    float integral;
    float prev_error;
    float output;
} PID_t;

// 声明左右两个PID对象
extern PID_t pid_left;
extern PID_t pid_right;

// PID更新函数（传入PID指针）
void PID_Update(PID_t *pid, float measurement);

#endif