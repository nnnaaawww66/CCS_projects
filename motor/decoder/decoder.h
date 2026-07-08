#ifndef __DECODER_H__
#define __DECODER_H__

#include "ti_msp_dl_config.h"

typedef struct{
    int Should_Get_Encoder_Count;   // 将要获得的编码器计数
    int Obtained_Get_Encoder_Count; // 得到的编码器的计数
}Encoder;

void DECODER_Init(void);
int Motor_Get_Encoder(int dir);

#endif
