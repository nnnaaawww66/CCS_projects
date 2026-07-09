#include "tracking.h"
#include "ti_msp_dl_config.h"

Trk_t trk = {0};

static bool read_pin(uint32_t pin)
{
    // int n = 0;
    // for (int i = 0; i < 3; i++) {
    //     if (DL_GPIO_readPins(SENSOR_PORT, pin)) n++;
    // }
    // return (n >= 2) ? 1 : 0;
    return DL_GPIO_readPins(SENSOR_PORT, pin);
}

static void update_sensor(void)
{
    trk.raw.l2 = read_pin(PIN_L2);
    trk.raw.l1 = read_pin(PIN_L1);
    trk.raw.ct = read_pin(PIN_CT);
    trk.raw.r1 = read_pin(PIN_R1);
    trk.raw.r2 = read_pin(PIN_R2);
}

void Tracking_Update(void)
{
    update_sensor();

    int road[5] = {
        trk.raw.l2,
        trk.raw.l1,
        trk.raw.ct,
        trk.raw.r1,
        trk.raw.r2
    };

    int flag = 0;
    int sensor_num = 0;
    for (int i = 0; i < 5; i++) {
        if (road[i]) {
            sensor_num++;
            switch (i) {
                case 0: flag += -5; break;
                case 1: flag += -2; break;
                case 2: flag +=  0; break;
                case 3: flag +=  2; break;
                case 4: flag +=  5; break;
            }
        }
    }

    const float BASE_SPEED = 50.0f;
    const float GAIN = 4.0f;

    float left, right;

    if (sensor_num == 0) {
        return;
    } else {
        left  = BASE_SPEED + flag * GAIN;
        right = BASE_SPEED - flag * GAIN;
        
        // 修正方向判断：flag > 0 线偏右 → 右转；flag < 0 线偏左 → 左转
        if (flag > 2) {
            trk.dir_code = 4;   // 大幅右转（RIGHT>>>）
        } else if (flag > 0) {
            trk.dir_code = 3;   // 微调右转（RIGHT>）
        } else if (flag < -2) {
            trk.dir_code = 2;   // 大幅左转（<<<LEFT）
        } else if (flag < 0) {
            trk.dir_code = 1;   // 微调左转（<LEFT）
        } else {
            trk.dir_code = 0;   // 直行（-FORWARD-）
        }
    }

    // if (left  < 0) left  = 0;
    // if (right < 0) right = 0;
    // if (left  > 50) left  = 50;
    // if (right > 50) right = 50;

    trk.target_l = left;
    trk.target_r = right;
}