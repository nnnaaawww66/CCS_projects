#ifndef TRACKING_H
#define TRACKING_H

#include <stdint.h>
#include <stdbool.h>

// ---- 传感器引脚 ----
#define SENSOR_PORT    (GPIOA)
#define PIN_L2         sensor_sensor0_PIN
#define PIN_L1         sensor_sensor1_PIN
#define PIN_CT         sensor_sensor2_PIN
#define PIN_R1         sensor_sensor3_PIN
#define PIN_R2         sensor_sensor4_PIN

#define LINE_BLACK     0
#define LINE_WHITE     1

#define PWM_MAX        2000

typedef struct {
    bool    l2, l1, ct, r1, r2;   // 传感器原始值
    int16_t dev;                   // 偏差 -1000~+1000
} Sensor_t;

// 方向指示
typedef enum { DIR_LEFT = -1, DIR_STRAIGHT = 0, DIR_RIGHT = 1 } Dir_t;

typedef struct {
    Sensor_t sen;

    int16_t target;     // 编码器目标速度（脉冲/20ms）
    int16_t gain;       // 转向强度
    int16_t step;       // 调速步长
    int16_t min_pwm;    // 最低PWM

    int16_t base;       // 共享基础PWM（只用一个，不打架）
    int16_t out_l;      // 左轮输出
    int16_t out_r;      // 右轮输出

    Dir_t   dir;        // 当前转向方向
} Trk_t;

extern Trk_t trk;

void Tracking_Init(void);
void Tracking_Update(void);

#endif
