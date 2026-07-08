/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G350X
#define CONFIG_MSPM0G3507

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)


#define CPUCLK_FREQ                                                     32000000



/* Defines for PWMA */
#define PWMA_INST                                                          TIMG8
#define PWMA_INST_IRQHandler                                    TIMG8_IRQHandler
#define PWMA_INST_INT_IRQN                                      (TIMG8_INT_IRQn)
#define PWMA_INST_CLK_FREQ                                              32000000
/* GPIO defines for channel 0 */
#define GPIO_PWMA_C0_PORT                                                  GPIOA
#define GPIO_PWMA_C0_PIN                                           DL_GPIO_PIN_7
#define GPIO_PWMA_C0_IOMUX                                       (IOMUX_PINCM14)
#define GPIO_PWMA_C0_IOMUX_FUNC                      IOMUX_PINCM14_PF_TIMG8_CCP0
#define GPIO_PWMA_C0_IDX                                     DL_TIMER_CC_0_INDEX

/* Defines for PWMB */
#define PWMB_INST                                                          TIMG0
#define PWMB_INST_IRQHandler                                    TIMG0_IRQHandler
#define PWMB_INST_INT_IRQN                                      (TIMG0_INT_IRQn)
#define PWMB_INST_CLK_FREQ                                              32000000
/* GPIO defines for channel 0 */
#define GPIO_PWMB_C0_PORT                                                  GPIOB
#define GPIO_PWMB_C0_PIN                                          DL_GPIO_PIN_10
#define GPIO_PWMB_C0_IOMUX                                       (IOMUX_PINCM27)
#define GPIO_PWMB_C0_IOMUX_FUNC                      IOMUX_PINCM27_PF_TIMG0_CCP0
#define GPIO_PWMB_C0_IDX                                     DL_TIMER_CC_0_INDEX



/* Defines for decoder_timer */
#define decoder_timer_INST                                               (TIMA0)
#define decoder_timer_INST_IRQHandler                           TIMA0_IRQHandler
#define decoder_timer_INST_INT_IRQN                             (TIMA0_INT_IRQn)
#define decoder_timer_INST_LOAD_VALUE                                     (799U)




/* Defines for OLED_I2C */
#define OLED_I2C_INST                                                       I2C1
#define OLED_I2C_INST_IRQHandler                                 I2C1_IRQHandler
#define OLED_I2C_INST_INT_IRQN                                     I2C1_INT_IRQn
#define OLED_I2C_BUS_SPEED_HZ                                             400000
#define GPIO_OLED_I2C_SDA_PORT                                             GPIOB
#define GPIO_OLED_I2C_SDA_PIN                                      DL_GPIO_PIN_3
#define GPIO_OLED_I2C_IOMUX_SDA                                  (IOMUX_PINCM16)
#define GPIO_OLED_I2C_IOMUX_SDA_FUNC                   IOMUX_PINCM16_PF_I2C1_SDA
#define GPIO_OLED_I2C_SCL_PORT                                             GPIOB
#define GPIO_OLED_I2C_SCL_PIN                                      DL_GPIO_PIN_2
#define GPIO_OLED_I2C_IOMUX_SCL                                  (IOMUX_PINCM15)
#define GPIO_OLED_I2C_IOMUX_SCL_FUNC                   IOMUX_PINCM15_PF_I2C1_SCL


