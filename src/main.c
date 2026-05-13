#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>

#include "platform_mspm0.h"

static void dbg_printf(const char *fmt, ...)
{
    char buf[128];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    Platform_uartDebugPrint(buf);
}

int main(void)
{
    PlatformAdcSample sample;
    uint16_t dac_x;
    uint16_t dac_y;

    Platform_init();
    Platform_delayMs(100U);
    dbg_printf("START\r\n");

    while (1) {
        if (Platform_adcRead(&sample) == false) {
            dbg_printf("adc read failed\r\n");
            Platform_delayMs(100U);
            continue;
        }

        dac_x = sample.adc_x;
        dac_y = sample.adc_y;
        Platform_dacWrite(dac_x, dac_y);

        dbg_printf("adc_x:%u,adc_y:%u,dac_x:%u,dac_y:%u\r\n",
                   sample.adc_x, sample.adc_y, dac_x, dac_y);
        Platform_delayMs(100U);
    }
}
