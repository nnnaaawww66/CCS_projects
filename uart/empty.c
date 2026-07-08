#include "ti_msp_dl_config.h"

volatile uint8_t g_rxData = 0;
volatile bool g_rxReady = false;
uint8_t i=0;

void UART_0_INST_IRQHandler(void) {
    if (DL_UART_getPendingInterrupt(UART_0_INST) & 0x02) {
        g_rxData = DL_UART_receiveData(UART_0_INST);  // 存起来
        g_rxReady = true;  // 标记收到了
    }
}

int main(void) {
  
    SYSCFG_DL_init();

    NVIC_EnableIRQ(UART_0_INST_INT_IRQN);
    
    while (1) {
        if (g_rxReady) {
            g_rxReady = false;
            DL_UART_transmitData(UART_0_INST, g_rxData);  // 回传
        }
    }
}
