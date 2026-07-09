#ifndef TRACKING_H
#define TRACKING_H

#include <stdint.h>
#include <stdbool.h>
#include "ti_msp_dl_config.h"

// ========== 传感器引脚 ==========
#define SENSOR_PORT         GPIOA
#define PIN_L2              sensor_sensor0_PIN
#define PIN_L1              sensor_sensor1_PIN
#define PIN_CT              sensor_sensor2_PIN
#define PIN_R1              sensor_sensor3_PIN
#define PIN_R2              sensor_sensor4_PIN

#define LINE_BLACK          1   // 黑线为高电平
#define LINE_WHITE          0   // 白线为低电平

typedef struct {
    bool l2, l1, ct, r1, r2;
} SensorRaw_t;

typedef struct {
    SensorRaw_t raw;
    float target_l;             // 左轮期望速度
    float target_r;             // 右轮期望速度
    uint8_t dir_code;           // 0=直行, 1=左微, 2=左大, 3=右微, 4=右大
} Trk_t;

extern Trk_t trk;

void Tracking_Update(void);

#endif