#include "ti_msp_dl_config.h"
#include "oled.h"
#include "decoder.h"
#include "motor.h"
#include "tracking.h"

int main(void)
{
    SYSCFG_DL_init();
    OLED_Init();
    DECODER_Init();
    Motor_Init();
    Tracking_Init();

    // === 巡线参数 ===
    trk.target  = 20;    // 编码器目标速度 脉冲/20ms
    trk.gain    = 400;   // 转向强度
    trk.step    = 10;    // 调速响应
    trk.min_pwm = 200;   // 最低PWM

    while (1) {
        Tracking_Update();

        Motor_Left_SetPWM(trk.out_l);
        Motor_Right_SetPWM(trk.out_r);

        // === OLED 显示 ===
        // 第1行: 转向方向 + 偏差
        oled_printf(0, 0, "%s D:%d",
            (trk.dir == DIR_LEFT)  ? "<< LEFT" :
            (trk.dir == DIR_RIGHT) ? "RIGHT>>" : "--STRAIGHT--",
            trk.sen.dev);

        // 第2行: 编码器实时速度 / 目标速度
        oled_printf(0, 16, "L:%d R:%d",
            Motor_Left_GetSpeed(), Motor_Right_GetSpeed());
        oled_printf(0, 32, "TGT:%d PWM:%d", trk.target, trk.base);

        // 第3行: 左右输出PWM
        oled_printf(0, 48, "o:%d %d %d%c%c%c%c%c",
            trk.out_l, trk.out_r,
            trk.sen.l2, trk.sen.l1, trk.sen.ct, trk.sen.r1, trk.sen.r2);

        OLED_Refresh();
        delay_ms(20);
    }
}