/* Defines for UART_0 */
#define UART_0_INST                                                        UART0
#define UART_0_INST_FREQUENCY                                           32000000
#define UART_0_INST_IRQHandler                                  UART0_IRQHandler
#define UART_0_INST_INT_IRQN                                      UART0_INT_IRQn
#define GPIO_UART_0_RX_PORT                                                GPIOA
#define GPIO_UART_0_TX_PORT                                                GPIOA
#define GPIO_UART_0_RX_PIN                                         DL_GPIO_PIN_1
#define GPIO_UART_0_TX_PIN                                         DL_GPIO_PIN_0
#define GPIO_UART_0_IOMUX_RX                                      (IOMUX_PINCM2)
#define GPIO_UART_0_IOMUX_TX                                      (IOMUX_PINCM1)
#define GPIO_UART_0_IOMUX_RX_FUNC                       IOMUX_PINCM2_PF_UART0_RX
#define GPIO_UART_0_IOMUX_TX_FUNC                       IOMUX_PINCM1_PF_UART0_TX
#define UART_0_BAUD_RATE                                                  (9600)
#define UART_0_IBRD_32_MHZ_9600_BAUD                                       (208)
#define UART_0_FBRD_32_MHZ_9600_BAUD                                        (21)
/* Defines for UART_1 */
#define UART_1_INST                                                        UART1
#define UART_1_INST_FREQUENCY                                           32000000
#define UART_1_INST_IRQHandler                                  UART1_IRQHandler
#define UART_1_INST_INT_IRQN                                      UART1_INT_IRQn
#define GPIO_UART_1_RX_PORT                                                GPIOA
#define GPIO_UART_1_TX_PORT                                                GPIOA
#define GPIO_UART_1_RX_PIN                                        DL_GPIO_PIN_18
#define GPIO_UART_1_TX_PIN                                        DL_GPIO_PIN_17
#define GPIO_UART_1_IOMUX_RX                                     (IOMUX_PINCM40)
#define GPIO_UART_1_IOMUX_TX                                     (IOMUX_PINCM39)
#define GPIO_UART_1_IOMUX_RX_FUNC                      IOMUX_PINCM40_PF_UART1_RX
#define GPIO_UART_1_IOMUX_TX_FUNC                      IOMUX_PINCM39_PF_UART1_TX
#define UART_1_BAUD_RATE                                                  (9600)
#define UART_1_IBRD_32_MHZ_9600_BAUD                                       (208)
#define UART_1_FBRD_32_MHZ_9600_BAUD                                        (21)
/* Defines for UART_2 */
#define UART_2_INST                                                        UART2
#define UART_2_INST_FREQUENCY                                           32000000
#define UART_2_INST_IRQHandler                                  UART2_IRQHandler
#define UART_2_INST_INT_IRQN                                      UART2_INT_IRQn
#define GPIO_UART_2_RX_PORT                                                GPIOB
#define GPIO_UART_2_TX_PORT                                                GPIOB
#define GPIO_UART_2_RX_PIN                                        DL_GPIO_PIN_16
#define GPIO_UART_2_TX_PIN                                        DL_GPIO_PIN_15
#define GPIO_UART_2_IOMUX_RX                                     (IOMUX_PINCM33)
#define GPIO_UART_2_IOMUX_TX                                     (IOMUX_PINCM32)
#define GPIO_UART_2_IOMUX_RX_FUNC                      IOMUX_PINCM33_PF_UART2_RX
#define GPIO_UART_2_IOMUX_TX_FUNC                      IOMUX_PINCM32_PF_UART2_TX
#define UART_2_BAUD_RATE                                                  (9600)
#define UART_2_IBRD_32_MHZ_9600_BAUD                                       (208)
#define UART_2_FBRD_32_MHZ_9600_BAUD                                        (21)
/* Defines for UART_3 */
#define UART_3_INST                                                        UART3
#define UART_3_INST_FREQUENCY                                           32000000
#define UART_3_INST_IRQHandler                                  UART3_IRQHandler
#define UART_3_INST_INT_IRQN                                      UART3_INT_IRQn
#define GPIO_UART_3_RX_PORT                                                GPIOA
#define GPIO_UART_3_TX_PORT                                                GPIOB
#define GPIO_UART_3_RX_PIN                                        DL_GPIO_PIN_13
#define GPIO_UART_3_TX_PIN                                        DL_GPIO_PIN_12
#define GPIO_UART_3_IOMUX_RX                                     (IOMUX_PINCM35)
#define GPIO_UART_3_IOMUX_TX                                     (IOMUX_PINCM29)
#define GPIO_UART_3_IOMUX_RX_FUNC                      IOMUX_PINCM35_PF_UART3_RX
#define GPIO_UART_3_IOMUX_TX_FUNC                      IOMUX_PINCM29_PF_UART3_TX
#define UART_3_BAUD_RATE                                                  (9600)
#define UART_3_IBRD_32_MHZ_9600_BAUD                                       (208)
#define UART_3_FBRD_32_MHZ_9600_BAUD                                        (21)





