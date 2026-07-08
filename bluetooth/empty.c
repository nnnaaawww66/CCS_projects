#include "ti_msp_dl_config.h"
#include <string.h>

#define RX_BUFFER_SIZE 128

volatile uint8_t g_rxData = 0;
volatile bool g_rxReady = false;
uint8_t rxBuffer[RX_BUFFER_SIZE];
volatile uint16_t rxIndex = 0;

// 初始化蓝牙模块
void BT_Init(void) {
    // UART已经在SYSCFG_DL_init()中初始化了
    // 只需要使能UART和中断
    DL_UART_enable(BT_INST);
    
    DL_UART_enableInterrupt(BT_INST, DL_UART_INTERRUPT_RX);
    NVIC_EnableIRQ(BT_INST_INT_IRQN);
}

// 发送字符串
void BT_SendString(const char *str) {
    while (*str) {
        while (DL_UART_isTXFIFOFull(BT_INST));
        DL_UART_transmitData(BT_INST, (uint8_t)*str);
        str++;
    }
}

// 发送单个字节
void BT_SendByte(uint8_t data) {
    while (DL_UART_isTXFIFOFull(BT_INST));
    DL_UART_transmitData(BT_INST, data);
}

// UART中断处理函数
void BT_INST_IRQHandler(void) {
    if (DL_UART_getPendingInterrupt(BT_INST) & 0x02) {
        while (!DL_UART_isRXFIFOEmpty(BT_INST)) {
            uint8_t data = DL_UART_receiveData(BT_INST);
            
            if (rxIndex < RX_BUFFER_SIZE - 1) {
                rxBuffer[rxIndex++] = data;
                
                // 收到换行或回车，认为一条消息结束
                if (data == '\n' || data == '\r') {
                    rxBuffer[rxIndex] = '\0';
                    g_rxReady = true;
                }
            } else {
                // 缓冲区满了，重置
                rxIndex = 0;
                memset((void*)rxBuffer, 0, RX_BUFFER_SIZE);
            }
        }
    }
}

// 获取接收到的消息
bool BT_GetMessage(char *buffer, uint16_t maxLen) {
    if (g_rxReady) {
        g_rxReady = false;
        strncpy(buffer, (char*)rxBuffer, maxLen - 1);
        buffer[maxLen - 1] = '\0';
        rxIndex = 0;
        memset((void*)rxBuffer, 0, RX_BUFFER_SIZE);
        return true;
    }
    return false;
}

// 发送AT指令（用于配置HC-05）
void BT_SendAT(const char *cmd) {
    BT_SendString(cmd);
    BT_SendString("\r\n");  // AT指令需要回车换行
}

int main(void) {
    SYSCFG_DL_init();
    BT_Init();
    
    char msgBuffer[RX_BUFFER_SIZE];
    
    // 发送启动消息
    BT_SendString("Bluetooth Ready!\r\n");
    
    while (1) {
        if (BT_GetMessage(msgBuffer, sizeof(msgBuffer))) {
            // 回显收到的消息
            BT_SendString("Received: ");
            BT_SendString(msgBuffer);
            BT_SendString("\r\n");
            
            // 解析指令
            if (strcmp(msgBuffer, "LED_ON") == 0) {
                BT_SendString("LED turned ON\r\n");
                // 这里添加开灯代码
            } else if (strcmp(msgBuffer, "LED_OFF") == 0) {
                BT_SendString("LED turned OFF\r\n");
                // 这里添加关灯代码
            } else if (strcmp(msgBuffer, "AT") == 0) {
                BT_SendString("OK\r\n");
            }
        }
        
        __WFI();
    }
}