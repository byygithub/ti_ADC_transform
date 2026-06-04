#ifndef WHEELCHAIR_TI_PORT_H
#define WHEELCHAIR_TI_PORT_H

#include "ti_msp_dl_config.h"

/*
 * Default mapping aligned to Software_IIC SysConfig:
 * - UART_1: command input
 * - UART_0: debug output
 * - ADC1 MEM0/MEM1: joystick X/Y (MEM1 requires enabling 2nd channel in SysConfig)
 * - Platform_dacWrite is implemented with PWM_DAC (TIMA1 CCP0/CCP1).
 */

#ifndef WC_UART_CMD_INST
#define WC_UART_CMD_INST UART_1_INST
#endif

#ifndef WC_UART_CMD_INST_INT_IRQN
#define WC_UART_CMD_INST_INT_IRQN UART_1_INST_INT_IRQN
#endif

#ifndef WC_UART_CMD_INST_IRQHandler
#define WC_UART_CMD_INST_IRQHandler UART_1_INST_IRQHandler
#endif

#ifndef WC_UART_DBG_INST
#define WC_UART_DBG_INST UART_0_INST
#endif

#ifndef WC_ADC_INST
#define WC_ADC_INST ADC1_INST
#endif

#define WC_ADC_MEM_X ADC1_ADCMEM_ADC_Channel0
#define WC_ADC_MEM_Y ADC1_ADCMEM_ADC_Channel1

#endif
