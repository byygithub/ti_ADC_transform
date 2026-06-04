#ifndef PLATFORM_MSPM0_H
#define PLATFORM_MSPM0_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint16_t adc_x;
    uint16_t adc_y;
} PlatformAdcSample;

void Platform_init(void);
bool Platform_adcRead(PlatformAdcSample *sample);
void Platform_dacWrite(uint16_t dac_x, uint16_t dac_y);
void Platform_uartDebugPrint(const char *msg);
void Platform_uartDebugRaw(const uint8_t *data, uint32_t len);
void Platform_uartCmdSendChar(char ch);
void Platform_delayMs(uint32_t ms);
const char *Platform_lastError(void);

void Platform_uartCmdRxIRQHandler(void);
bool Platform_popCommand(char *cmd);

#ifdef __cplusplus
}
#endif

#endif
