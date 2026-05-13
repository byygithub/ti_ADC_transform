#include "platform_mspm0.h"
#include "wheelchair_ti_port.h"

#include <stddef.h>
#include <stdio.h>
#include <ti/driverlib/dl_adc12.h>
#include <ti/driverlib/dl_dac12.h>
#include <ti/driverlib/dl_gpio.h>
#include <ti/driverlib/dl_uart_main.h>
#include <ti/driverlib/m0p/dl_core.h>

#define DAC12_MAX_VALUE   (4095U)

static volatile char g_rxCmd = 'S';
static volatile bool g_rxPending = false;

static uint16_t clampDac12(uint16_t value)
{
    return (value > DAC12_MAX_VALUE) ? DAC12_MAX_VALUE : value;
}

static void dacInit(DAC12_Regs *dac)
{
    DL_DAC12_enablePower(dac);
    delay_cycles(POWER_STARTUP_DELAY);
    DL_DAC12_reset(dac);
    delay_cycles(POWER_STARTUP_DELAY);

    DL_DAC12_configDataFormat(dac,
        DL_DAC12_REPRESENTATION_BINARY,
        DL_DAC12_RESOLUTION_12BIT);
    DL_DAC12_setReferenceVoltageSource(dac, DL_DAC12_VREF_SOURCE_VDDA_VSSA);
    DL_DAC12_setAmplifier(dac, DL_DAC12_AMP_ON);
    DL_DAC12_enableOutputPin(dac);
    DL_DAC12_enable(dac);
}

static void uartSendByte(uint8_t data)
{
    while (DL_UART_Main_isTXFIFOFull(WC_UART_DBG_INST) == true) {
    }
    DL_UART_Main_transmitData(WC_UART_DBG_INST, data);
}

void Platform_init(void)
{
    SYSCFG_DL_init();

    dacInit(WC_DAC_X_INST);

    DL_ADC12_enableConversions(WC_ADC_INST);

    DL_UART_Main_enableInterrupt(WC_UART_CMD_INST, DL_UART_MAIN_INTERRUPT_RX);
    NVIC_ClearPendingIRQ(WC_UART_CMD_INST_INT_IRQN);
    NVIC_EnableIRQ(WC_UART_CMD_INST_INT_IRQN);
}

bool Platform_adcRead(PlatformAdcSample *sample)
{
    uint32_t timeout = 200000UL;

    if (sample == NULL) {
        return false;
    }

    DL_ADC12_startConversion(WC_ADC_INST);
    while (!DL_ADC12_getRawInterruptStatus(
               WC_ADC_INST, DL_ADC12_INTERRUPT_MEM1_RESULT_LOADED)) {
        if (timeout == 0U) {
            sample->adc_x = 0U;
            sample->adc_y = 0U;
            return false;
        }
        timeout--;
    }
    DL_ADC12_clearInterruptStatus(
        WC_ADC_INST, DL_ADC12_INTERRUPT_MEM1_RESULT_LOADED);

    sample->adc_x = (uint16_t) DL_ADC12_getMemResult(WC_ADC_INST, WC_ADC_MEM_X);
    sample->adc_y = (uint16_t) DL_ADC12_getMemResult(WC_ADC_INST, WC_ADC_MEM_Y);

    return true;
}

void Platform_dacWrite(uint16_t dac_x, uint16_t dac_y)
{
    (void) dac_y;
    DL_DAC12_output12(WC_DAC_X_INST, clampDac12(dac_x));
}

void Platform_uartDebugPrint(const char *msg)
{
    if (msg == NULL) {
        return;
    }

    while (*msg != '\0') {
        uartSendByte((uint8_t) *msg);
        msg++;
    }
}

void Platform_uartDebugRaw(const uint8_t *data, uint32_t len)
{
    uint32_t i;

    if (data == NULL) {
        return;
    }

    for (i = 0U; i < len; i++) {
        uartSendByte(data[i]);
    }
}

void Platform_delayMs(uint32_t ms)
{
    delay_cycles((CPUCLK_FREQ / 1000U) * ms);
}

void Platform_uartCmdRxIRQHandler(void)
{
    switch (DL_UART_Main_getPendingInterrupt(WC_UART_CMD_INST)) {
    case DL_UART_MAIN_IIDX_RX:
        g_rxCmd = (char) DL_UART_Main_receiveData(WC_UART_CMD_INST);
        g_rxPending = true;
        break;
    default:
        break;
    }
}

bool Platform_popCommand(char *cmd)
{
    if ((cmd == NULL) || (g_rxPending == false)) {
        return false;
    }

    __disable_irq();
    *cmd = g_rxCmd;
    g_rxPending = false;
    __enable_irq();

    return true;
}

const char *Platform_lastError(void)
{
    return NULL;
}

int fputc(int ch, FILE *stream)
{
    (void) stream;
    uartSendByte((uint8_t) ch);
    return ch;
}

void WC_UART_CMD_INST_IRQHandler(void)
{
    Platform_uartCmdRxIRQHandler();
}
