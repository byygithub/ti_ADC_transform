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


#define GPIO_HFXT_PORT                                                     GPIOA
#define GPIO_HFXIN_PIN                                             DL_GPIO_PIN_5
#define GPIO_HFXIN_IOMUX                                         (IOMUX_PINCM10)
#define GPIO_HFXOUT_PIN                                            DL_GPIO_PIN_6
#define GPIO_HFXOUT_IOMUX                                        (IOMUX_PINCM11)
#define CPUCLK_FREQ                                                     80000000



/* Defines for TIMER_0 */
#define TIMER_0_INST                                                     (TIMA0)
#define TIMER_0_INST_IRQHandler                                 TIMA0_IRQHandler
#define TIMER_0_INST_INT_IRQN                                   (TIMA0_INT_IRQn)
#define TIMER_0_INST_LOAD_VALUE                                         (19530U)

/* Defines for PWM_DAC_X (PA18 via TIMG7 CCP1) */
#define PWM_DAC_X_INST                                                    (TIMG7)
#define PWM_DAC_X_INST_IRQHandler                                TIMG7_IRQHandler
#define PWM_DAC_X_INST_INT_IRQN                                  (TIMG7_INT_IRQn)
#define PWM_DAC_X_INST_CLK_FREQ                                           10000000
#define PWM_DAC_X_INST_LOAD_VALUE                                         (4095U)
#define GPIO_PWM_DAC_X_PORT                                                GPIOA
#define GPIO_PWM_DAC_X_PIN                                        DL_GPIO_PIN_18
#define GPIO_PWM_DAC_X_IOMUX                                      (IOMUX_PINCM40)
#define GPIO_PWM_DAC_X_IOMUX_FUNC                  IOMUX_PINCM40_PF_TIMG7_CCP1
#define GPIO_PWM_DAC_X_IDX                                   DL_TIMER_CC_1_INDEX

/* Defines for PWM_DAC_Y (PB18 via TIMA1 CCP1) */
#define PWM_DAC_Y_INST                                                    (TIMA1)
#define PWM_DAC_Y_INST_IRQHandler                                TIMA1_IRQHandler
#define PWM_DAC_Y_INST_INT_IRQN                                  (TIMA1_INT_IRQn)
#define PWM_DAC_Y_INST_CLK_FREQ                                           40000000
#define PWM_DAC_Y_INST_LOAD_VALUE                                         (4095U)
#define GPIO_PWM_DAC_Y_PORT                                                GPIOB
#define GPIO_PWM_DAC_Y_PIN                                        DL_GPIO_PIN_18
#define GPIO_PWM_DAC_Y_IOMUX                                      (IOMUX_PINCM44)
#define GPIO_PWM_DAC_Y_IOMUX_FUNC                  IOMUX_PINCM44_PF_TIMA1_CCP1
#define GPIO_PWM_DAC_Y_IDX                                   DL_TIMER_CC_1_INDEX




/* Defines for I2C_0 */
#define I2C_0_INST                                                          I2C0
#define I2C_0_INST_IRQHandler                                    I2C0_IRQHandler
#define I2C_0_INST_INT_IRQN                                        I2C0_INT_IRQn
#define I2C_0_BUS_SPEED_HZ                                                100000
#define GPIO_I2C_0_SDA_PORT                                                GPIOA
#define GPIO_I2C_0_SDA_PIN                                        DL_GPIO_PIN_28
#define GPIO_I2C_0_IOMUX_SDA                                      (IOMUX_PINCM3)
#define GPIO_I2C_0_IOMUX_SDA_FUNC                       IOMUX_PINCM3_PF_I2C0_SDA
#define GPIO_I2C_0_SCL_PORT                                                GPIOA
#define GPIO_I2C_0_SCL_PIN                                        DL_GPIO_PIN_31
#define GPIO_I2C_0_IOMUX_SCL                                      (IOMUX_PINCM6)
#define GPIO_I2C_0_IOMUX_SCL_FUNC                       IOMUX_PINCM6_PF_I2C0_SCL