/* Defines for AIN1: GPIOA.8 with pinCMx 19 on package pin 54 */
#define motor_AIN1_PORT                                                  (GPIOA)
#define motor_AIN1_PIN                                           (DL_GPIO_PIN_8)
#define motor_AIN1_IOMUX                                         (IOMUX_PINCM19)
/* Defines for AIN2: GPIOA.9 with pinCMx 20 on package pin 55 */
#define motor_AIN2_PORT                                                  (GPIOA)
#define motor_AIN2_PIN                                           (DL_GPIO_PIN_9)
#define motor_AIN2_IOMUX                                         (IOMUX_PINCM20)
/* Defines for decoder_1A: GPIOB.7 with pinCMx 24 on package pin 59 */
#define motor_decoder_1A_PORT                                            (GPIOB)
// pins affected by this interrupt request:["decoder_1A","decoder_1B","decoder_2A","decoder_2B"]
#define motor_INT_IRQN                                          (GPIOB_INT_IRQn)
#define motor_INT_IIDX                          (DL_INTERRUPT_GROUP1_IIDX_GPIOB)
#define motor_decoder_1A_IIDX                                (DL_GPIO_IIDX_DIO7)
#define motor_decoder_1A_PIN                                     (DL_GPIO_PIN_7)
#define motor_decoder_1A_IOMUX                                   (IOMUX_PINCM24)
/* Defines for decoder_1B: GPIOB.6 with pinCMx 23 on package pin 58 */
#define motor_decoder_1B_PORT                                            (GPIOB)
#define motor_decoder_1B_IIDX                                (DL_GPIO_IIDX_DIO6)
#define motor_decoder_1B_PIN                                     (DL_GPIO_PIN_6)
#define motor_decoder_1B_IOMUX                                   (IOMUX_PINCM23)
/* Defines for STBY: GPIOB.11 with pinCMx 28 on package pin 63 */
#define motor_STBY_PORT                                                  (GPIOB)
#define motor_STBY_PIN                                          (DL_GPIO_PIN_11)
#define motor_STBY_IOMUX                                         (IOMUX_PINCM28)
/* Defines for decoder_2A: GPIOB.9 with pinCMx 26 on package pin 61 */
#define motor_decoder_2A_PORT                                            (GPIOB)
#define motor_decoder_2A_IIDX                                (DL_GPIO_IIDX_DIO9)
#define motor_decoder_2A_PIN                                     (DL_GPIO_PIN_9)
#define motor_decoder_2A_IOMUX                                   (IOMUX_PINCM26)
/* Defines for decoder_2B: GPIOB.8 with pinCMx 25 on package pin 60 */
#define motor_decoder_2B_PORT                                            (GPIOB)
#define motor_decoder_2B_IIDX                                (DL_GPIO_IIDX_DIO8)
#define motor_decoder_2B_PIN                                     (DL_GPIO_PIN_8)
#define motor_decoder_2B_IOMUX                                   (IOMUX_PINCM25)
/* Defines for BIN1: GPIOB.5 with pinCMx 18 on package pin 53 */
#define motor_BIN1_PORT                                                  (GPIOB)
#define motor_BIN1_PIN                                           (DL_GPIO_PIN_5)
#define motor_BIN1_IOMUX                                         (IOMUX_PINCM18)
/* Defines for BIN2: GPIOB.4 with pinCMx 17 on package pin 52 */
#define motor_BIN2_PORT                                                  (GPIOB)
#define motor_BIN2_PIN                                           (DL_GPIO_PIN_4)
#define motor_BIN2_IOMUX                                         (IOMUX_PINCM17)
/* Port definition for Pin Group sensor */
#define sensor_PORT                                                      (GPIOA)

/* Defines for sensor0: GPIOA.27 with pinCMx 60 on package pin 31 */
#define sensor_sensor0_PIN                                      (DL_GPIO_PIN_27)
#define sensor_sensor0_IOMUX                                     (IOMUX_PINCM60)
/* Defines for sensor1: GPIOA.28 with pinCMx 3 on package pin 35 */
#define sensor_sensor1_PIN                                      (DL_GPIO_PIN_28)
#define sensor_sensor1_IOMUX                                      (IOMUX_PINCM3)
/* Defines for sensor2: GPIOA.29 with pinCMx 4 on package pin 36 */
#define sensor_sensor2_PIN                                      (DL_GPIO_PIN_29)
#define sensor_sensor2_IOMUX                                      (IOMUX_PINCM4)
/* Defines for sensor3: GPIOA.30 with pinCMx 5 on package pin 37 */
#define sensor_sensor3_PIN                                      (DL_GPIO_PIN_30)
#define sensor_sensor3_IOMUX                                      (IOMUX_PINCM5)
/* Defines for sensor4: GPIOA.31 with pinCMx 6 on package pin 39 */
#define sensor_sensor4_PIN                                      (DL_GPIO_PIN_31)
#define sensor_sensor4_IOMUX                                      (IOMUX_PINCM6)


/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);
void SYSCFG_DL_PWMA_init(void);
void SYSCFG_DL_PWMB_init(void);
void SYSCFG_DL_decoder_timer_init(void);
void SYSCFG_DL_OLED_I2C_init(void);
void SYSCFG_DL_UART_0_init(void);
void SYSCFG_DL_UART_1_init(void);
void SYSCFG_DL_UART_2_init(void);
void SYSCFG_DL_UART_3_init(void);


bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
