#include "decoder.h"

volatile Encoder Encoder_A = {0,0};
volatile Encoder Encoder_B = {0,0};

void DECODER_Init(void)
{
    NVIC_EnableIRQ(decoder_timer_INST_INT_IRQN);
    NVIC_EnableIRQ(motor_INT_IRQN);
}

void GROUP1_IRQHandler(void)
{
    uint32_t encoder_interrupt=DL_GPIO_getEnabledInterruptStatus(motor_decoder_1A_PORT,motor_decoder_1A_PIN | motor_decoder_1B_PIN | motor_decoder_2A_PIN | motor_decoder_2B_PIN);
    // encoder1
    if (( encoder_interrupt & motor_decoder_1A_PIN) == motor_decoder_1A_PIN) {
        if (!DL_GPIO_readPins(motor_decoder_1B_PORT, motor_decoder_1B_PIN)) {
            Encoder_A.Should_Get_Encoder_Count--;
        } else {
            Encoder_A.Should_Get_Encoder_Count++;
        }
    } else if ((encoder_interrupt  & motor_decoder_1B_PIN) == motor_decoder_1B_PIN) {
        if (!DL_GPIO_readPins(motor_decoder_1A_PORT, motor_decoder_1A_PIN)) {
            Encoder_A.Should_Get_Encoder_Count++;
        } else {
            Encoder_A.Should_Get_Encoder_Count--;
        }
    }

    // encoder2
    if ((encoder_interrupt & motor_decoder_2A_PIN) == motor_decoder_2A_PIN) {
        if (!DL_GPIO_readPins(motor_decoder_2B_PORT, motor_decoder_2B_PIN)) {
            Encoder_B.Should_Get_Encoder_Count--;
        } else {
            Encoder_B.Should_Get_Encoder_Count++;
        }
    } else if ((encoder_interrupt & motor_decoder_2B_PIN) == motor_decoder_2B_PIN) {
        if (!DL_GPIO_readPins(motor_decoder_2A_PORT, motor_decoder_2A_PIN)) {
            Encoder_B.Should_Get_Encoder_Count++;
        } else {
            Encoder_B.Should_Get_Encoder_Count--;
        }
    }
    DL_GPIO_clearInterruptStatus(motor_decoder_1A_PORT,motor_decoder_1A_PIN | motor_decoder_1B_PIN | motor_decoder_2A_PIN | motor_decoder_2B_PIN);
}


void decoder_timer_INST_IRQHandler(void)
{
    //编码器速度计算
    if (DL_TimerG_getPendingInterrupt(decoder_timer_INST) == DL_TIMER_IIDX_ZERO) {
        /* 两个电机安装相反，所以编码器值也要相反 */
        Encoder_A.Obtained_Get_Encoder_Count = Encoder_A.Should_Get_Encoder_Count;
        Encoder_B.Obtained_Get_Encoder_Count = -Encoder_B.Should_Get_Encoder_Count;
        /* 编码器计数值清零 */
        Encoder_A.Should_Get_Encoder_Count = 0;
        Encoder_B.Should_Get_Encoder_Count = 0;
    }
}

//dir=1 : 返回电机A的速度
//dir=0 : 返回电机B的速度
int Motor_Get_Encoder(int dir)
{
    if (dir)
        return Encoder_A.Obtained_Get_Encoder_Count;
    return Encoder_B.Obtained_Get_Encoder_Count;
}