/* Defines for UART_0 */
#define UART_0_INST                                                        UART0
#define UART_0_INST_FREQUENCY                                           20000000
#define UART_0_INST_IRQHandler                                  UART0_IRQHandler
#define UART_0_INST_INT_IRQN                                      UART0_INT_IRQn
#define GPIO_UART_0_RX_PORT                                                GPIOA
#define GPIO_UART_0_TX_PORT                                                GPIOA
#define GPIO_UART_0_RX_PIN                                        DL_GPIO_PIN_11
#define GPIO_UART_0_TX_PIN                                        DL_GPIO_PIN_10
#define GPIO_UART_0_IOMUX_RX                                     (IOMUX_PINCM22)
#define GPIO_UART_0_IOMUX_TX                                     (IOMUX_PINCM21)
#define GPIO_UART_0_IOMUX_RX_FUNC                      IOMUX_PINCM22_PF_UART0_RX
#define GPIO_UART_0_IOMUX_TX_FUNC                      IOMUX_PINCM21_PF_UART0_TX
#define UART_0_BAUD_RATE                                                (115200)
#define UART_0_IBRD_20_MHZ_115200_BAUD                                      (10)
#define UART_0_FBRD_20_MHZ_115200_BAUD                                      (54)
/* Defines for UART_1 */
#define UART_1_INST                                                        UART1
#define UART_1_INST_FREQUENCY                                           40000000
#define UART_1_INST_IRQHandler                                  UART1_IRQHandler
#define UART_1_INST_INT_IRQN                                      UART1_INT_IRQn
#define GPIO_UART_1_RX_PORT                                                GPIOB
#define GPIO_UART_1_TX_PORT                                                GPIOB
#define GPIO_UART_1_RX_PIN                                         DL_GPIO_PIN_7
#define GPIO_UART_1_TX_PIN                                         DL_GPIO_PIN_6
#define GPIO_UART_1_IOMUX_RX                                    (IOMUX_PINCM24)
#define GPIO_UART_1_IOMUX_TX                                    (IOMUX_PINCM23)
#define GPIO_UART_1_IOMUX_RX_FUNC                      IOMUX_PINCM24_PF_UART1_RX
#define GPIO_UART_1_IOMUX_TX_FUNC                      IOMUX_PINCM23_PF_UART1_TX
#define UART_1_BAUD_RATE                                                (115200)
#define UART_1_IBRD_40_MHZ_115200_BAUD                                      (21)
#define UART_1_FBRD_40_MHZ_115200_BAUD                                      (45)





/* Defines for ADC1 */
#define ADC1_INST                                                           ADC0
#define ADC1_INST_IRQHandler                                     ADC0_IRQHandler
#define ADC1_INST_INT_IRQN                                       (ADC0_INT_IRQn)
#define ADC1_ADCMEM_ADC_Channel0                              DL_ADC12_MEM_IDX_0
#define ADC1_ADCMEM_ADC_Channel1                              DL_ADC12_MEM_IDX_1
#define ADC1_ADCMEM_ADC_Channel0_REF             DL_ADC12_REFERENCE_VOLTAGE_VDDA
#define ADC1_ADCMEM_ADC_Channel0_REF_VOLTAGE_V                                     3.3
#define GPIO_ADC1_C0_PORT                                                  GPIOA
#define GPIO_ADC1_C0_PIN                                          DL_GPIO_PIN_25
#define GPIO_ADC1_C0_IOMUX                                        (IOMUX_PINCM55)
#define GPIO_ADC1_C1_PORT                                                  GPIOB
#define GPIO_ADC1_C1_PIN                                          DL_GPIO_PIN_24
#define GPIO_ADC1_C1_IOMUX                                        (IOMUX_PINCM52)

/* Defines for DAC0 */
#define DAC0_INST                                                           DAC0
#define GPIO_DAC0_OUT_PORT                                                  GPIOA
#define GPIO_DAC0_OUT_PIN                                         DL_GPIO_PIN_20
#define GPIO_DAC0_OUT_IOMUX                                      (IOMUX_PINCM43)
#define GPIO_DAC0_OUT_IOMUX_FUNC                       IOMUX_PINCM43_PF_DAC0_OUT

/* Defines for DAC1 */
#define DAC1_INST                                                           DAC1
#define GPIO_DAC1_OUT_PORT                                                  GPIOA
#define GPIO_DAC1_OUT_PIN                                         DL_GPIO_PIN_19
#define GPIO_DAC1_OUT_IOMUX                                      (IOMUX_PINCM42)
#define GPIO_DAC1_OUT_IOMUX_FUNC                       IOMUX_PINCM42_PF_DAC1_OUT



