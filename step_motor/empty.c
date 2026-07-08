/*
 * Copyright (c) 2021, Texas Instruments Incorporated
 * All rights reserved.
 */

#include "ti_msp_dl_config.h"

// 舵机脉宽参数
#define PWM_MIN_PULSE  500     // 0.5ms 最小脉宽 (0度)
#define PWM_MAX_PULSE  2500    // 2.5ms 最大脉宽 (180度)
#define PWM_MID_PULSE  1500    // 1.5ms 中间脉宽 (90度)
#define PWM_STEP       100       // 每次变化步长

// 步进电机参数
#define STEP_PERIOD    4000    // 8kHz
#define STEP_DUTY      2000    // 50%占空比

// 步进电机摆动角度（时间控制）
#define TIME_ANGLE_MS  200     // 摆动角度大小

int main(void)
{
    SYSCFG_DL_init();
    
    // ========== 舵机初始化 ==========
    // 1. 先把舵机归位到90度
    DL_TimerA_setCaptureCompareValue(servo_INST, PWM_MID_PULSE, GPIO_servo_C0_IDX);
    delay_cycles(32000000);  // 延时1秒，给舵机时间转到90度
    
    // 2. 舵机状态变量（从90度开始）
    uint32_t pulse_width = PWM_MID_PULSE;
    int8_t direction = 1;   // 先向右转
    
    // ========== 步进电机初始化 ==========
    DL_GPIO_setPins(step_motor_dir_PORT, step_motor_dir_dir_PIN);
    
    DL_TimerA_setCaptureCompareValue(step_motor_step_INST, STEP_DUTY, GPIO_step_motor_step_C0_IDX);
    DL_TimerA_setLoadValue(step_motor_step_INST, STEP_PERIOD);
    DL_TimerA_startCounter(step_motor_step_INST);
    
    uint8_t step_dir = 1;
    
    while (1) {
        // ========== 舵机控制（左右摆动） ==========
        DL_TimerA_setCaptureCompareValue(servo_INST, pulse_width, GPIO_servo_C0_IDX);
        
        pulse_width += direction * PWM_STEP;
        
        if (pulse_width >= PWM_MAX_PULSE) {
            pulse_width = PWM_MAX_PULSE;
            direction = -1;
        } else if (pulse_width <= PWM_MIN_PULSE) {
            pulse_width = PWM_MIN_PULSE;
            direction = 1;
        }
        
        // ========== 步进电机控制 ==========
        if (step_dir) {
            DL_GPIO_setPins(step_motor_dir_PORT, step_motor_dir_dir_PIN);
            step_dir = 0;
        } else {
            DL_GPIO_clearPins(step_motor_dir_PORT, step_motor_dir_dir_PIN);
            step_dir = 1;
        }
        
        DL_TimerA_startCounter(step_motor_step_INST);
        delay_cycles(TIME_ANGLE_MS * 32000);
        DL_TimerA_stopCounter(step_motor_step_INST);
        
        delay_cycles(320000);  // 100ms停顿
        
        // ========== 延时（控制舵机摆动速度） ==========
        //delay_cycles(10000);
    }
}