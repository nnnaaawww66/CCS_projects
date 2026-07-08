#include "tracking.h"
#include "ti_msp_dl_config.h"
#include "motor.h"

Trk_t trk = {
    .target  = 20,
    .gain    = 400,
    .step    = 10,
    .min_pwm = 200,
    .base    = 200,
    .out_l   = 0,
    .out_r   = 0,
    .dir     = DIR_STRAIGHT,
};

void Tracking_Init(void)
{
    trk.target  = 20;
    trk.gain    = 400;
    trk.step    = 10;
    trk.min_pwm = 200;
    trk.base    = 200;
    trk.out_l   = 0;
    trk.out_r   = 0;
    trk.dir     = DIR_STRAIGHT;
}

// 读一个传感器，3次采样多数表决
static bool read_pin(uint32_t pin)
{
    int n = 0;
    for (int i = 0; i < 3; i++)
        if (DL_GPIO_readPins(SENSOR_PORT, pin)) n++;
    return (n >= 2) ? LINE_WHITE : LINE_BLACK;
}

// 读全部传感器 + 计算偏差
static void read_all(void)
{
    trk.sen.l2 = read_pin(PIN_L2);
    trk.sen.l1 = read_pin(PIN_L1);
    trk.sen.ct = read_pin(PIN_CT);
    trk.sen.r1 = read_pin(PIN_R1);
    trk.sen.r2 = read_pin(PIN_R2);

    // 加权重心：权重 -4 -2 0 2 4，比例因子 250
    int8_t  s[5] = { trk.sen.l2 == LINE_BLACK, trk.sen.l1 == LINE_BLACK,
                     trk.sen.ct == LINE_BLACK, trk.sen.r1 == LINE_BLACK,
                     trk.sen.r2 == LINE_BLACK };
    int8_t  w[5] = { -4, -2, 0, 2, 4 };

    int32_t sw = 0, sv = 0;
    for (int i = 0; i < 5; i++) { sw += s[i] * w[i]; sv += s[i]; }

    trk.sen.dev = (sv == 0) ? 0 : (int16_t)((sw * 250) / sv);
    if (trk.sen.dev > 1000)  trk.sen.dev = 1000;
    if (trk.sen.dev < -1000) trk.sen.dev = -1000;
}

void Tracking_Update(void)
{
    // 1. 读传感器
    read_all();

    // 2. 判断方向
    if      (trk.sen.dev < -20) trk.dir = DIR_LEFT;
    else if (trk.sen.dev >  20) trk.dir = DIR_RIGHT;
    else                         trk.dir = DIR_STRAIGHT;

    // 3. 编码器调速（用两轮平均速度，只调一个 base，不跟转向打架）
    int16_t spd_l  = Motor_Left_GetSpeed();
    int16_t spd_r  = Motor_Right_GetSpeed();
    int16_t spd_avg = (spd_l + spd_r) / 2;

    int16_t err    = trk.target - spd_avg;
    trk.base      += (int16_t)(((int32_t)err * trk.step) / 10);

    if (trk.base < trk.min_pwm) trk.base = trk.min_pwm;
    if (trk.base > PWM_MAX)     trk.base = PWM_MAX;

    // 4. 差速转向
    //    dev<0 线偏左 → 左转 → 右轮快
    //    dev>0 线偏右 → 右转 → 左轮快
    int16_t turn  = (int16_t)(((int32_t)trk.sen.dev * trk.gain) / 1000);

    trk.out_l = trk.base + turn;
    trk.out_r = trk.base - turn;

    // 5. 限幅
    if (trk.out_l < 0)       trk.out_l = 0;
    if (trk.out_l > PWM_MAX) trk.out_l = PWM_MAX;
    if (trk.out_r < 0)       trk.out_r = 0;
    if (trk.out_r > PWM_MAX) trk.out_r = PWM_MAX;
}