/* Defines for DMA_CH0 */
#define DMA_CH0_CHAN_ID                                                      (0)
#define UART_1_INST_DMA_TRIGGER                              (DMA_UART1_RX_TRIG)


/* Port definition for Pin Group LED */
#define LED_PORT                                                         (GPIOB)

/* Defines for PIN_22: GPIOB.22 with pinCMx 50 on package pin 21 */
#define LED_PIN_22_PIN                                          (DL_GPIO_PIN_22)
#define LED_PIN_22_IOMUX                                         (IOMUX_PINCM50)
/* Port definition for Pin Group GPIO_LA */
#define GPIO_LA_PORT                                                     (GPIOA)

/* Defines for PIN_LA: GPIOA.12 with pinCMx 34 on package pin 5 */
#define GPIO_LA_PIN_LA_PIN                                      (DL_GPIO_PIN_12)
#define GPIO_LA_PIN_LA_IOMUX                                     (IOMUX_PINCM34)
/* Port definition for Pin Group GPIO_LB */
#define GPIO_LB_PORT                                                     (GPIOA)

/* Defines for PIN_LB: GPIOA.13 with pinCMx 35 on package pin 6 */
#define GPIO_LB_PIN_LB_PIN                                      (DL_GPIO_PIN_13)
#define GPIO_LB_PIN_LB_IOMUX                                     (IOMUX_PINCM35)
/* Port definition for Pin Group GPIO_LC */
#define GPIO_LC_PORT                                                     (GPIOA)

/* Defines for PIN_LC: GPIOA.14 with pinCMx 36 on package pin 7 */
#define GPIO_LC_PIN_LC_PIN                                      (DL_GPIO_PIN_14)
#define GPIO_LC_PIN_LC_IOMUX                                     (IOMUX_PINCM36)
/* Port definition for Pin Group GPIO_LD */
#define GPIO_LD_PORT                                                     (GPIOA)

/* Defines for PIN_LD: GPIOA.7 with pinCMx 14 on package pin 49 */
#define GPIO_LD_PIN_LD_PIN                                       (DL_GPIO_PIN_7)
#define GPIO_LD_PIN_LD_IOMUX                                     (IOMUX_PINCM14)
/* Port definition for Pin Group GPIO_RA */
#define GPIO_RA_PORT                                                     (GPIOB)

/* Defines for PIN_RA: GPIOB.4 with pinCMx 17 on package pin 52 */
#define GPIO_RA_PIN_RA_PIN                                       (DL_GPIO_PIN_4)
#define GPIO_RA_PIN_RA_IOMUX                                     (IOMUX_PINCM17)
/* Port definition for Pin Group GPIO_RB */
#define GPIO_RB_PORT                                                     (GPIOB)

/* Defines for PIN_RB: GPIOB.12 with pinCMx 29 on package pin 64 */
#define GPIO_RB_PIN_RB_PIN                                      (DL_GPIO_PIN_12)
#define GPIO_RB_PIN_RB_IOMUX                                     (IOMUX_PINCM29)
/* Port definition for Pin Group GPIO_RC */
#define GPIO_RC_PORT                                                     (GPIOB)

/* Defines for PIN_RC: GPIOB.15 with pinCMx 32 on package pin 3 */
#define GPIO_RC_PIN_RC_PIN                                      (DL_GPIO_PIN_15)
#define GPIO_RC_PIN_RC_IOMUX                                     (IOMUX_PINCM32)
/* Port definition for Pin Group GPIO_RD */
#define GPIO_RD_PORT                                                     (GPIOB)

/* Defines for PIN_RD: GPIOB.13 with pinCMx 30 on package pin 1 */
#define GPIO_RD_PIN_RD_PIN                                      (DL_GPIO_PIN_13)
#define GPIO_RD_PIN_RD_IOMUX                                     (IOMUX_PINCM30)
/* Port definition for Pin Group GPIO_tracker_1 */
#define GPIO_tracker_1_PORT                                              (GPIOA)

/* Defines for PIN_tracker_1: GPIOA.15 with pinCMx 37 on package pin 8 */
#define GPIO_tracker_1_PIN_tracker_1_PIN                        (DL_GPIO_PIN_15)
#define GPIO_tracker_1_PIN_tracker_1_IOMUX                       (IOMUX_PINCM37)
/* Port definition for Pin Group GPIO_tracker_2 */
#define GPIO_tracker_2_PORT                                              (GPIOB)

