#include "ti_msp_dl_config.h"
#include "oled.h"
#include "decoder.h"
#include "motor.h"
#include "tracking.h"
#include "pid.h"
#include <stdio.h>

extern PID_t pid_left;
extern PID_t pid_right;

int main(void)
{
    SYSCFG_DL_init();
    OLED_Init();
    DECODER_Init();
    Motor_Init();

    while (1) {
        Tracking_Update();

        pid_left.setpoint = trk.target_l;
        PID_Update(&pid_left, (float)Motor_Left_GetSpeed());
        Motor_Left_SetPWM((int16_t)pid_left.output);

        pid_right.setpoint = trk.target_r;
        PID_Update(&pid_right, (float)Motor_Right_GetSpeed());
        Motor_Right_SetPWM((int16_t)pid_right.output);

        char dir_str[16];
        switch (trk.dir_code) {
            case 2:  sprintf(dir_str, "<<<LEFT");   break;
            case 1:  sprintf(dir_str, "<LEFT");     break;
            case 4:  sprintf(dir_str, "RIGHT>>>");  break;
            case 3:  sprintf(dir_str, "RIGHT>");    break;
            default: sprintf(dir_str, "-FORWARD-"); break;
        }
        oled_printf(0, 0, "%-10s", dir_str);
        oled_printf(0, 16, "L:%3d R:%3d",
            Motor_Left_GetSpeed(), Motor_Right_GetSpeed());
        oled_printf(0, 32, "T:L%3.0f R%3.0f",
            trk.target_l, trk.target_r);
        oled_printf(0, 48, "%d%d%d%d%d",
            trk.raw.l2, trk.raw.l1, trk.raw.ct, trk.raw.r1, trk.raw.r2);

        OLED_Refresh();
        delay_ms(20);
    }
}