#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>

#include "platform_mspm0.h"
#include "app_control.h"

static void dbg_printf(const char *fmt, ...)
{
    char buf[128];
    va_list ap;
    // 把可变参数格式化到本地缓冲区，再统一走串口发送
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    Platform_uartDebugPrint(buf);
}

int main(void)
{
    PlatformAdcSample sample;
    AppControlConfig cfg = {
        .joy_center = JOY_CENTER,
        .deadzone = DEADZONE,
        .dev_down = DEV_DOWN,
        .dev_up = DEV_UP,
    };
    AppControlState state;
    AppControlOutput out;
    char cmd;
    const char *dir_str;
    char forced_cmd = 'S';
    uint8_t forced_ticks = 0U;
    uint16_t filt_x = JOY_CENTER;
    uint16_t filt_y = JOY_CENTER;
    char last_joy_dir = 'S';

    Platform_init();
    // 初始化控制状态（档位、速度比例、默认命令等）
    AppControl_init(&cfg, &state);
    Platform_delayMs(100U);
    dbg_printf("START\r\n");

    while (1) {
        // 轮询取出串口命令字符（由中断接收缓冲），并更新控制状态机
        while (Platform_popCommand(&cmd)) {
            AppControl_handleCommand(&state, cmd);
            if (cmd == 'F' || cmd == 'B' || cmd == 'L' || cmd == 'R' || cmd == 'S') {
                forced_cmd = cmd;
                forced_ticks = 5U; // 主循环 100ms 一次，持续 0.5s
            }
        }

        // ADC 采样（保持原有逻辑，不改动）
        if (Platform_adcRead(&sample) == false) {
            dbg_printf("adc read failed\r\n");
            Platform_delayMs(100U);
            continue;
        }

        // 一阶低通滤波：抑制抖动（新值权重 1/4）
        filt_x = (uint16_t)(((uint32_t)filt_x * 3U + sample.adc_x) / 4U);
        filt_y = (uint16_t)(((uint32_t)filt_y * 3U + sample.adc_y) / 4U);

        // 若收到方向命令，则在 0.5s 内强制按命令输出，忽略摇杆输入
        if (forced_ticks > 0U) {
            state.x_raw = cfg.joy_center;
            state.y_raw = cfg.joy_center;
            state.command = forced_cmd;
            forced_ticks--;
        } else {
            // 正常模式：使用摇杆输入
            state.x_raw = filt_x;
            state.y_raw = filt_y;
        }
        AppControl_computeOutput(&cfg, &state, &out);

        // 输出到双路 PWM（外接 RC 后可视作“模拟电压”）
        Platform_dacWrite(out.dac_x, out.dac_y);

        // 方向判定打印：人工接管优先，否则显示当前串口命令方向
        if ((filt_x > (cfg.joy_center + cfg.deadzone) || filt_x < (cfg.joy_center - cfg.deadzone)) ||
            (filt_y > (cfg.joy_center + cfg.deadzone) || filt_y < (cfg.joy_center - cfg.deadzone))) {
            // 方向判断使用滤波值，并加“轴向滞回”减少 F/L、B/R 抖动
            int32_t dx = (int32_t)filt_x - (int32_t)cfg.joy_center;
            int32_t dy = (int32_t)filt_y - (int32_t)cfg.joy_center;
            int32_t adx = (dx >= 0) ? dx : -dx;
            int32_t ady = (dy >= 0) ? dy : -dy;
            int32_t axis_margin = 120;

            if ((ady - adx) > axis_margin) {
                last_joy_dir = (dy < 0) ? 'F' : 'B';
            } else if ((adx - ady) > axis_margin) {
                last_joy_dir = (dx < 0) ? 'L' : 'R';
            }

            switch (last_joy_dir) {
            case 'F': dir_str = "F(JOY)"; break;
            case 'B': dir_str = "B(JOY)"; break;
            case 'L': dir_str = "L(JOY)"; break;
            case 'R': dir_str = "R(JOY)"; break;
            default:
                // 首次进来且还没拉开轴差时，按当前主轴给一个初值
                if (ady >= adx) {
                    dir_str = (dy < 0) ? "F(JOY)" : "B(JOY)";
                    last_joy_dir = (dy < 0) ? 'F' : 'B';
                } else {
                    dir_str = (dx < 0) ? "L(JOY)" : "R(JOY)";
                    last_joy_dir = (dx < 0) ? 'L' : 'R';
                }
                break;
            }
        } else {
            last_joy_dir = 'S';
            switch (state.command) {
            case 'F': dir_str = "F(CMD)"; break;
            case 'B': dir_str = "B(CMD)"; break;
            case 'L': dir_str = "L(CMD)"; break;
            case 'R': dir_str = "R(CMD)"; break;
            case 'S':
            default:  dir_str = "S(CMD)"; break;
            }
        }

        dbg_printf("adc_x:%u,adc_y:%u,dac_x:%u,dac_y:%u,dir:%s\r\n",
                   sample.adc_x, sample.adc_y, out.dac_x, out.dac_y, dir_str);
        Platform_delayMs(100U);
    }
}
