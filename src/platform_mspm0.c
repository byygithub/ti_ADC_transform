#include "platform_mspm0.h"
#include "wheelchair_ti_port.h"

#include <stddef.h>
#include <stdio.h>
#include <ti/driverlib/dl_adc12.h>
#include <ti/driverlib/dl_gpio.h>
#include <ti/driverlib/dl_timera.h>
#include <ti/driverlib/dl_timerg.h>
#include <ti/driverlib/dl_uart_main.h>
#include <ti/driverlib/m0p/dl_core.h>

#define DAC12_MAX_VALUE   (4095U)

static volatile char g_rxCmd = 'S';
static volatile bool g_rxPending = false;

static uint16_t clampDac12(uint16_t value)
{
    // PWM 占空比输出值限制在 12bit 范围内。
    return (value > DAC12_MAX_VALUE) ? DAC12_MAX_VALUE : value;
}

static void uartSendByte(uint8_t data)
{
    // TX FIFO 满则等待，避免覆盖待发送数据。
    while (DL_UART_Main_isTXFIFOFull(WC_UART_DBG_INST) == true) {
    }

    // 发送 1 字节。
    DL_UART_Main_transmitData(WC_UART_DBG_INST, data);
}

static void uartSendByteCmd(uint8_t data)
{
    while (DL_UART_Main_isTXFIFOFull(WC_UART_CMD_INST) == true) {
    }

    DL_UART_Main_transmitData(WC_UART_CMD_INST, data);
}

static void cacheReceivedCommand(char cmd)
{
    // 只缓存有效控制字符，VOFA 发送换行或其它字符时不影响当前命令。
    if ((cmd == 'F') || (cmd == 'B') || (cmd == 'L') || (cmd == 'R') ||
        (cmd == 'S') || (cmd == 'A') || (cmd == 'D')) {
        g_rxCmd = cmd;
        g_rxPending = true;
    }
}

static void uartRxIRQHandler(UART_Regs *uart)
{
    // 读取 UART 中断来源，RX 表示收到了 1 字节。
    switch (DL_UART_Main_getPendingInterrupt(uart)) {
    case DL_UART_MAIN_IIDX_RX:
        cacheReceivedCommand((char) DL_UART_Main_receiveData(uart));
        break;
    default:
        break;
    }
}

void Platform_init(void)
{
    // 初始化时钟、GPIO、UART、ADC、PWM 等外设（由 SysConfig 生成）。
    SYSCFG_DL_init();

    // 使能 ADC 转换引擎，后续通过 startConversion 触发采样。
    DL_ADC12_enableConversions(WC_ADC_INST);

    // UART1 是独立命令串口：PB6 TX，PB7 RX。
    DL_UART_Main_enableInterrupt(WC_UART_CMD_INST, DL_UART_MAIN_INTERRUPT_RX);
    NVIC_ClearPendingIRQ(WC_UART_CMD_INST_INT_IRQN);
    NVIC_EnableIRQ(WC_UART_CMD_INST_INT_IRQN);

    // UART0 是调试打印串口：PA10 TX，PA11 RX。VOFA 从同一串口发送字符也能触发命令。
    DL_UART_Main_enableInterrupt(WC_UART_DBG_INST, DL_UART_MAIN_INTERRUPT_RX);
    NVIC_ClearPendingIRQ(UART_0_INST_INT_IRQN);
    NVIC_EnableIRQ(UART_0_INST_INT_IRQN);
}

bool Platform_adcRead(PlatformAdcSample *sample)
{
    uint32_t timeout = 200000UL;

    if (sample == NULL) {
        return false;
    }

    // 软件触发一次序列采样（MEM0/MEM1）。
    DL_ADC12_startConversion(WC_ADC_INST);

    // 等待 MEM1 装载完成，表示本轮双通道都已采完。
    while (!DL_ADC12_getRawInterruptStatus(
               WC_ADC_INST, DL_ADC12_INTERRUPT_MEM1_RESULT_LOADED)) {
        if (timeout == 0U) {
            sample->adc_x = 0U;
            sample->adc_y = 0U;
            return false;
        }
        timeout--;
    }

    // 清中断标志，准备下一次采样。
    DL_ADC12_clearInterruptStatus(
        WC_ADC_INST, DL_ADC12_INTERRUPT_MEM1_RESULT_LOADED);

    // 读取两个采样寄存器结果。
    sample->adc_x = (uint16_t) DL_ADC12_getMemResult(WC_ADC_INST, WC_ADC_MEM_X);
    sample->adc_y = (uint16_t) DL_ADC12_getMemResult(WC_ADC_INST, WC_ADC_MEM_Y);

    return true;
}

void Platform_dacWrite(uint16_t dac_x, uint16_t dac_y)
{
    // X 路：写 TIMG7 的 CCP 比较值，改变 PWM 占空比。
    DL_TimerG_setCaptureCompareValue(
        PWM_DAC_X_INST, (uint32_t) clampDac12(dac_x), GPIO_PWM_DAC_X_IDX);

    // Y 路：写 TIMA1 的 CCP 比较值，改变 PWM 占空比。
    DL_TimerA_setCaptureCompareValue(
        PWM_DAC_Y_INST, (uint32_t) clampDac12(dac_y), GPIO_PWM_DAC_Y_IDX);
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

void Platform_uartCmdSendChar(char ch)
{
    uartSendByteCmd((uint8_t) ch);
}

void Platform_delayMs(uint32_t ms)
{
    delay_cycles((CPUCLK_FREQ / 1000U) * ms);
}

void Platform_uartCmdRxIRQHandler(void)
{
    uartRxIRQHandler(WC_UART_CMD_INST);
}

bool Platform_popCommand(char *cmd)
{
    if ((cmd == NULL) || (g_rxPending == false)) {
        return false;
    }

    // 临界区：原子取走命令，避免与中断并发冲突。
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

void UART_0_INST_IRQHandler(void)
{
    uartRxIRQHandler(WC_UART_DBG_INST);
}