/* Defines for PIN_tracker_2: GPIOB.11 with pinCMx 28 on package pin 63 */
#define GPIO_tracker_2_PIN_tracker_2_PIN                        (DL_GPIO_PIN_11)
#define GPIO_tracker_2_PIN_tracker_2_IOMUX                       (IOMUX_PINCM28)
/* Port definition for Pin Group GPIO_tracker_3 */
#define GPIO_tracker_3_PORT                                              (GPIOA)

/* Defines for PIN_tracker_3: GPIOA.4 with pinCMx 9 on package pin 44 */
#define GPIO_tracker_3_PIN_tracker_3_PIN                         (DL_GPIO_PIN_4)
#define GPIO_tracker_3_PIN_tracker_3_IOMUX                        (IOMUX_PINCM9)
/* Port definition for Pin Group GPIO_tracker_4 */
#define GPIO_tracker_4_PORT                                              (GPIOB)

/* Defines for PIN_tracker_4: GPIOB.5 with pinCMx 18 on package pin 53 */
#define GPIO_tracker_4_PIN_tracker_4_PIN                         (DL_GPIO_PIN_5)
#define GPIO_tracker_4_PIN_tracker_4_IOMUX                       (IOMUX_PINCM18)
/* Port definition for Pin Group GPIO_tracker_5 */
#define GPIO_tracker_5_PORT                                              (GPIOB)

/* Defines for PIN_tracker_5: GPIOB.10 with pinCMx 27 on package pin 62 */
#define GPIO_tracker_5_PIN_tracker_5_PIN                        (DL_GPIO_PIN_10)
#define GPIO_tracker_5_PIN_tracker_5_IOMUX                       (IOMUX_PINCM27)
/* Port definition for Pin Group Gray_Address */
#define Gray_Address_PORT                                                (GPIOB)

/* Defines for PIN_0: GPIOB.0 with pinCMx 12 on package pin 47 */
#define Gray_Address_PIN_0_PIN                                   (DL_GPIO_PIN_0)
#define Gray_Address_PIN_0_IOMUX                                 (IOMUX_PINCM12)
/* Defines for PIN_1: GPIOB.1 with pinCMx 13 on package pin 48 */
#define Gray_Address_PIN_1_PIN                                   (DL_GPIO_PIN_1)
#define Gray_Address_PIN_1_IOMUX                                 (IOMUX_PINCM13)
/* Defines for PIN_2: GPIOB.2 with pinCMx 15 on package pin 50 */
#define Gray_Address_PIN_2_PIN                                   (DL_GPIO_PIN_2)
#define Gray_Address_PIN_2_IOMUX                                 (IOMUX_PINCM15)
/* Port definition for Pin Group Serial */
#define Serial_PORT                                                      (GPIOB)

/* Defines for DAT: GPIOB.8 with pinCMx 25 on package pin 60 */
#define Serial_DAT_PIN                                           (DL_GPIO_PIN_8)
#define Serial_DAT_IOMUX                                         (IOMUX_PINCM25)
/* Defines for CLK: GPIOB.9 with pinCMx 26 on package pin 61 */
#define Serial_CLK_PIN                                           (DL_GPIO_PIN_9)
#define Serial_CLK_IOMUX                                         (IOMUX_PINCM26)
/* Port definition for Pin Group Software_iic */
#define Software_iic_PORT                                                (GPIOA)

/* Defines for SDA: GPIOA.1 with pinCMx 2 on package pin 34 */
#define Software_iic_SDA_PIN                                     (DL_GPIO_PIN_1)
#define Software_iic_SDA_IOMUX                                    (IOMUX_PINCM2)
/* Defines for SCL: GPIOA.0 with pinCMx 1 on package pin 33 */
#define Software_iic_SCL_PIN                                     (DL_GPIO_PIN_0)
#define Software_iic_SCL_IOMUX                                    (IOMUX_PINCM1)



/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);
void SYSCFG_DL_TIMER_0_init(void);
void SYSCFG_DL_PWM_DAC_X_init(void);
void SYSCFG_DL_PWM_DAC_Y_init(void);
void SYSCFG_DL_I2C_0_init(void);
void SYSCFG_DL_UART_0_init(void);
void SYSCFG_DL_UART_1_init(void);
void SYSCFG_DL_ADC1_init(void);
void SYSCFG_DL_DMA_init(void);

void SYSCFG_DL_SYSTICK_init(void);

bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
